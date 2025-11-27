#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "DHT.h"

// --- CREDENCIALES ---
const char* ssid = "";
const char* password = "";
const char* mqtt_server = ""; 

// --- PINES ---
const int pinBoton = D1;      
const int pinDHT   = D2;        
const int pinAgua  = D5;       
const int pinRelay = D7;      
const int pinSuelo = A0;      

#define DHTTYPE DHT11
DHT dht(pinDHT, DHTTYPE);

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;
const long interval = 30000; // 30 segundos
const char* clientID = "Plantochi_Device"; 

void callback(char* topic, byte* payload, unsigned int length) {
  String mensaje = "";
  for (int i = 0; i < length; i++) {
    mensaje += (char)payload[i];
  }
  Serial.print("Mensaje MQTT recibido: "); Serial.println(mensaje);

  if (mensaje == "REGAR") {
    if (digitalRead(pinAgua) == HIGH) { 
       Serial.println(">> REGANDO (Orden Web)");
       digitalWrite(pinRelay, HIGH); 
       delay(3000); 
       digitalWrite(pinRelay, LOW);  
    } else {
       Serial.println(">> ERROR: Tanque vacío, no se puede regar.");
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  pinMode(pinBoton, INPUT_PULLUP);
  pinMode(pinRelay, OUTPUT);
  pinMode(pinAgua, INPUT);
  digitalWrite(pinRelay, LOW); 
  dht.begin();

  setup_wifi();
  
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
  client.setBufferSize(512); // CRÍTICO: Buffer grande para JSON
}

void setup_wifi() {
  delay(10);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nWiFi Conectado!");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando a MQTT Azure... ");
    if (client.connect(clientID)) {
      Serial.println("¡Listo!");
      client.subscribe("plantochi/ordenes");
    } else {
      Serial.print("Fallo, rc="); Serial.print(client.state());
      Serial.println(" reintentando en 5s");
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop(); 

  // Riego Manual (Botón Físico)
  if (digitalRead(pinBoton) == LOW) {
    if(digitalRead(pinAgua) == HIGH) digitalWrite(pinRelay, HIGH);
  } else {
    digitalWrite(pinRelay, LOW);
  }

  // Enviar Datos (Cada 30s)
  unsigned long now = millis();
  if (now - lastMsg > interval) {
    lastMsg = now;
    
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    int suelo = analogRead(pinSuelo);
    int agua = digitalRead(pinAgua); 
    
    if (isnan(t)) t = 0.0;
    if (isnan(h)) h = 0.0;

    StaticJsonDocument<300> doc;
    
    // --- JSON LIMPIO (SIN LUZ) ---
    doc["suelo"] = suelo;
    doc["pulsador"] = (digitalRead(pinBoton) == LOW) ? 1 : 0;
    doc["temperatura"] = t;
    doc["humedad"] = h;
    doc["nivel_agua"] = (agua == HIGH) ? 1 : 0;

    char buffer[300];
    serializeJson(doc, buffer);

    Serial.print("Publicando: "); Serial.println(buffer);
    client.publish("plantochi/estado", buffer);
  }
}