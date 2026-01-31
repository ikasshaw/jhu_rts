#include <Arduino.h>

#define BUFFER_SIZE 256
#define DOT 132 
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

  phrase.trim();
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
  
  String phrase = "";
  char buffer[BUFFER_SIZE];
  char c = 0;
  int index = 0;
  
  while (1) {
    
    digitalWrite(LED, 0); // Ensure LED is off
    
    Serial.readString(); // Clear residual input
    Serial.println("Enter phrase to morse. Submit with <Enter>, exit with <Ctrl-Z>): ");

    while (1) {
      if (Serial.available()) {
        c = Serial.read();
        
        // Check for Ctrl-Z
        if (c == 0x1A) {  // Ctrl-Z
          Serial.println("\nReceived <Ctrl-Z> sentinel. Exiting now.");
          Serial.flush(); // Give time for message to be sent
          exit(0);
        }

        // Check for newline or carriage return
        if (c == '\n' || c == '\r') {
          break;
        }

        // Store character in buffer if there's space
        if (index < BUFFER_SIZE - 1) {
          buffer[index++] = c;
        } else {
          Serial.println("Input exceeded buffer size. Truncating input.");
          Serial.flush(); // Give time for message to be sent
          break;
        }
      }
    }

    // Null-terminate the string
    buffer[index] = '\0';
    phrase = String(buffer);

    // If phrase is empty, prompt again
    if (phrase.length() == 0) {
      continue;
    }

    // Clean and blink the phrase
    phrase = clean_phrase(phrase);
    blink_phrase(phrase);
    Serial.println("\nDone blinking phrase.\n");

    // Reset for next input
    phrase = "";
    index = 0;
    memset(buffer, 0, BUFFER_SIZE); 

    Serial.flush(); // Ensure all output is sent before next prompt
  }
}