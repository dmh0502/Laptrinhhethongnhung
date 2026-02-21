// Cấu hình chân PWM cho 3 màu
const int RED_PIN   = 6;
const int GREEN_PIN = 10;
const int BLUE_PIN  = 11;

// Biến lưu trữ giá trị độ sáng hiện tại (mặc định là tắt - 0)
int redVal = 0, greenVal = 0, blueVal = 0;

void setup() {
  Serial.begin(9600);
  
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  Serial.println("Arduino ready! Send format: RxGyBz (e.g., R255G100B50)");
}

void loop() {
  // Kiểm tra xem có dữ liệu trong bộ đệm Serial không
  while (Serial.available() > 0) {
    // Đọc ký tự nhận diện đầu tiên (R, G, hoặc B)
    char header = Serial.read();

    // Xử lý dựa trên ký tự nhận diện
    if (header == 'R' || header == 'r') {
      int val = Serial.parseInt(); 
      redVal = constrain(val, 0, 255); // Giới hạn 0-255
    } 
    else if (header == 'G' || header == 'g') {
      int val = Serial.parseInt();
      greenVal = constrain(val, 0, 255);
    } 
    else if (header == 'B' || header == 'b') {
      int val = Serial.parseInt();
      blueVal = constrain(val, 0, 255);
    }
    
    // Cập nhật ngay lập tức độ sáng cho các đèn
    applyBrightness();
  }
}

void applyBrightness() {
  analogWrite(RED_PIN, redVal);
  analogWrite(GREEN_PIN, greenVal);
  analogWrite(BLUE_PIN, blueVal);
}