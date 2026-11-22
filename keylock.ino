
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Keypad.h>
#include <Wire.h>
#include <string.h>

// ========================================
// Hardware configuration
// ========================================

// Display
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// LEDs and buzzer
const int LED_GREEN = 12;
const int LED_RED = 11;
const int BUZZER = 10;

// Keypad
const char keys[4][4] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};

const byte rowPins[4] = { 2, 3, 4, 5 };
const byte colPins[4] = { 6, 7, 8, 9 };

// ========================================
// System states
// ========================================

enum class States {
  UINPUT,
  SUCCESS,
  ERROR
};

enum class Beeps {
  OFF,
  FIRST,
  GAP,
  SECOND
};

// ========================================
// Application configuration
// ========================================

// Authentication
constexpr byte PASSWORD_LENGTH = 8;
const char password[] = "70707070";

// Timing
constexpr unsigned long RESULT_DURATION = 10000;
constexpr unsigned long BEEP_DURATION = 150;
constexpr unsigned long BEEP_INTERVAL = 100;

// Buzzer
constexpr unsigned int BEEP_FREQUENCY = 1500;

// ========================================
// Hardware objects
// ========================================

// Keypad
Keypad keypad(makeKeymap(keys), rowPins, colPins, 4, 4);

// OLED display
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ========================================
// Runtime variables
// ========================================

// Authentication
char inputBuffer[PASSWORD_LENGTH + 1];
byte inputLength = 0;

// System state
States currentState = States::UINPUT;
States previousState = States::UINPUT;

// Buzzer state
Beeps beepCurrentState = Beeps::OFF;

// Timers
unsigned long stateStartTime = 0;
unsigned long beepStartTime = 0;

// ========================================
// Function prototypes
// ========================================

void updateDisplay();
void displayMessage(States state);
void authenticate();
void handleKeypad();

void updateLeds(States state);
void handleResultTimeout();
void updateBuzzer();
void resetAuthentication();

// ========================================
// Setup
// ========================================

void setup() {
  Serial.begin(9600);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");
    while (true) {}
  }

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.clearDisplay();
  display.display();

  updateLeds(currentState);
}

// ========================================
// Main loop
// ========================================

void loop() {
  if (currentState == States::UINPUT) {
    handleKeypad();
  }

  handleResultTimeout();
  updateBuzzer();
}

// ========================================
// Display
// ========================================

void updateDisplay() {
  display.clearDisplay();
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.print("Password:");

  for (byte i = 0; i < inputLength; i++) {
    display.setCursor(i * 6, 20);
    display.print('*');
  }

  display.display();
}

void displayMessage(States state) {
  display.clearDisplay();
  display.setTextSize(1);

  display.setCursor(46, 0);
  display.print("Access");

  display.setTextSize(2);

  if (state == States::SUCCESS) {
    display.setCursor(4, 24);
    display.print("AUTHORIZED");
  } else if (state == States::ERROR) {
    display.setCursor(28, 24);
    display.print("DENIED");
  }

  display.display();
}

// ========================================
// Authentication
// ========================================

void authenticate() {
  if (strcmp(inputBuffer, password) == 0) {
    currentState = States::SUCCESS;
    Serial.println("ACCESS AUTHORIZED");
  } else {
    currentState = States::ERROR;
    Serial.println("ACCESS DENIED");
  }

  stateStartTime = millis();

  updateLeds(currentState);
  displayMessage(currentState);
}

void handleKeypad() {
  char key = keypad.getKey();

  if (key == NO_KEY) {
    return;
  }

  if (key >= '0' && key <= '9') {
    if (inputLength < PASSWORD_LENGTH) {
      inputBuffer[inputLength] = key;
      inputLength++;
    }

    inputBuffer[inputLength] = '\0';

    Serial.println(inputBuffer);
    updateDisplay();

  } else if (key == 'C') {
    if (inputLength > 0) {
      inputLength--;
      inputBuffer[inputLength] = '\0';

      Serial.println(inputBuffer);
      updateDisplay();
    }

  } else if (key == 'D') {
    resetAuthentication();

  } else if (key == '#') {
    if (inputLength == PASSWORD_LENGTH) {
      authenticate();
    }
  }
}

void resetAuthentication() {
  inputLength = 0;
  inputBuffer[0] = '\0';

  Serial.println(inputBuffer);
  updateDisplay();
}

// ========================================
// LEDs
// ========================================

void updateLeds(States state) {
  if (state == States::UINPUT) {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, LOW);

  } else if (state == States::SUCCESS) {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);

  } else if (state == States::ERROR) {
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);
  }
}

// ========================================
// Result timeout
// ========================================

void handleResultTimeout() {
  if (currentState != States::SUCCESS && currentState != States::ERROR) {
    return;
  }

  if (millis() - stateStartTime >= RESULT_DURATION) {
    currentState = States::UINPUT;

    Serial.println("UINPUT");

    resetAuthentication();
    updateLeds(currentState);
  }
}

// ========================================
// Buzzer
// ========================================

void updateBuzzer() {
  if (currentState == States::ERROR && previousState != States::ERROR) {

    beepCurrentState = Beeps::FIRST;

    tone(BUZZER, BEEP_FREQUENCY);
    beepStartTime = millis();
  }

  previousState = currentState;

  if (beepCurrentState == Beeps::FIRST) {
    if (millis() - beepStartTime >= BEEP_DURATION) {
      noTone(BUZZER);

      beepCurrentState = Beeps::GAP;
      beepStartTime = millis();
    }

  } else if (beepCurrentState == Beeps::GAP) {
    if (millis() - beepStartTime >= BEEP_INTERVAL) {
      beepCurrentState = Beeps::SECOND;

      tone(BUZZER, BEEP_FREQUENCY);
      beepStartTime = millis();
    }

  } else if (beepCurrentState == Beeps::SECOND) {
    if (millis() - beepStartTime >= BEEP_DURATION) {
      noTone(BUZZER);
      beepCurrentState = Beeps::OFF;
    }
  }
}
