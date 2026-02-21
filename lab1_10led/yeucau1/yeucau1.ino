// Code Arduino: 10 LED sáng dần trái -> phải, tắt dần phải -> trái, delay 2s rồi lặp

const int ledPins[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};  // Các chân nối LED (trái -> phải)
const int numLeds = 10;
const int delayTime = 200;  // Thời gian delay giữa các bước (ms) - bạn có thể điều chỉnh để nhanh/chậm hơn

void setup() {
  for (int i = 0; i < numLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);  // Tắt hết lúc khởi động
  }
}

void loop() {
  // Bước 1: Sáng dần từ trái sang phải (LED 0 -> LED 9)
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(ledPins[i], HIGH);
    delay(delayTime);
  }

  // Bước 2: Tắt dần từ phải sang trái (LED 9 -> LED 0)
  for (int i = numLeds - 1; i >= 0; i--) {
    digitalWrite(ledPins[i], LOW);
    delay(delayTime);
  }

  // Dừng 2 giây trước khi lặp lại
  delay(0);
}