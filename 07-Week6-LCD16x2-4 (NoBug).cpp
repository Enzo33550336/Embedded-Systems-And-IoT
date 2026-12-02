bool lastReading = HIGH;          // ค่าที่อ่านดิบๆ ของรอบก่อน (ใช้ตรวจว่ามีการสั่น/เปลี่ยนไหม)
bool buttonState = HIGH;          // สถานะที่ "นิ่งแล้ว" และยอมรับแล้ว

void loop() {
  bool reading = digitalRead(BUTTON_PIN);   // อ่านค่าดิบตอนนี้

  if (reading != lastReading) {             // ค่าดิบเปลี่ยนจากรอบก่อน (อาจสั่นอยู่)
    lastDebounceTime = millis();            // เริ่มนับเวลารอใหม่
  }

  if (millis() - lastDebounceTime > DEBOUNCE_DELAY) { // ค่าดิบนิ่งเกิน 30 ms แล้ว
    if (reading != buttonState) {           // ค่าที่นิ่งแล้ว ต่างจากสถานะที่ยอมรับไว้ = เปลี่ยนจริง
      buttonState = reading;                // ยอมรับสถานะใหม่
      if (buttonState == LOW) {             // ถ้าเปลี่ยนเป็น LOW = เพิ่งกดจริง
        count++;                            // นับเพิ่ม 1
        updateDisplay();                    // อัปเดตจอ
      }
    }
  }

  lastReading = reading;                    // เก็บค่าดิบไว้เทียบรอบหน้า
}
