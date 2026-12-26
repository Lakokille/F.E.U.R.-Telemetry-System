#include <Wire.h>
#include <stdint.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL375.h>
#include <SD.h>
#include <SPI.h>

// Creation of the instance of the accelerometer
Adafruit_ADXL375 accel = Adafruit_ADXL375(12345);

#define SD_CS 5
#define THCPL1_CS 17

#define OFSX 0x1E
#define OFSY 0x1F
#define OFSZ 0x20

// Declaration of the file as a global variable which can be accessible everywere
File DataFile;

void setup() 
{
  Serial.begin(115200);

  // Initialisation of the I2C sensor (address is 0x53 by default)
  Serial.println("Test of the ADXL375 Adafruit");

  if (!accel.begin()) 
  {
    Serial.println("Impossible to find the ADXL375");
    while (1);
  }

  // Setup l'offset du capteur
  accel.writeRegister(OFSX, 0xFF);
  accel.writeRegister(OFSY, 0xFB);
  accel.writeRegister(OFSZ, 0x00);

  Serial.println("ADXL375 detect with sucess");

  // Configuration of the SD card
  if (!SD.begin(SD_CS)) 
  {
    Serial.println("Impossible to connect the SD card");
    while (1);
  }

  // Visual Checking for the operator to see if there is enough space remaining
  uint64_t SizeSD = SD.cardSize();
  Serial.print("Card Size : ");
  Serial.println(SizeSD);

  // Open the file
  SD.remove("/datafile.txt");
  DataFile = SD.open("/datafile.txt", FILE_WRITE);

  if (!DataFile) {
    Serial.println("Cannot create or open the file on the SD card");
    while (1);
  }
  
  Serial.println("File opened with sucess");
}

void loop() 
{
  // Read the sensor
  sensors_event_t event;
  accel.getEvent(&event);

  // Convert acceleration into G's
  float x_g = event.acceleration.x / 9.81;
  float y_g = event.acceleration.y / 9.81;
  float z_g = event.acceleration.z / 9.81;

  // Writing the data in the SD card
  if (DataFile) 
  {
    DataFile.print("X: "); DataFile.print(x_g); DataFile.print(" G ");
    DataFile.print(" | Y: "); DataFile.print(y_g); DataFile.print(" G ");
    DataFile.print(" | Z: "); DataFile.print(z_g); DataFile.println(" G ");
    DataFile.flush(); // Force the flush into the card
  }

  // Print in the serial monitor
  Serial.print("X: "); Serial.print(x_g); Serial.print(" G ");
  Serial.print(" | Y: "); Serial.print(y_g); Serial.print(" G ");
  Serial.print(" | Z: "); Serial.print(z_g); Serial.println(" G ");

  delay(100);
}