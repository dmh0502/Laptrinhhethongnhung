// Code Arduino: 10 LED sáng dần từ hai bên vào giữa, tắt dần từ giữa ra ngoài

const int ledPins[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};  // Chân LED từ trái sang phải
const int numLeds = 10;
const int delayTime = 150;  // Thời gian delay giữa các bước (ms) - điều chỉnh để nhanh/chậm hơn

void setup() {
  for (int i = 0; i < numLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);  // Tắt hết khi khởi động
  }
}

void loop() {
  // === PHA 1: Sáng dần từ hai bên vào giữa ===
  // Bật từng cặp LED đối xứng: (0 và 9), (1 và 8), (2 và 7), ...
  for (int i = 0; i < numLeds / 2; i++) {
    digitalWrite(ledPins[i], HIGH);              // Bên trái
    digitalWrite(ledPins[numLeds - 1 - i], HIGH); // Bên phải
    delay(delayTime);
  }

  // Nếu có 10 LED (chẵn) thì đã bật hết, không cần bật thêm LED giữa

  // === PHA 2: Tắt dần từ giữa ra hai bên ===
  // Tắt từng cặp LED đối xứng bắt đầu từ giữa: (4 và 5), (3 và 6), (2 và 7), ...
  for (int i = (numLeds / 2) - 1; i >= 0; i--) {
    digitalWrite(ledPins[i], LOW);                    // Bên trái
    digitalWrite(ledPins[numLeds - 1 - i], LOW);      // Bên phải
    delay(delayTime);
  }

  // Dừng 1-2 giây trước khi lặp lại (tùy ý điều chỉnh)
  delay(0);
}