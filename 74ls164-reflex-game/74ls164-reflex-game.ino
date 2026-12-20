const int DATA_PIN = 2;     
const int CLOCK_PIN = 6;    
const int CLEAR_PIN = 8;    
const int BUTTON_PIN = 7;   

const int RED_PIN = 5;     
const int GREEN_PIN = 3;  
const int BLUE_PIN = 4;    

const unsigned long MIN_STEP_DELAY_MS = 500;
const unsigned long MAX_STEP_DELAY_MS = 1500;
const unsigned long STEP_DELAY_MS = 600;
const unsigned long DEBOUNCE_MS = 30;
const unsigned long GOOD_THRESHOLD_MS = 200;
const unsigned long MEDIOCRE_THRESHOLD_MS = 265;

unsigned long lastStepTime = 0;
unsigned long lastLedTime = 0;
unsigned long lastButtonChange = 0;
unsigned long nextStepDelay = 500;

int litCount = 0;
bool roundActive = false;
bool lastRawButton = HIGH;
bool stableButton = HIGH;

void clearResultLeds() {
  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, LOW);
}

void clearShiftRegister() {
  digitalWrite(CLEAR_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(CLEAR_PIN, HIGH);
}

void shiftOneBit(uint8_t bitVal) {
  digitalWrite(CLOCK_PIN, LOW);
  digitalWrite(DATA_PIN, bitVal ? HIGH : LOW);
  delayMicroseconds(2);
  digitalWrite(CLOCK_PIN, HIGH);
  delayMicroseconds(2);
  digitalWrite(CLOCK_PIN, LOW);
}

void startRound() {
  clearShiftRegister();
  clearResultLeds();
  litCount = 0;
  lastStepTime = millis();
  nextStepDelay = random(MIN_STEP_DELAY_MS, MAX_STEP_DELAY_MS + 1);
  roundActive = true;
}

void evaluateReaction(unsigned long reactionMs) {
  clearResultLeds();

  if (reactionMs <= GOOD_THRESHOLD_MS) {
    digitalWrite(GREEN_PIN, HIGH);
    Serial.print("GOOD (GREEN)! Reaction: ");
  } else if (reactionMs <= MEDIOCRE_THRESHOLD_MS) {
    digitalWrite(BLUE_PIN, HIGH);
    Serial.print("MEDIOCRE (BLUE). Reaction: ");
  } else {
    digitalWrite(RED_PIN, HIGH);
    Serial.print("BAD (RED). Reaction: ");
  }

  Serial.print(reactionMs);
  Serial.println(" ms");
}

bool buttonJustPressed() {
  bool raw = digitalRead(BUTTON_PIN);
  if (raw != lastRawButton) {
    lastButtonChange = millis();
    lastRawButton = raw;
  }

  if ((millis() - lastButtonChange) >= DEBOUNCE_MS && raw != stableButton) {
    stableButton = raw;
    if (stableButton == LOW) {
      return true;
    }
  }
  return false;
}

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A0));

  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(CLEAR_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  digitalWrite(CLOCK_PIN, LOW);
  digitalWrite(DATA_PIN, LOW);
  digitalWrite(CLEAR_PIN, HIGH);
  clearResultLeds();

  startRound();
}

void loop() {
  unsigned long now = millis();

  if (roundActive && litCount < 4) {
    if (now - lastStepTime >= nextStepDelay) {
      shiftOneBit(1);
      litCount++;
      lastStepTime = now;

      if (litCount == 4) {
        lastLedTime = now;
      }

      nextStepDelay = random(MIN_STEP_DELAY_MS, MAX_STEP_DELAY_MS + 1);
    }
  }

  if (buttonJustPressed()) {
    if (!roundActive) {
      startRound();
    } else if (litCount < 4) {
      clearResultLeds();
      digitalWrite(RED_PIN, HIGH);
      Serial.println("BAD (RED) - Pressed before all 4 lamps lit!");
      roundActive = false;
    } else {
      unsigned long reaction = now - lastLedTime;
      evaluateReaction(reaction);
      roundActive = false;
    }
  }
}