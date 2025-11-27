-- 1. Asegurar permisos (Por si acaso)
GRANT ALL PRIVILEGES ON *.* TO 'salonas'@'%' IDENTIFIED BY 'Thecakeisalie18!' WITH GRANT OPTION;
GRANT ALL PRIVILEGES ON *.* TO 'root'@'%' IDENTIFIED BY 'Thecakeisalie18!' WITH GRANT OPTION;
FLUSH PRIVILEGES;

-- 2. Crear Base de Datos
CREATE DATABASE IF NOT EXISTS plantochi;
USE plantochi;

-- 3. Tabla de Sensores (LIMPIA: Sin Luz)
DROP TABLE IF EXISTS lecturas;
CREATE TABLE lecturas (
    id INT AUTO_INCREMENT PRIMARY KEY,
    suelo INT,
    pulsador INT,         -- 1 = Presionado
    temperatura FLOAT,
    humedad FLOAT,
    nivel_agua INT,       -- 1 = Tanque lleno
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- 4. Tabla de Acciones (Riegos)
CREATE TABLE IF NOT EXISTS acciones (
    id INT AUTO_INCREMENT PRIMARY KEY,
    accion VARCHAR(50),
    valor VARCHAR(50),
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
);