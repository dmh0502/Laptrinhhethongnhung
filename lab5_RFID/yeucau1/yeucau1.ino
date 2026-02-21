#include <SPI.h>
#include <MFRC522.h>

// Định nghĩa chân kết nối
#define SS_PIN 10    // SDA
#define RST_PIN 9    // RST
#define LED_PIN 7    // Chân LED (bạn có thể đổi)

MFRC522 rfid(SS_PIN, RST_PIN);

// UID của 2 thẻ
byte uidTrangBay[] = {0x31, 0x73, 0xCF, 0x16};  // Thẻ trắng
byte uidXanh[] = {0x47, 0xE1, 0xC1, 0x01};      // Thẻ xanh

// Biến trạng thái
enum State {
  LED_OFF,        // Đèn tắt
  LED_ON,         // Đèn sáng
  LED_BLINKING    // Đèn nhấp nháy
};

State currentState = LED_OFF;
unsigned long lastScanTime = 0;
unsigned long blinkTimer = 0;
bool ledBlinkState = false;
int whiteScanCount = 0;  // Đếm số lần quét thẻ trắng liên tiếp

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  Serial.println("Hệ thống RFID sẵn sàng!");
  Serial.println("- Thẻ trắng 1 lần: Đèn sáng");
  Serial.println("- Thẻ trắng 2 lần liên tiếp: Đèn tắt");
  Serial.println("- Thẻ xanh: Đèn nhấp nháy");
  Serial.println();
}

void loop() {
  // Xử lý nhấp nháy nếu đang ở chế độ BLINKING
  if (currentState == LED_BLINKING) {
    if (millis() - blinkTimer >= 500) {  // Nhấp nháy mỗi 500ms
      blinkTimer = millis();
      ledBlinkState = !ledBlinkState;
      digitalWrite(LED_PIN, ledBlinkState);
    }
  }
  
  // Kiểm tra có thẻ mới không
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }
  
  // Đọc thẻ
  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }
  
  // Kiểm tra xem thẻ nào được quét
  if (checkUID(rfid.uid.uidByte, uidTrangBay, 4)) {
    // Thẻ trắng được quét
    handleWhiteCard();
  } 
  else if (checkUID(rfid.uid.uidByte, uidXanh, 4)) {
    // Thẻ xanh được quét
    handleBlueCard();
  }
  else {
    Serial.println("Thẻ không xác định!");
  }
  
  // Dừng đọc thẻ hiện tại
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  
  delay(500);  // Chống quét liên tục quá nhanh
}

// Hàm so sánh UID
bool checkUID(byte *uid1, byte *uid2, byte length) {
  for (byte i = 0; i < length; i++) {
    if (uid1[i] != uid2[i]) {
      return false;
    }
  }
  return true;
}

// Xử lý khi quét thẻ trắng
void handleWhiteCard() {
  unsigned long currentTime = millis();
  
  // Kiểm tra nếu quét trong vòng 2 giây thì tính là liên tiếp
  if (currentTime - lastScanTime < 1500) {
    whiteScanCount++;
  } else {
    whiteScanCount = 1;  // Reset về lần đầu
  }
  
  lastScanTime = currentTime;
  
  Serial.print("Thẻ trắng - Lần quét: ");
  Serial.println(whiteScanCount);
  
  if (whiteScanCount == 1) {
    // Quét lần 1: Bật đèn sáng
    currentState = LED_ON;
    digitalWrite(LED_PIN, HIGH);
    Serial.println("→ Đèn SÁNG");
  } 
  else if (whiteScanCount >= 2) {
    // Quét lần 2 liên tiếp: Tắt đèn
    currentState = LED_OFF;
    digitalWrite(LED_PIN, LOW);
    whiteScanCount = 0;  // Reset
    Serial.println("→ Đèn TẮT");
  }
}

// Xử lý khi quét thẻ xanh
void handleBlueCard() {
  Serial.println("Thẻ xanh - Đèn NHẤP NHÁY");
  currentState = LED_BLINKING;
  blinkTimer = millis();
  whiteScanCount = 0;  // Reset đếm thẻ trắng
}
