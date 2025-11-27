# Plantochi - Sistema IoT de Riego Inteligente Estilo Tamagotchi

**Plantochi** es un sistema IoT Full-Stack que monitorea la salud de una planta y permite su riego automático o manual a través de una interfaz web estilo Pixel Art. El sistema gestiona sensores de humedad, temperatura y nivel de agua, integrando hardware, servicios en la nube y una aplicación web reactiva.

![Circuito](docs/circuit_image.png)

## Características

* **Monitoreo en Tiempo Real:** Lectura de temperatura, humedad del aire y humedad del suelo cada 30 segundos.
* **Interfaz Emocional:** La planta tiene "personalidad" (Feliz, Sedienta, Ahogada) basada en el estado del suelo.
* **Gestión de Tanque:** Alerta automática cuando el tanque de agua está vacío, bloqueando la bomba para evitar daños.
* **Control Dual:** Riego automático basado en sequedad y riego manual remoto desde la Web App.
* **Arquitectura Cloud:** Desplegado en Azure usando Docker.

## Tecnologías Usadas

### Hardware
* **Microcontrolador:** NodeMCU (ESP8266).
* **Sensores:** DHT11 (Ambiente), Capacitivo (Suelo), Sensor de Nivel de Agua.
* **Actuadores:** Mini Bomba de Agua + Relay.

### Backend e Infraestructura
* **Protocolo:** MQTT (Mosquitto Broker).
* **Lógica de Negocio:** Node-RED (API REST + Gestión de Flujos).
* **Base de Datos:** MariaDB (SQL) dockerizada.
* **Host:** Microsoft Azure VM (Ubuntu).

### Frontend
* **Framework:** React.js.
* **Estilo:** CSS personalizado (Pixel Art / Retro).
* **Despliegue:** Contenedor Docker con Apache (httpd).

## Estructura del Proyecto

* `/firmware`: Código C++ para el ESP8266 (Arduino IDE).
* `/backend`: Esquema SQL de la base de datos y flujos de Node-RED.
* `/frontend`: Código fuente de la aplicación React.

## Configuración Rápida

1.  **Base de Datos:** Importar `backend/plantochi_db.sql` en tu instancia de MariaDB.
2.  **Node-RED:** Importar `backend/plantochi_flow.json` y configurar las credenciales MQTT/SQL.
3.  **Firmware:** Abrir `firmware/Plantochi.ino`, configurar credenciales WiFi/MQTT y subir al NodeMCU.
4.  **Frontend:**
    ```bash
    cd frontend
    npm install
    npm run build
    # Desplegar la carpeta 'build' en tu servidor web
    ```


----------------------------------------------------------------------------------------------------------


Desarrollado por [Salonas](https://github.com/salonas) y [Venjy](https://github.com/Venjyy) - 2025 
