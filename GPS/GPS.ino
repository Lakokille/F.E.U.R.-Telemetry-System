#include <TinyGPSPlus.h>

TinyGPSPlus gps;
HardwareSerial gpsSerial(2);  // UART2

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600, SERIAL_8N1, 16, 13);  // baud, config, RX, TX
  Serial.println("GPS en attente...");
}

void loop() {
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  static unsigned long t = 0;
  
  if (millis() - t > 1000) {
    t = millis();
    if (gps.location.isValid()) {
      Serial.printf("Lat: %.6f  Lon: %.6f  Alt: %.1f m  Vit: %.1f km/h  Sats: %d\n",
        gps.location.lat(), gps.location.lng(),
        gps.altitude.meters(), gps.speed.kmph(), gps.satellites.value());
    } else {
      Serial.printf("Pas de fix... trames reçues: %lu, sats: %d\n",
        gps.charsProcessed(), gps.satellites.value());
    }
  }
}
/*void loop() {
  while (gpsSerial.available()) {
    Serial.write(gpsSerial.read());
  }
}*/
