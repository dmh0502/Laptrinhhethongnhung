// Định nghĩa các chân điều khiển LED (phải là chân PWM)
const int pinR = 6;
const int pinG = 10;
const int pinB = 11;

// Lưu trữ giá trị hiện tại của đèn
int currentR = 0;
int currentG = 0;
int currentB = 0;

void setup() {
  Serial.begin(9600); // Mở cổng Serial ở tốc độ 9600
  
  pinMode(pinR, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(pinB, OUTPUT);
  
}

void loop() {
  // Kiểm tra xem có dữ liệu từ máy tính gửi xuống không
  while (Serial.available() > 0) {
    char key = Serial.read(); // Đọc ký tự đầu tiên (R, G hoặc B)

    if (key == 'R' || key == 'r') {
      int val = Serial.parseInt(); // Đọc số nguyên đi sau chữ R
      currentR = constrain(val, 0, 255); // Giới hạn trong khoảng 0-255
    } 
    else if (key == 'G' || key == 'g') {
      int val = Serial.parseInt();
      currentG = constrain(val, 0, 255);
    } 
    else if (key == 'B' || key == 'b') {
      int val = Serial.parseInt();
      currentB = constrain(val, 0, 255);
    }
    
    // Sau khi xử lý xong các ký tự trong hàng đợi, cập nhật độ sáng
    updateLEDs();
  }
}

void updateLEDs() {
  analogWrite(pinR, currentR);
  analogWrite(pinG, currentG);
  analogWrite(pinB, currentB);
}