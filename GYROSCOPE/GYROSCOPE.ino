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
const char* huidigBestand = "";

void setup(void) {
  Serial.begin(115200);
  Wire.begin();

  if (!mpu.begin()) while (1);
  if (!musicPlayer.begin()) while (1);
  if (!SD.begin(CARDCS)) while (1);

  musicPlayer.setVolume(20, 20);
  musicPlayer.useInterrupt(VS1053_FILEPLAYER_PIN_INT); // Achtergrond audio aan
}

void loop() {
  sensors_event_t a, g, temp;
  
  if (mpu.getEvent(&a, &g, &temp)) {
    float x = a.acceleration.x;
    float y = a.acceleration.y;
    float threshold = 4.0; 

    if (x > threshold)      checkAndPlay("01.mp3"); 
    else if (x < -threshold) checkAndPlay("02.mp3"); 
    else if (y < -threshold) checkAndPlay("03.mp3"); 
    else if (y > threshold)  checkAndPlay("04.mp3");
  }
  delay(100); 
}

void checkAndPlay(const char* filename) {
  // Wisselt direct als de richting (filename) anders is dan wat er nu speelt
  if (huidigBestand != filename) {
    musicPlayer.stopPlaying();
    if (musicPlayer.startPlayingFile(filename)) {
      huidigBestand = filename;
      Serial.println(filename);
    }
  }
}