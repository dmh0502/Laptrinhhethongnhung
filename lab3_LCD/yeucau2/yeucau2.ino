#include <LiquidCrystal.h>   // Thư viện LCD
#include <DHT.h>             // Thư viện DHT

// Định nghĩa chân DHT
#define DHTPIN 7             // Chân DATA của DHT nối với pin 7
#define DHTTYPE DHT11        // Nếu dùng DHT22 thì đổi thành DHT22

// Khởi tạo đối tượng DHT
DHT dht(DHTPIN, DHTTYPE);

// Khởi tạo LCD (giữ nguyên chân như trước)
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);  // RS, E, D4, D5, D6, D7

void setup() {
  lcd.begin(16, 2);      // Khởi tạo LCD 16x2
  lcd.clear();           // Xóa màn hình
  
  dht.begin();           // Khởi tạo cảm biến DHT
  
  
  lcd.setCursor(0, 0);
  lcd.print("Nhiet do:");
}

void loop() {
  delay(2000);  

  float temperature = dht.readTemperature();  

  if (isnan(temperature)) {
    lcd.setCursor(0, 1);
    lcd.print(" Loi cam bien!  ");
    return;
  }

  // Xóa dòng 2 cũ và in nhiệt độ mới
  lcd.setCursor(0, 1);
  lcd.print("                ");          
  
  lcd.setCursor(0, 1);
  lcd.print(temperature, 1);              
  lcd.print(" C");                         