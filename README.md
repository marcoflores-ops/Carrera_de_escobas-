# Carrera de Escobas

Proyecto interactivo desarrollado en Unity para Windows, con integracion de sensor de movimiento mediante MPU6050.

## Contenido del repositorio

- `NuevasCarreras/`: build ejecutable de la experiencia.
- `NuevasCarreras/CarreraEscobas.exe`: archivo principal para iniciar el juego/aplicacion.
- `Escoba_MPU6050.ino`: sketch de Arduino para leer el sensor MPU6050 y enviar datos de inclinacion.
- `Warner_CarreraDeEscobas_Mocion.docx`: documento de apoyo/configuracion para el sensor de movimiento.

## Como funciona

La experiencia corre desde el ejecutable de Unity incluido en `NuevasCarreras/`. El sensor MPU6050 se conecta a una placa compatible con Arduino por I2C y el sketch `Escoba_MPU6050.ino` calcula valores de inclinacion `Pitch` y `Roll` despues de una calibracion inicial.

El flujo general es:

1. Cargar `Escoba_MPU6050.ino` en la placa Arduino.
2. Conectar el MPU6050 segun el cableado documentado.
3. Abrir el ejecutable `NuevasCarreras/CarreraEscobas.exe`.
4. Usar la escoba/control fisico para enviar movimiento al juego mediante el sensor.

## Archivos necesarios para el sensor

Los archivos necesarios para la parte del sensor son:

- `Escoba_MPU6050.ino`
- `Warner_CarreraDeEscobas_Mocion.docx`

## Notas sobre el editable

Este repositorio contiene el desarrollo distribuible como ejecutable. El archivo editable/original del proyecto fue realizado por un desarrollador freelance llamado JoseRa, de Mexico.

Para consultar la disponibilidad, venta o entrega del editable del proyecto, se debe contactar directamente a JoseRa.

## Requisitos

- Windows para ejecutar el build incluido.
- Arduino IDE o herramienta compatible para cargar el `.ino`.
- Librerias de Arduino:
  - `Adafruit MPU6050`
  - `Adafruit Unified Sensor`
  - `Wire`

## Ejecucion

Ejecutar:

```text
NuevasCarreras/CarreraEscobas.exe
```

Es importante conservar junto al `.exe` las carpetas y archivos generados por Unity dentro de `NuevasCarreras/`, ya que forman parte del build.
