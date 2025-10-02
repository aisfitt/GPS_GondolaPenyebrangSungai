#include <WiFi.h>
#include <ESP32Servo.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);
#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

#define tombol_kanan  15
#define tombol_tengah 14
#define tombol_kiri    4
#define buzzer    25
#define RXD2      16
#define TXD2      17
#define pwmka     18
#define dirka     19
const int freq = 30000;
const int pwmkanan = 0;
const int resolution = 8; //maks 255 krn data 8 bit
char input_bluetooth;
double berat_kambing;
String dataIn,ID_Card="------------";
boolean parsing=false;

int i;
bool online,oke;
char buff[20];
void setup() {
  lcd.backlight(); lcd.init();
  lcd.setCursor(0,0); lcd.print("Booting...");
  Serial.begin(115200);
  SerialBT.begin("GPS KoSSMI"); // Nama Bluetooth
  pinMode(pwmka,OUTPUT);
  pinMode(dirka,OUTPUT);
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  ledcSetup(pwmkanan, freq, resolution);
  ledcAttachPin(pwmka, pwmkanan);
  
  Serial.println("Booting");
  /*
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.waitForConnectResult() != WL_CONNECTED) {
    //Serial.println("Connection Failed! Rebooting...");
    lcd.setCursor(0,1); lcd.print("Internet Failed!");
    lcd.setCursor(0,0); lcd.print("= OFFLINE MODE =");
    delay(5000);
    //ESP.restart();
    online = 1;
    goto langsung;
  }
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("ok");
    signupOK = true;
  }
  else {
    Serial.printf("%s\n", config.signer.signupError.message.c_str());
  }  
  config.token_status_callback = tokenStatusCallback; //see addons/TokenHelper.h  
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("Ready");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  lcd.setCursor(0,1); lcd.print(WiFi.localIP());
  */
  langsung:
  pinMode(tombol_kanan,INPUT_PULLUP);
  pinMode(tombol_tengah,INPUT_PULLUP); 
  pinMode(tombol_kiri,INPUT_PULLUP);
  pinMode(buzzer,OUTPUT);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  lcd.setCursor(0,0); lcd.print("Gondala> TOMBOL,");
  lcd.setCursor(0,1); lcd.print("BLUETOOTH / RFID"); 
}

void maju(byte kanan) {
  ledcWrite(pwmkanan, kanan); digitalWrite(dirka,LOW);
} 

void mundur(byte kanan) {
  ledcWrite(pwmkanan, 255-kanan); digitalWrite(dirka,HIGH);
}

void stops() {
  ledcWrite(pwmkanan, 0); digitalWrite(dirka,LOW);
}

void loop() {
  if(SerialBT.available()) {
    input_bluetooth = SerialBT.read();
    Serial.write(input_bluetooth);
    if     (input_bluetooth == 'F') { maju(150);   Serial.println("MAJU"); 
                                      lcd.setCursor(0,1); lcd.print("= GONDALA MAJU ="); }
    else if(input_bluetooth == 'B') { mundur(150); Serial.println("MUNDUR"); 
                                      lcd.setCursor(0,1); lcd.print("=GONDALA MUNDUR="); }
    else if(input_bluetooth == 'S') { stops(); Serial.println("STOPS"); 
                                      lcd.setCursor(0,1); lcd.print("BLUETOOTH or IOT"); }
  }
  
  if(Serial2.available()>0) {
    char inChar = (char)Serial2.read();
    //Serial.print(inChar,HEX); Serial.print(",");
    
    if(inChar == 2) oke = 1;
    if(oke) {
      buff[i] = inChar;
      i++;
    }
    if(inChar == 3) { oke=0; i=0; Serial2.end(); parsing = true; }
  }
  if(parsing) {
    //Serial2.end();
    parsing=false;
    String datanya(buff);
    dataIn = datanya.substring(1, 13);
    ID_Card = dataIn;
    Serial.print("#"); Serial.println(dataIn);
    //dataIn="";  
    dataIn.remove(0);
    //Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  }
  
  if(digitalRead(tombol_kanan)==0) {
    digitalWrite(buzzer,HIGH); delay(100); digitalWrite(buzzer,LOW); delay(100);
    digitalWrite(buzzer,HIGH); delay(100); digitalWrite(buzzer,LOW); delay(100);
    lcd.setCursor(0,0); lcd.print("= MODE TOMBOL! =");
    lcd.setCursor(0,1); lcd.print("GONDALA START...");
    mundur(180); delay(7000);
    stops();
    lcd.setCursor(0,1); lcd.print("=GONDALA FINISH=");
    digitalWrite(buzzer,HIGH); delay(2000); digitalWrite(buzzer,LOW); delay(1000);
    maju(150); delay(8000);
    stops();
    lcd.setCursor(0,0); lcd.print("Gondala> TOMBOL,");
    lcd.setCursor(0,1); lcd.print("BLUETOOTH / RFID");
  }
  else if(digitalRead(tombol_kiri)==0) {
    lcd.setCursor(0,1); lcd.print("= GONDALA MAJU =");
    maju(150); Serial.println("MAJU");
  }
  else if(digitalRead(tombol_tengah)==0) {
    lcd.setCursor(0,1); lcd.print("=GONDALA MUNDUR=");
    mundur(150); Serial.println("MUNDUR");
  }
  else if(digitalRead(tombol_tengah) && digitalRead(tombol_kiri)){
    if(input_bluetooth>0) {}
    else {
      stops();
      
      lcd.setCursor(0,1); lcd.print("BLUETOOTH / RFID");  
    }
  }
  
  if(ID_Card=="0C00D7798C2E" || ID_Card=="0C00D53522CE") {
    lcd.setCursor(0,0); lcd.print("ID="); lcd.print(ID_Card); lcd.print("   ");
    digitalWrite(buzzer,HIGH); delay(100); digitalWrite(buzzer,LOW); delay(100);
    digitalWrite(buzzer,HIGH); delay(100); digitalWrite(buzzer,LOW); delay(100);

    lcd.setCursor(0,0); lcd.print("ID Card>> OKE...");
    lcd.setCursor(0,1); lcd.print("GONDALA START...");
    mundur(180); delay(7000);
    stops();
    lcd.setCursor(0,1); lcd.print("GONDALA FINISH..");
    digitalWrite(buzzer,HIGH); delay(2000); digitalWrite(buzzer,LOW); delay(1000);
    maju(150); delay(7000);
    stops();
    ID_Card="------------";
    dataIn.remove(0);
    Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
    lcd.setCursor(0,0); lcd.print("Gondala> TOMBOL,");
    lcd.setCursor(0,1); lcd.print("BLUETOOTH / RFID");
  } 
  else if(ID_Card=="------------") {}
  else {
    lcd.setCursor(0,0); lcd.print("ID="); lcd.print(ID_Card); lcd.print("   ");
    digitalWrite(buzzer,HIGH); delay(100); digitalWrite(buzzer,LOW); delay(100);
    digitalWrite(buzzer,HIGH); delay(100); digitalWrite(buzzer,LOW); delay(100);
    digitalWrite(buzzer,HIGH); delay(100); digitalWrite(buzzer,LOW); delay(100);
    digitalWrite(buzzer,HIGH); delay(100); digitalWrite(buzzer,LOW); delay(100);   
    lcd.setCursor(0,0); lcd.print("ID Card>> ERROR!");
    lcd.setCursor(0,1); lcd.print("Kartu TDK dkenal");
    ID_Card="------------";
    dataIn.remove(0);
    Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
    lcd.setCursor(0,0); lcd.print("Gondala> TOMBOL,");
    lcd.setCursor(0,1); lcd.print("BLUETOOTH / RFID");
  }  
}
