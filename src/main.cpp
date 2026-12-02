#include "WString.h"
#include <Arduino.h>
#include <map>
// pins
constexpr int BUTTON_PIN = 27;
constexpr int BUZZER_PIN = 26;
constexpr int LED_PIN = 13;
// consts
constexpr unsigned long MESSAGE_GAP = 10000;
constexpr unsigned long DOT_DURATION = 200;
constexpr unsigned long SYMBOL_THRESHOLD = DOT_DURATION * 2;
constexpr unsigned long LETTER_GAP = DOT_DURATION * 3;
constexpr unsigned long WORD_GAP = DOT_DURATION * 7;
constexpr unsigned long DEBOUNCE_DELAY = 20;
const std::map<String, char> morseCode = {
    {".-", 'A'},    {"-...", 'B'},  {"-.-.", 'C'},  {"-..", 'D'},
    {".", 'E'},     {"..-.", 'F'},  {"--.", 'G'},   {"....", 'H'},
    {"..", 'I'},    {".---", 'J'},  {"-.-", 'K'},   {".-..", 'L'},
    {"--", 'M'},    {"-.", 'N'},    {"---", 'O'},   {".--.", 'P'},
    {"--.-", 'Q'},  {".-.", 'R'},   {"...", 'S'},   {"-", 'T'},
    {"..-", 'U'},   {"...-", 'V'},  {".--", 'W'},   {"-..-", 'X'},
    {"-.--", 'Y'},  {"--..", 'Z'},  {"-----", '0'}, {".----", '1'},
    {"..---", '2'}, {"...--", '3'}, {"....-", '4'}, {".....", '5'},
    {"-....", '6'}, {"--...", '7'}, {"---..", '8'}, {"----.", '9'}};

String text = ".... . .-.. .-.. --- / .-.. .. -. -.- . -.. .. -.";
String morseInput = "";
String decodedText = "";
bool buttonState = HIGH;
bool lastReading = HIGH;
bool wordGapHandled = true;
unsigned long lastDebounceTime = 0;
unsigned long pressStartTime = 0;
unsigned long lastReleaseTime = 0;

void activateFeedback() {
  digitalWrite(LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);
}

void deactivateFeedback() {
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

void handleMorseSymbol() {
  unsigned long duration = lastReleaseTime - pressStartTime;
  char symbol;
  if (duration < SYMBOL_THRESHOLD) {
    symbol = '.';
  } else {
    symbol = '-';
  }
  morseInput += symbol;
  Serial.print("Duration: ");
  Serial.print(duration);
  Serial.println(" ms");
  Serial.print("Morse: ");
  Serial.println(morseInput);
}

void printMorseAlphabet() {
  Serial.println("===== MORSE ALPHABET =====");
  for (const auto &entry : morseCode) {
    Serial.print(entry.second);
    Serial.print(" : ");
    Serial.println(entry.first);
  }
  Serial.println("==========================");
}

char decodeMorse(const String &code) {
  if (morseCode.count(code)) {
    return morseCode.at(code);
  }
  return '?';
}

String decodeMessage(const String &text) {
  String result = "";
  String symbol = "";
  for (char c : text) {
    if (c == ' ' || c == '/') {
      if (symbol.length() > 0) {
        result += decodeMorse(symbol);
        symbol.clear();
      }
      if (c == '/') {
        result += ' ';
      }
    } else {
      symbol += c;
    }
  }
  if (symbol.length() > 0) {
    result += decodeMorse(symbol);
  }
  return result;
}

void checkMorseGap(unsigned long now) {
  if (buttonState == LOW) {
    return;
  }
  unsigned long gap = now - lastReleaseTime;
  if (morseInput.length() > 0 && gap >= LETTER_GAP) {
    char letter = decodeMorse(morseInput);
    decodedText += letter;
    morseInput.clear();
    Serial.print("Decoded letter: ");
    Serial.println(letter);
    Serial.print("Message: ");
    Serial.println(decodedText);
  }
  if (!wordGapHandled && gap >= WORD_GAP) {
    decodedText += ' ';
    wordGapHandled = true;
    Serial.println("Word completed");
  }
  if (gap >= MESSAGE_GAP && decodedText.length() > 0) {
    Serial.print("Final message: ");
    Serial.println(decodedText);
    decodedText.clear();
    morseInput.clear();
    Serial.println("Message cleared");
  }
}

void readButton() {
  bool reading = digitalRead(BUTTON_PIN);
  unsigned long now = millis();
  if (reading != lastReading) {
    lastDebounceTime = now;
  }
  if (now - lastDebounceTime >= DEBOUNCE_DELAY) {
    if (reading != buttonState) {
      if (reading == LOW) {
        checkMorseGap(lastDebounceTime);
        buttonState = LOW;
        pressStartTime = lastDebounceTime;
        activateFeedback();
      } else {
        buttonState = HIGH;
        lastReleaseTime = lastDebounceTime;
        wordGapHandled = false;
        deactivateFeedback();
        handleMorseSymbol();
      }
    }
  }
  lastReading = reading;
}

void setup() {
  Serial.begin(115200);
  delay(2000);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  deactivateFeedback();
  printMorseAlphabet();
  Serial.println("Morse Telegraph Ready");
  Serial.println("Short press: DOT");
  Serial.println("Long press: DASH");
  Serial.println("--------------------");
  Serial.println(decodeMessage(text));
}

void loop() {
  readButton();
  if (lastReading == HIGH && buttonState == HIGH) {
    checkMorseGap(millis());
  }
  decodeMorse(text);
}
