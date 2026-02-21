int ledPins[10] = {2,3,4,5,6,7,8,9,10,11};

// Thứ tự sáng: 1,3,5,7,9,10,8,6,4,2
int sequence[10] = {0,2,4,6,8,9,7,5,3,1};

void setup() {
  for (int i = 0; i < 10; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  for (int i = 0; i < 10; i++) {
    // Tắt tất cả LED
    for (int j = 0; j < 10; j++) {
      digitalWrite(ledPins[j], LOW);
    }

    // Bật LED theo thứ tự
    digitalWrite(ledPins[sequence[i]], HIGH);
    delay(300); // chỉnh tốc độ tại đây
  }
}