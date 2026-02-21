// ====== Chân 74HC595 ======
#define DATA_PIN  11   // DS
#define CLOCK_PIN 12   // SHCP
#define LATCH_PIN 10   // STCP

// ====== Chân hàng LED ======
int rowPins[8] = {2, 3, 4, 5, 6, 7, 8, 9};

// 1 = LED sáng, 0 = LED tắt
byte letter[8] = {
   0b01111110,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00000000
};

void setup() {
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);
  for (int i = 0; i < 8; i++) {
    pinMode(rowPins[i], OUTPUT);
    digitalWrite(rowPins[i], HIGH); // tắt hàng (cathode)
  }
}
void loop() {
  displayLetter(letter);
}
// ====== Hàm hiển thị ======
void displayLetter(byte *pattern) {
  for (int row = 0; row < 8; row++) {
    // Tắt tất cả hàng
    for (int i = 0; i < 8; i++) {
      digitalWrite(rowPins[i], HIGH);
    }
    // Gửi dữ liệu cột
    digitalWrite(LATCH_PIN, LOW);
    shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, pattern[row]);
    digitalWrite(LATCH_PIN, HIGH);

    // Bật hàng hiện tại
    digitalWrite(rowPins[row], LOW);

    delayMicroseconds(1200); // chỉnh để chữ nét hơn
  }
}
