// Khai báo chân kết nối với 74HC595
const int dataPin = 11;   // DS/SER
const int clockPin = 12;  // SRCLK
const int latchPin = 10;  // RCLK

// Khai báo chân điều khiển hàng (rows)
const int rowPins[8] = {2, 3, 4, 5, 6, 7, 8, 9};

// Biến lưu tên sinh viên
String studentName = "";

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

// Mảng pattern trống (khoảng trắng)
const byte spacePattern[8] = {
  0b00000000,
  0b00000000,
  0b00000000,
  0b00000000,
  0b00000000,
  0b00000000,
  0b00000000,
  0b00000000
};

void setup() {
  // Khởi tạo Serial
  Serial.begin(9600);
  Serial.println("=== CHUONG TRINH HIEN THI TEN SINH VIEN (SCROLL) ===");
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
      Serial.println("Bat dau cuon chu...");
      Serial.println("---");
    }
  }
  
  // Hiển thị cuộn tên nếu có
  if (studentName.length() > 0) {
    scrollText(studentName);
  }
}

// Hàm cuộn text từ phải sang trái
void scrollText(String text) {
  // Tạo buffer chứa toàn bộ text
  int totalChars = text.length();
  int bufferWidth = totalChars * 9; // Mỗi ký tự 8 pixel + 1 khoảng trắng
  
  // Tạo mảng buffer lớn để chứa toàn bộ text
  byte textBuffer[8][bufferWidth];
  
  // Xóa buffer
  for (int row = 0; row < 8; row++) {
    for (int col = 0; col < bufferWidth; col++) {
      textBuffer[row][col] = 0;
    }
  }
  
  // Đổ dữ liệu các ký tự vào buffer
  int currentPos = 0;
  for (int i = 0; i < text.length(); i++) {
    char c = text.charAt(i);
    const byte* charPattern;
    
    if (c == ' ') {
      charPattern = spacePattern;
    } else if (c >= 'A' && c <= 'Z') {
      charPattern = alphabet[c - 'A'];
    } else {
      charPattern = spacePattern;
    }
    
    // Copy ký tự vào buffer
    for (int row = 0; row < 8; row++) {
      for (int col = 0; col < 8; col++) {
        if (charPattern[row] & (1 << col)) {
          textBuffer[row][currentPos + col] = 1;
        }
      }
    }
    
    currentPos += 9; // 8 pixel + 1 khoảng trắng
  }
  
  // Cuộn từ phải sang trái
  for (int offset = 0; offset < bufferWidth + 8; offset++) {
    unsigned long frameStart = millis();
    
    // Hiển thị 1 frame trong khoảng 50ms
    while (millis() - frameStart < 100) {
      // Tạo display buffer cho frame hiện tại
      byte displayBuffer[8];
      
      for (int row = 0; row < 8; row++) {
        displayBuffer[row] = 0;
        
        // Lấy 8 pixel từ vị trí offset
        for (int col = 0; col < 8; col++) {
          int sourceCol = offset - (7 - col);
          
          if (sourceCol >= 0 && sourceCol < bufferWidth) {
            if (textBuffer[row][sourceCol]) {
              displayBuffer[row] |= (1 << col);
            }
          }
        }
      }
      
      // Hiển thị frame
      displayCharacter(displayBuffer);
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