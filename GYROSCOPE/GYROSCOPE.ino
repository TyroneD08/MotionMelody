#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_VS1053.h>

#define SHIELD_RESET -1
#define SHIELD_CS     7
#define SHIELD_DCS    6
#define CARDCS        4
#define DREQ          3

Adafruit_VS1053_FilePlayer musicPlayer = 
  Adafruit_VS1053_FilePlayer(SHIELD_RESET, SHIELD_CS, SHIELD_DCS, DREQ, CARDCS);

Adafruit_MPU6050 mpu;
// Gebruik een String om de huidige status bij te houden
String huidigBestand = "";

void setup(void) {
  Serial.begin(115200);
  
  if (!mpu.begin()) {
    Serial.println("MPU6050 niet gevonden");
    while (1);
  }
  if (!musicPlayer.begin()) {
    Serial.println("VS1053 niet gevonden");
    while (1);
  }
  if (!SD.begin(CARDCS)) {
    Serial.println("SD kaart niet gevonden");
    while (1);
  }

  musicPlayer.setVolume(20, 20);
  
  
  if (!musicPlayer.useInterrupt(VS1053_FILEPLAYER_PIN_INT)) {
    Serial.println("DREQ interrupt niet beschikbaar");
  }
}

void loop() {
  sensors_event_t a, g, temp;
  
  if (mpu.getEvent(&a, &g, &temp)) {
    float x = a.acceleration.x;
    float y = a.acceleration.y;
    float threshold = 5.0; // Iets hogere drempel tegen ruis

    if (x > threshold)       checkAndPlay("01.mp3"); 
    else if (x < -threshold) checkAndPlay("02.mp3"); 
    else if (y < -threshold) checkAndPlay("03.mp3"); 
    else if (y > threshold)  checkAndPlay("04.mp3");
  }

  // Als het liedje afgelopen is, reset huidigBestand zodat we opnieuw kunnen triggeren
  if (huidigBestand != "" && musicPlayer.stopped()) {
    huidigBestand = "";
  }

  delay(100); 
}

void checkAndPlay(const char* filename) {
  // Controleer of we al dit bestand aan het spelen zijn
  if (huidigBestand != String(filename)) {
    Serial.print("Wisselen naar: ");
    Serial.println(filename);
    
    musicPlayer.stopPlaying();

    delay(10); 
    
    if (musicPlayer.startPlayingFile(filename)) {
      huidigBestand = String(filename);
    } else {
      Serial.println("Fout bij afspelen!");
    }
  }
}