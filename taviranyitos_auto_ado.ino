#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(7, 8); 
// Stabil 5 bájtos cím használata
const byte address[6] = "1Node"; 

struct Data_Package {
  int x;
  int y;
};
Data_Package data;

void setup() {
  Serial.begin(9600);
  
  radio.begin();
  radio.setChannel(115);
  radio.setPALevel(RF24_PA_MIN); 
  //radio.setDataRate(RF24_250KBPS);
  radio.openWritingPipe(address);
  radio.stopListening();
  
  delay(1000);
}

void loop() {
  data.x = analogRead(A0);
  data.y = analogRead(A1);
  
  Serial.print("Kuldott X: ");
  Serial.print(data.x);
  Serial.print(" | Kuldott Y: ");
  Serial.print(data.y);
  
  // Ellenőrizzük, hogy a vevő visszaigazolta-e a vételt
  bool sikeres_kuldes = radio.write(&data, sizeof(Data_Package));
  
  if (sikeres_kuldes) {
    Serial.println(" -> SIKERES KULDES!");
  } else {
    Serial.println(" -> HIBA: Nincs kapcsolat!");
  }
  
  delay(20);
}