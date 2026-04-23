#include <Arduino.h>
#include <SPI.h>
#include <Servo.h>
#include <MFRC522.h>

int RST_PIN = 9;
int SS_PIN = 10;
int ServoPin = 8;

Servo motor;  // create servo object to control a servo
MFRC522 rfid(SS_PIN, RST_PIN);
byte ID[4] = {0,0,0,0}; // Array to store the returned UID

// put function declarations here:
// int myFunction(int, int);

void setup() {

  motor.attach(ServoPin);  // attaches the servo on pin 8 to the servo object
  Serial.begin(9600); // Initialize serial communications with the PC
  SPI.begin(); // Init SPI bus
  rfid.PCD_Init(); // Init MFRC522 card
}

void loop() {
  
  if(! rfid.PICC_IsNewCardPresent()) { //checking if there is a new card present
    return;
  }
  if(! rfid.PICC_ReadCardSerial()) { //checking if the card can be read
    return;
  }

  if( rfid.uid.uidByte[0] == ID[0] &&
     rfid.uid.uidByte[1] == ID[1] &&
      rfid.uid.uidByte[2] == ID[2] &&
      rfid.uid.uidByte[3] == ID[3]){
        Serial.println("Door is open");
        print_on_screen();
        motor.write(180);
        delay(3000);
        motor.write(0);
        delay(1000);

      }
      else{
        Serial.println("Access denied");
        print_on_screen();

      }
}

//printing on the screen
void print_on_screen() {
  Serial.print("User ID: ");
  for( int count=0; count<4 ; count++){
    Serial.print(rfid.uid.uidByte[count]);
    Serial.print(" ");
  }
  Serial.println(); 
}