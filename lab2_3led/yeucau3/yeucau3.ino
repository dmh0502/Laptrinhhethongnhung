int redPin = 6;
int greenPin = 10;
int bluePin = 11;

int redValue = 0;
int greenValue = 0;
int blueValue = 0;
unsigned long duration = 0;
bool hasDuration = false; 

String inputString = "";

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  Serial.begin(9600);
  Serial.println("Nhap dang: RxGyBzDt (Vidu: R255G0B0D1000)");
}

void loop() {
  if (Serial.available() > 0) {
    inputString = Serial.readStringUntil('\n');
    inputString.trim();

    if (inputString.length() > 0) {
      processData(inputString);

      // In thông tin phản hồi ra Serial Monitor
      Serial.print("Input -> R:"); Serial.print(redValue);
      Serial.print(" G:"); Serial.print(greenValue);
      Serial.print(" B:"); Serial.print(blueValue);
      
      if (hasDuration) {
        Serial.print(" D:"); Serial.println(duration);
        
        // Nếu D > 0: Sáng trong thời gian duration rồi reset
        if (duration > 0) {
          analogWrite(redPin, redValue);
          analogWrite(greenPin, greenValue);
          analogWrite(bluePin, blueValue);
          
          delay(duration); // Chờ hết thời gian
          
          // Thực hiện Reset sau khi chạy xong thời gian
          resetAll();
          Serial.println(">> Timer Done: All values reset to 0.");
        } else {
          // Nếu D = 0: Reset và tắt đèn ngay lập tức
          resetAll();
          Serial.println(" -> (D=0: LEDs OFF & Values Reset)");
        }
      } else {
        // Trường hợp không nhập D: Sáng liên tục theo giá trị đã nhập
        Serial.println(" D: None (Always ON)");
        analogWrite(redPin, redValue);
        analogWrite(greenPin, greenValue);
        analogWrite(bluePin, blueValue);
      }
    }
  }
}

// Hàm thực hiện tắt đèn và đưa toàn bộ biến về 0
void resetAll() {
  redValue = 0;
  greenValue = 0;
  blueValue = 0;
  duration = 0;
  hasDuration = false;
  
  analogWrite(redPin, 0);
  analogWrite(greenPin, 0);
  analogWrite(bluePin, 0);
}

void processData(String data) {
  int indexR = data.indexOf('R');
  int indexG = data.indexOf('G');
  int indexB = data.indexOf('B');
  int indexD = data.indexOf('D');

  hasDuration = (indexD != -1);

  if (indexR != -1) {
    int end = findEnd(data, indexR);
    redValue = data.substring(indexR + 1, end).toInt();
  }
  if (indexG != -1) {
    int end = findEnd(data, indexG);
    greenValue = data.substring(indexG + 1, end).toInt();
  }
  if (indexB != -1) {
    int end = findEnd(data, indexB);
    blueValue = data.substring(indexB + 1, end).toInt();
  }
  if (indexD != -1) {
    int end = findEnd(data, indexD);
    duration = data.substring(indexD + 1, end).toInt();
  }

  redValue = constrain(redValue, 0, 255);
  greenValue = constrain(greenValue, 0, 255);
  blueValue = constrain(blueValue, 0, 255);
}

int findEnd(String data, int startIndex) {
  int end = data.length();
  String markers = "RGBD";

  for (int i = startIndex + 1; i < data.length(); i++) {
    if (markers.indexOf(data[i]) != -1) {
      return i;
    }
  }
  return end;
}