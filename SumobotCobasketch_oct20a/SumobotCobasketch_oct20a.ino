#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <DabbleESP32.h>

// === Pin Motor & LED ===
int led = 2;        // LED indikator
int outPin1 = 27;   // motor1
int outPin2 = 26;   // motor1
int outPin3 = 25;   // motor2
int outPin4 = 33;   // motor2

void setup() {
  Serial.begin(115200);
  Dabble.begin("MeyEsp32");   // nama Bluetooth

  pinMode(outPin1, OUTPUT);
  pinMode(outPin2, OUTPUT);
  pinMode(outPin3, OUTPUT);
  pinMode(outPin4, OUTPUT);
  pinMode(led, OUTPUT);

  Serial.println("Hubungkan dengan Dabble (Gamepad).");
}

void loop() {
  Dabble.processInput(); // wajib dipanggil di setiap loop

  digitalWrite(led, HIGH); // LED nyala saat aktif

  // === Kontrol Robot dari Gamepad Dabble ===
  if (GamePad.isUpPressed()) {          //Maju
    digitalWrite(outPin1, HIGH);
    digitalWrite(outPin2, LOW);
    digitalWrite(outPin3, LOW);
    digitalWrite(outPin4, HIGH);
    Serial.println("Maju");
  } 
  else if (GamePad.isDownPressed()) {   //Mundur
    digitalWrite(outPin1, LOW);
    digitalWrite(outPin2, HIGH);
    digitalWrite(outPin3, HIGH);
    digitalWrite(outPin4, LOW);
    Serial.println("Mundur");
  } 
  else if (GamePad.isLeftPressed()) {   // Belok Kiri
    digitalWrite(outPin1, LOW);
    digitalWrite(outPin2, LOW);
    digitalWrite(outPin3, LOW);
    digitalWrite(outPin4, HIGH);
    Serial.println("Belok Kiri");
  } 
  else if (GamePad.isRightPressed()) {  // Belok Kanan
    digitalWrite(outPin1, HIGH);
    digitalWrite(outPin2, LOW);
    digitalWrite(outPin3, LOW);
    digitalWrite(outPin4, LOW);
    Serial.println("Belok Kanan");
  } 
  else if (GamePad.isSquarePressed()) { //Stop
    digitalWrite(outPin1, LOW);
    digitalWrite(outPin2, LOW);
    digitalWrite(outPin3, LOW);
    digitalWrite(outPin4, LOW);
    Serial.println("Stop");
  }
  else {
    // Tidak ada tombol ditekan → berhenti
    digitalWrite(outPin1, LOW);
    digitalWrite(outPin2, LOW);
    digitalWrite(outPin3, LOW);
    digitalWrite(outPin4, LOW);
    Serial.println("Stop");
  }

  delay(10); // jeda kecil agar task Bluetooth tidak terganggu
}
