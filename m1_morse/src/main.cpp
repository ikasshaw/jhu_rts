#include <Arduino.h>

#define DOT 500
#define DASH 3 * DOT
#define LED 13

String get_dots_n_dashes(char);
void blink_dot(bool);
void blink_dash(bool);
void blink_letter(String, bool);


struct code {
  char letter;
  const String dots_n_dashes;
};

static const code MORSE_CODES[]{
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},
    {'E', "."},     {'F', "..-."},  {'G', "--."},   {'H', "...."},
    {'I', ".."},    {'J', ".---"},  {'K', "-.-"},   {'L', ".-.."},
    {'M', "--"},    {'N', "-."},    {'O', "---"},   {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."},  {'1', ".----"}, {'2', "..---"},
    {'3', "...--"}, {'4', "....-"}, {'5', "....."}, {'6', "-...."},
    {'7', "--..."}, {'8', "---.."}, {'9', "----."}, {'0', "-----"},
    {' ', "--."}};

// Retrieves a characters associated dots and dashes
String get_dots_n_dashes(char c) {
  String blank = "";
  for (int i = 0; i < sizeof(MORSE_CODES); i++) {
    if (MORSE_CODES[i].letter == c) {
      return MORSE_CODES[i].dots_n_dashes;
    }
  }
  return blank;
}

void blink_dot(bool ledstate) {
  digitalWrite(LED, ledstate);
  delay(DOT);
}

void blink_dash(bool ledstate) {
  digitalWrite(LED, ledstate);
  delay(DASH);
}

void blink_letter(String letter_dds, bool state = true) {
  for (int i = 0; i < letter_dds.length(); i++) {
    if (letter_dds[i] == '.') {
      blink_dot(state);
      Serial.print(".");
    } else {
      blink_dash(state);
      Serial.print("-");
    }

    // Don't blank after last unit in case of spaces
    if (i < letter_dds.length() - 1) {
      blink_dash(false);  // Inter-char gap
    }
  }
}

void blink_phrase(String p) {
  Serial.print("Morsing phrase: ");
  Serial.println(p);

  for (int i = 0; i < p.length(); i++) {
    String dots_n_dashes = get_dots_n_dashes(p[i]);
    Serial.print(p[i]);
    Serial.print(' ');
    Serial.print(dots_n_dashes);
    Serial.print("     ");

    if (p[i] == ' ') {
      blink_letter(dots_n_dashes, false);
    } else {
      blink_letter(dots_n_dashes, true);

      // Only do interletter gap if next letter isn't space
      if (i < p.length() - 1 && p[i + 1] != ' ') {
        blink_dash(false);  // Interletter gap
      }
    }
    Serial.println("     ");
  }
}

String clean_phrase(String phrase) {
  String cleaned = "";
  for (int i = 0; i < phrase.length(); i++) {
    if (isAlphaNumeric(phrase[i]) || phrase[i] == ' ') {
      cleaned += phrase[i];
    }
  }
  cleaned.toUpperCase();
  Serial.println(cleaned);
  return cleaned;
}

void setup() {
  pinMode(LED, 1);
  Serial.begin(9600);
  while (!Serial) {
  };
}

void loop() {

  while (1) {

    digitalWrite(LED, 0);
    delay(50);

    String temp = "";
    String phrase = "";
    
    if (Serial.available()) {
      String phrase = Serial.readStringUntil('\n');
      Serial.println(phrase);
      if (phrase == "\x03") {
        Serial.println("Received <C-c> sentinel. Exiting now.");
        exit(0);
      }

      phrase.trim();
      phrase = clean_phrase(phrase);
      blink_phrase(phrase);
    }
  }
}