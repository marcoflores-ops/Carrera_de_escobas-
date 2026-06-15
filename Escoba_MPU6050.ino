// D21 --> SDA Sensor 
// D22 --> SCL Sensor 


#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <math.h>

Adafruit_MPU6050 mpu;

float pitchOffset = 0;
float rollOffset  = 0;

void setup() {
  Serial.begin(115200);

  if (!mpu.begin()) {
    Serial.println("No se encontró el MPU6050. Revisa conexiones!");
    while (1) delay(10);
  }

  Serial.println("MPU6050 listo!");
  delay(1000);

  calibrateSensor();
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float pitch = atan2(a.acceleration.y,
                      sqrt(a.acceleration.x*a.acceleration.x + a.acceleration.z*a.acceleration.z))
                      * 180.0 / M_PI;
  float roll  = atan2(-a.acceleration.x, a.acceleration.z) * 180.0 / M_PI;

  pitch -= pitchOffset;
  roll  -= rollOffset;

  // Mostrar valores y barritas
  Serial.print("Pitch: "); Serial.print(pitch); Serial.print(" ° | ");
  printBar(pitch);

  Serial.print("Roll:  "); Serial.print(roll); Serial.print(" ° | ");
  printBar(roll);

  Serial.println();
  delay(200);
}

void calibrateSensor() {
  Serial.println("Calibrando sensor, coloca plano sobre la mesa...");
  int samples = 100;
  float sumPitch = 0;
  float sumRoll  = 0;

  for (int i = 0; i < samples; i++) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    sumPitch += atan2(a.acceleration.y,
                      sqrt(a.acceleration.x*a.acceleration.x + a.acceleration.z*a.acceleration.z))
                      * 180.0 / M_PI;
    sumRoll  += atan2(-a.acceleration.x, a.acceleration.z) * 180.0 / M_PI;

    delay(10);
  }

  pitchOffset = sumPitch / samples;
  rollOffset  = sumRoll  / samples;

  Serial.print("Calibración completa! PitchOffset: "); Serial.print(pitchOffset);
  Serial.print(" | RollOffset: "); Serial.println(rollOffset);
}

void printBar(float angle) {
  int len = map(angle, -90, 90, -20, 20); // mapear ángulo a barra (-20 a +20)

  for (int i = -20; i <= 20; i++) {
    if (i == 0) Serial.print("|"); // centro
    else if ((i < 0 && i >= len) || (i > 0 && i <= len)) Serial.print("#");
    else Serial.print(" ");
  }
}