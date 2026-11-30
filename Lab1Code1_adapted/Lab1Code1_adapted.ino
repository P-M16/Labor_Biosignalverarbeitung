
#include <Wire.h>
#include "SparkFun_MMA8452Q.h"

MMA8452Q accel;

#define MMA8452Q_ADDRESS 0x1C
#define XYZ_DATA_CFG 0x0E
#define HPF_OUT 0x10

void enableHighPassFilter() {

  // Register XYZ_DATA_CFG auslesen
  Wire.beginTransmission(MMA8452Q_ADDRESS);
  Wire.write(XYZ_DATA_CFG);
  Wire.endTransmission(false);

  Wire.requestFrom(MMA8452Q_ADDRESS, 1);

  if (Wire.available()) {
    byte config = Wire.read();

    // HPF_OUT auf 1 setzen
    config |= HPF_OUT;

    // Geänderten Registerwert zurückschreiben
    Wire.beginTransmission(MMA8452Q_ADDRESS);
    Wire.write(XYZ_DATA_CFG);
    Wire.write(config);
    Wire.endTransmission();
  }
}

void setup() {
  Serial.begin(56700);
  Wire.begin();

  // Sensor initialisieren
  if (accel.begin() == false) {
    Serial.println("Not Connected. Please check connections.");
    while (1);
  }

  // Messbereich und Datenrate einstellen
  accel.setScale(SCALE_4G);
  accel.setDataRate(ODR_100);

  // Hochpassfilter aktivieren
  enableHighPassFilter();
}

void loop() {

  if (accel.available()) {

    // Beschleunigungsdaten auslesen
    Serial.print(accel.getX());
    Serial.print("\t");

    Serial.print(accel.getY());
    Serial.print("\t");

    Serial.print(accel.getZ());
    Serial.print("\t");

    // Zeitstempel ausgeben
    Serial.println(millis());
  }
}
