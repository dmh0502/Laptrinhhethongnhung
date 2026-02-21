// Khai báo chân kết nối với 74HC595
const int dataPin = 11;   // DS/SER
const int clockPin = 12;  // SRCLK
const int latchPin = 10;  // RCLK

// Khai báo chân điều khiển hàng (rows)
const int rowPins[8] = {2, 3, 4, 5, 6, 7, 8, 9};

// Biến lưu tên sinh viên
String studentName = "";

// Hàm đảo ngược bit (mirror horizontal)
byte reverseByte(byte b) {
  byte result = 0;
  for (int i = 0; i < 8; i++) {
    result <<= 1;
    result |= (b & 1);
    b >>= 1;
  }
  return result;
}

// Mảng chứa mẫu ký tự A-Z (8x8) - đã đảo ngược trái phải
const byte alphabet[26][8] = {
  // A
  {0b00111100,
   0b01100110,
   0b01100110,
   0b01111110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b00000000},
  // B
  {0b00111110,
   0b01100110,
   0b01100110,
   0b00111110,
   0b01100110,
   0b01100110,
   0b00111110,
   0b00000000},
  // C
  {0b00111100,
   0b01100110,
   0b00000110,
   0b00000110,
   0b00000110,
   0b01100110,
   0b00111100,
   0b00000000},
  // D
  {0b00011110,
   0b00110110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b00110110,
   0b00011110,
   0b00000000},
  // E
  {0b01111110,
   0b00000110,
   0b00000110,
   0b00111110,
   0b00000110,
   0b00000110,
   0b01111110,
   0b00000000},
  // F
  {0b01111110,
   0b00000110,
   0b00000110,
   0b00111110,
   0b00000110,
   0b00000110,
   0b00000110,
   0b00000000},
  // G
  {0b00111100,
   0b01100110,
   0b00000110,
   0b01110110,
   0b01100110,
   0b01100110,
   0b01111100,
   0b00000000},
  // H
  {0b01100110,
   0b01100110,
   0b01100110,
   0b01111110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b00000000},
  // I
  {0b00111100,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00111100,
   0b00000000},
  // J
  {0b01111000,
   0b00110000,
   0b00110000,
   0b00110000,
   0b00110010,
   0b00110010,
   0b00011100,
   0b00000000},
  // K
  {0b01100110,
   0b00110110,
   0b00011110,
   0b00001110,
   0b00011110,
   0b00110110,
   0b01100110,
   0b00000000},
  // L
  {0b00000110,
   0b00000110,
   0b00000110,
   0b00000110,
   0b00000110,
   0b00000110,
   0b01111110,
   0b00000000},
  // M
  {0b11000110,
   0b11101110,
   0b11111110,
   0b11010110,
   0b11000110,
   0b11000110,
   0b11000110,
   0b00000000},
  // N
  {0b01100110,
   0b01101110,
   0b01111110,
   0b01111110,
   0b01110110,
   0b01100110,
   0b01100110,
   0b00000000},
  // O
  {0b00111100,
   0b01100110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b00111100,
   0b00000000},
  // P
  {0b00111110,
   0b01100110,
   0b01100110,
   0b00111110,
   0b00000110,
   0b00000110,
   0b00000110,
   0b00000000},
  // Q
  {0b00111100,
   0b01100110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b00111100,
   0b01110000,
   0b00000000},
  // R
  {0b00111110,
   0b01100110,
   0b01100110,
   0b00111110,
   0b00011110,
   0b00110110,
   0b01100110,
   0b00000000},
  // S
  {0b00111100,
   0b01100110,
   0b00000110,
   0b00111100,
   0b01100000,
   0b01100110,
   0b00111100,
   0b00000000},
  // T
  {0b01111110,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00000000},
  // U
  {0b01100110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b00111100,
   0b00000000},
  // V
  {0b01100110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b01100110,
   0b00111100,
   0b00011000,
   0b00000000},
  // W
  {0b11000110,
   0b11000110,
   0b11000110,
   0b11010110,
   0b11111110,
   0b11101110,
   0b11000110,
   0b00000000},
  // X
  {0b01100110,
   0b01100110,
   0b00111100,
   0b00011000,
   0b00111100,
   0b01100110,
   0b01100110,
   0b00000000},
  // Y
  {0b01100110,
   0b01100110,
   0b01100110,
   0b00111100,
   0b00011000,
   0b00011000,
   0b00011000,
   0b00000000},
  // Z
  {0b01111110,
   0b01100000,
   0b00110000,
   0b00011000,
   0b00001100,
   0b00000110,
   0b01111110,
   0b00000000}
};

void setup() {
  // Khởi tạo Serial
  Serial.begin(9600);
  Serial.println("=== CHUONG TRINH HIEN THI TEN SINH VIEN ===");
  Serial.println("Nhap ten sinh vien (chi chu cai, khong dau):");
  
  // Thiết lập chân 74HC595
  pinMode(dataPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  
  // Thiết lập chân điều khiển hàng
  for (int i = 0; i < 8; i++) {
    pinMode(rowPins[i], OUTPUT);
    digitalWrite(rowPins[i], HIGH); // Tắt tất cả hàng (common cathode)
  }
}

void loop() {
  // Đọc dữ liệu từ Serial
  if (Serial.available() > 0) {
    studentName = Serial.readStringUntil('\n');
    studentName.trim(); // Xóa khoảng trắng đầu/cuối
    studentName.toUpperCase(); // Chuyển sang chữ hoa
    
    if (studentName.length() > 0) {
      Serial.print("Ten sinh vien: ");
      Serial.println(studentName);
      Serial.print("Hien thi chu cai dau: ");
      Serial.println(studentName.charAt(0));
      Serial.println("---");
    }
  }
  
  // Hiển thị chữ cái đầu nếu có tên
  if (studentName.length() > 0) {
    char firstChar = studentName.charAt(0);
    
    // Kiểm tra nếu là chữ cái A-Z
    if (firstChar >= 'A' && firstChar <= 'Z') {
      int index = firstChar - 'A'; // Tính index trong mảng alphabet
      displayCharacter(alphabet[index]);
    }
  }
}

// Hàm hiển thị ký tự lên LED matrix
void displayCharacter(const byte pattern[8]) {
  // Quét từng hàng
  for (int row = 0; row < 8; row++) {
    // Tắt tất cả hàng
    for (int i = 0; i < 8; i++) {
      digitalWrite(rowPins[i], HIGH);
    }
    
    // Gửi dữ liệu cột qua 74HC595
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, pattern[row]);
    digitalWrite(latchPin, HIGH);
    
    // Bật hàng hiện tại
    digitalWrite(rowPins[row], LOW);
    
    // Delay nhỏ để mắt thấy được (POV - Persistence of Vision)
    delayMicroseconds(500);
  }
}