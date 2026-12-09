#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const char* SPOT_NAMES[2] = {"A1", "A2"};
const uint8_t BUTTON_PINS[2] = {2, 5};
const uint8_t GREEN_PINS[2]  = {3, 6};
const uint8_t RED_PINS[2]    = {4, 7};
const uint8_t FULL_LED_PIN   = 8;

const unsigned long DEBOUNCE_MS = 35;

LiquidCrystal_I2C lcd(0x27, 16, 2);
uint8_t lcdAddr = 0x27;

bool occupied[2] = {false, false};
bool lastRawButton[2] = {HIGH, HIGH};
bool stableButton[2] = {HIGH, HIGH};
unsigned long lastButtonChange[2] = {0, 0};

bool i2cAddressExists(uint8_t addr) {
  Wire.beginTransmission(addr);
  return (Wire.endTransmission() == 0);
}

void initLcd() {
  Wire.begin();
  if (i2cAddressExists(0x27)) {
    lcdAddr = 0x27;
  } else if (i2cAddressExists(0x3F)) {
    lcdAddr = 0x3F;
  }
  lcd = LiquidCrystal_I2C(lcdAddr, 16, 2);
  lcd.init();
  lcd.backlight();
}

uint8_t freeSpotCount() {
  return (occupied[0] ? 0 : 1) + (occupied[1] ? 0 : 1);
}

void updateLeds() {
  for (uint8_t i = 0; i < 2; ++i) {
    digitalWrite(GREEN_PINS[i], occupied[i] ? LOW : HIGH);
    digitalWrite(RED_PINS[i],   occupied[i] ? HIGH : LOW);
  }
  digitalWrite(FULL_LED_PIN, freeSpotCount() == 0 ? HIGH : LOW);
}

void updateLcd() {
  const uint8_t freeCount = freeSpotCount();
  lcd.clear();

  // 1. sor: szabad helyek szama vagy TELTHAZ
  lcd.setCursor(0, 0);
  if (freeCount == 0) {
    lcd.print("TELTHAZ! Szab:0");
  } else {
    lcd.print("Szabad hely: ");
    lcd.print(freeCount);
    lcd.print("/2");
  }

  // 2. sor: melyik hely szabad (A1 / A2)
  lcd.setCursor(0, 1);
  if (!occupied[0] && !occupied[1]) {
    lcd.print("Szabad: A1, A2");
  } else if (!occupied[0] && occupied[1]) {
    lcd.print("A2 foglalt->A1 sz");
  } else if (occupied[0] && !occupied[1]) {
    lcd.print("A1 foglalt->A2 sz");
  } else {
    lcd.print("A1, A2 FOGLALT");
  }
}

void printStatus() {
  const uint8_t freeCount = freeSpotCount();
  Serial.print(SPOT_NAMES[0]);
  Serial.print(": ");
  Serial.print(occupied[0] ? "FOGLALT" : "SZABAD");
  Serial.print(" | ");
  Serial.print(SPOT_NAMES[1]);
  Serial.print(": ");
  Serial.print(occupied[1] ? "FOGLALT" : "SZABAD");
  Serial.print(" -> Szabad helyek: ");
  Serial.print(freeCount);
  Serial.print(" / 2");
  if (freeCount == 0) {
    Serial.print("  [TELTHAZ]");
  }
  Serial.println();
}

void toggleSpot(uint8_t spot) {
  occupied[spot] = !occupied[spot];
  updateLeds();
  updateLcd();
  Serial.print("Valtozas itt: ");
  Serial.println(SPOT_NAMES[spot]);
  printStatus();
}

void pollButtons() {
  const unsigned long now = millis();
  for (uint8_t i = 0; i < 2; ++i) {
    const bool raw = digitalRead(BUTTON_PINS[i]);
    if (raw != lastRawButton[i]) {
      lastRawButton[i] = raw;
      lastButtonChange[i] = now;
    }
    if ((now - lastButtonChange[i]) >= DEBOUNCE_MS && raw != stableButton[i]) {
      stableButton[i] = raw;
      if (stableButton[i] == LOW) {
        toggleSpot(i);
      }
    }
  }
}

void setup() {
  Serial.begin(9600);

  for (uint8_t i = 0; i < 2; ++i) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    pinMode(GREEN_PINS[i], OUTPUT);
    pinMode(RED_PINS[i], OUTPUT);
  }
  pinMode(FULL_LED_PIN, OUTPUT);

  initLcd();
  updateLeds();
  updateLcd();

  Serial.println("Okos parkolohely (A1, A2) + LCD kesz!");
  printStatus();
}

void loop() {
  pollButtons();
}