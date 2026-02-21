// Code Arduino: 10 LED sáng dần (mờ → rõ) theo biến trở

const int potPin = A0;                    // Chân đọc biến trở
const int ledPins[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};  // 10 chân LED (trái → phải)
const int numLeds = 10;

void setup() {
  for (int i = 0; i < numLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
  Serial.begin(9600);  // Optional: để xem giá trị trên Serial Monitor
}

void loop() {
  int potValue = analogRead(potPin);              // Đọc giá trị 0-1023
  int level = map(potValue, 0, 1023, 0, numLeds * 255);  // Chuyển thành 0 đến 2550

  // Tính số LED sáng đầy và độ sáng của LED đang "fill"
  int fullLeds = level / 255;                     // Số LED sáng tối đa
  int partialBrightness = level % 255;            // Độ sáng của LED tiếp theo

  // Điều khiển từng LED
  for (int i = 0; i < numLeds; i++) {
    if (i < fullLeds) {
      analogWrite(ledPins[i], 255);               // Sáng tối đa
    } else if (i == fullLeds) {
      analogWrite(ledPins[i], partialBrightness); // Sáng mờ → rõ dần
    } else {
      analogWrite(ledPins[i], 0);                 // Tắt
    }
  }

  // Optional: In giá trị ra Serial Monitor để debug
  // Serial.println(potValue);

  delay(50);  // Delay nhỏ để mượt, không cần quá nhanh
}