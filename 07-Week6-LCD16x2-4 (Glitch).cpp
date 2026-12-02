#include <Wire.h>                 // ไลบรารีสื่อสารแบบ I2C (SDA/SCL)
#include <LiquidCrystal_I2C.h>    // ไลบรารีควบคุมจอ LCD ผ่านโมดูล I2C

LiquidCrystal_I2C lcd(0x27, 16, 2); // สร้างออบเจ็กต์ lcd | 0x27 = address | 16 คอลัมน์ | 2 แถว

constexpr int BUTTON_PIN = 14;                // ปุ่มต่อที่ขา GPIO 14 (constexpr = ค่าคงที่ ตอนคอมไพล์)
constexpr unsigned long DEBOUNCE_DELAY = 30;  // เวลาหน่วงกันสัญญาณกระเด้ง 30 ms
                                              // ปุ่มจริงตอนกดจะสั่น เช่น HIGH-LOW-HIGH-LOW ภายในไม่กี่ ms ต้องรอให้นิ่งก่อน

int count = 0;                    // ตัวแปรเก็บจำนวนครั้งที่กด เริ่มที่ 0
bool lastButtonState = HIGH;      // เก็บสถานะปุ่มของรอบก่อน (เริ่มเป็น HIGH เพราะ PULLUP ปล่อยปุ่ม = HIGH)
unsigned long lastDebounceTime = 0; // เก็บเวลา (ms) ล่าสุดที่สถานะปุ่มเปลี่ยน
                                    // ใช้ unsigned long เพราะ millis() คืนค่าเป็นชนิดนี้

void updateDisplay() {            // ฟังก์ชันที่เราเขียนเอง ไว้อัปเดตจอ (เรียกใช้ซ้ำได้ ไม่ต้องเขียนซ้ำ)
  lcd.setCursor(0, 0);            // ไปที่คอลัมน์ 0 แถว 0 (มุมซ้ายบน)
  lcd.print("Count: ");           // พิมพ์ป้ายข้อความ
  lcd.print(count);               // พิมพ์ค่า count ต่อท้าย เช่น count = 5 → "Count: 5"
  lcd.print("   ");               // พิมพ์ช่องว่าง 3 ตัวลบเลขเก่าที่ค้าง (เช่น 100 ไป 5 จะไม่เหลือ "Count: 500")
}                                 // จบ updateDisplay()

void setup() {                    // ทำงานครั้งเดียวตอนเปิดบอร์ด
  Wire.begin(22, 23);             // เริ่ม I2C กำหนด SDA = 22, SCL = 23
  pinMode(BUTTON_PIN, INPUT_PULLUP); // ขา 14 เป็นอินพุต + เปิด pull-up ภายใน (ปล่อย = HIGH, กด = LOW)

  lcd.init();                     // เริ่มต้นจอ LCD
  lcd.backlight();                // เปิดไฟพื้นหลัง
  updateDisplay();                // แสดง "Count: 0" ครั้งแรก
}                                 // จบ setup()

void loop() {                     // วนซ้ำตลอด
  bool currentButtonState = digitalRead(BUTTON_PIN); // อ่านสถานะปุ่มตอนนี้ (HIGH = ปล่อย, LOW = กด)

  if (currentButtonState != lastButtonState) { // ถ้าสถานะตอนนี้ ≠ รอบก่อน แปลว่าปุ่มเพิ่งเปลี่ยน (อาจกดจริงหรือแค่สั่น)
    lastDebounceTime = millis();  // จดเวลาปัจจุบันไว้ (millis() = เวลาตั้งแต่เปิดบอร์ด หน่วย ms) เพื่อเริ่มนับเวลารอใหม่
  }                               // จบ if

  if (millis() - lastDebounceTime > DEBOUNCE_DELAY) { // ถ้าผ่านมานานกว่า 30 ms นับจากการเปลี่ยนครั้งล่าสุด = สัญญาณนิ่งแล้ว
    if (currentButtonState == LOW && lastButtonState == HIGH) { // ตอนนี้ LOW และรอบก่อน HIGH = จังหวะ "เพิ่งกดลง"
      count = count + 1;          // เพิ่มค่า count ทีละ 1 (เขียนสั้นได้ว่า count++)
      updateDisplay();            // อัปเดตจอ เช่น count = 3 → "Count: 3"
    }                             // จบ if ข้างใน
  }                               // จบ if debounce

  lastButtonState = currentButtonState; // เก็บสถานะรอบนี้ไว้เทียบในรอบถัดไป
}                                 // จบ loop()
