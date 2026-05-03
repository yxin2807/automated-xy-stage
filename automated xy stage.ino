// Stepper Motor Controller - DUAL AXIS (X and Y) - FIXED
// Pin mapping for CNC shield v3
#define X_STEP_PIN 2
#define X_DIR_PIN 5
#define X_ENABLE_PIN 8

#define Y_STEP_PIN 3
#define Y_DIR_PIN 6
#define Y_ENABLE_PIN 8

#define Z_STEP_PIN 4
#define Z_DIR_PIN 7
#define Z_ENABLE_PIN 8

// Motor selection
int currentAxis = 0; // 0 = X, 1 = Y
int currentStepPin = X_STEP_PIN;
int currentDirPin = X_DIR_PIN;
int currentEnablePin = X_ENABLE_PIN;

// Variables
long stepsRemaining = 0;
int stepDelay = 1000;
unsigned long lastStepTime = 0;
String inputString = "";

void setup() {
  // Initialize all motor pins
  pinMode(X_STEP_PIN, OUTPUT);
  pinMode(X_DIR_PIN, OUTPUT);
  pinMode(X_ENABLE_PIN, OUTPUT);
  
  pinMode(Y_STEP_PIN, OUTPUT);
  pinMode(Y_DIR_PIN, OUTPUT);
  pinMode(Y_ENABLE_PIN, OUTPUT);
  
  pinMode(Z_STEP_PIN, OUTPUT);
  pinMode(Z_DIR_PIN, OUTPUT);
  pinMode(Z_ENABLE_PIN, OUTPUT);
  
  // Set initial states
  digitalWrite(X_STEP_PIN, LOW);
  digitalWrite(X_DIR_PIN, LOW);
  digitalWrite(X_ENABLE_PIN, LOW); // LOW = enabled
  
  digitalWrite(Y_STEP_PIN, LOW);
  digitalWrite(Y_DIR_PIN, LOW);
  digitalWrite(Y_ENABLE_PIN, LOW);
  
  digitalWrite(Z_STEP_PIN, LOW);
  digitalWrite(Z_DIR_PIN, LOW);
  digitalWrite(Z_ENABLE_PIN, LOW);
  
  // Start with X axis selected
  selectAxis('X');
  
  Serial.begin(115200);
  while (!Serial);
  
  Serial.println("==========================================");
  Serial.println("CNC Shield Stepper Controller - X & Y AXIS");
  Serial.println("==========================================");
  Serial.println();
  Serial.println("COMMANDS:");
  Serial.println("  X              - Select X axis");
  Serial.println("  Y              - Select Y axis");
  Serial.println("  F <steps> <speed>  - Move FORWARD (current axis)");
  Serial.println("  R <steps> <speed>  - Move REVERSE (current axis)");
  Serial.println("  S                   - STOP");
  Serial.println("  T                   - TEST (10 steps on current axis)");
  Serial.println("  E                   - ENABLE all motors");
  Serial.println("  D                   - DISABLE all motors");
  Serial.println("  STATUS              - Show current status");
  Serial.println();
  Serial.println("SPEED: 1 = 1 step/sec, 100 = 100 steps/sec");
  Serial.println("EXAMPLE: X (select X), then F 1000 50");
  Serial.println("==========================================");
  Serial.println();
  
  // Show initial status
  showStatus();
}

void loop() {
  // Read serial input
  while (Serial.available() > 0) {
    char inChar = (char)Serial.read();
    
    if (inChar == '\n') {
      processCommand(inputString);
      inputString = "";
    } else if (inChar != '\r') {
      inputString += inChar;
      Serial.print(inChar);
    }
  }
  
  // Execute steps on current axis
  if (stepsRemaining > 0) {
    unsigned long currentMicros = micros();
    if (currentMicros - lastStepTime >= stepDelay) {
      digitalWrite(currentStepPin, HIGH);
      delayMicroseconds(5);
      digitalWrite(currentStepPin, LOW);
      lastStepTime = currentMicros;
      stepsRemaining--;
      
      if (stepsRemaining == 0) {
        Serial.println("\n>>> Movement Complete <<<");
        showStatus();
        Serial.println();
      }
    }
  }
}

void selectAxis(char axis) {
  if (axis == 'X') {
    currentStepPin = X_STEP_PIN;
    currentDirPin = X_DIR_PIN;
    currentEnablePin = X_ENABLE_PIN;
    currentAxis = 0;
    Serial.println(">>> X AXIS SELECTED");
  } else if (axis == 'Y') {
    currentStepPin = Y_STEP_PIN;
    currentDirPin = Y_DIR_PIN;
    currentEnablePin = Y_ENABLE_PIN;
    currentAxis = 1;
    Serial.println(">>> Y AXIS SELECTED");
  }
}

void showStatus() {
  Serial.println("----------------------------------------");
  Serial.print("Current Axis: ");
  if (currentAxis == 0) {
    Serial.println("X");
  } else {
    Serial.println("Y");
  }
  
  Serial.print("Motor Status: ");
  if (digitalRead(currentEnablePin) == LOW) {
    Serial.println("ENABLED");
  } else {
    Serial.println("DISABLED");
  }
  
  if (stepsRemaining > 0) {
    Serial.print("Steps Remaining: ");
    Serial.println(stepsRemaining);
  } else {
    Serial.println("Idle");
  }
  Serial.println("----------------------------------------");
}

int calculateStepDelay(int speed) {
  if (speed < 1) speed = 1;
  if (speed > 100) speed = 100;
  return 1000000 / speed;
}

void processCommand(String cmd) {
  cmd.trim();
  
  if (cmd.length() == 0) return;
  
  // Check for axis selection first
  if (cmd.length() == 1) {
    char c = cmd.charAt(0);
    c = toUpperCase(c);
    if (c == 'X') {
      Serial.println();
      selectAxis('X');
      showStatus();
      Serial.println();
      return;
    }
    if (c == 'Y') {
      Serial.println();
      selectAxis('Y');
      showStatus();
      Serial.println();
      return;
    }
  }
  
  // Check for STATUS command (FIXED - create a copy for uppercase comparison)
  String cmdUpper = cmd;
  cmdUpper.toUpperCase();
  if (cmdUpper == "STATUS") {
    Serial.println();
    showStatus();
    Serial.println();
    return;
  }
  
  char firstChar = cmd.charAt(0);
  firstChar = toUpperCase(firstChar);
  
  Serial.println();
  
  // Single-letter commands
  if (firstChar == 'T') {
    Serial.print(">>> TEST: Moving 10 steps on ");
    Serial.println(currentAxis == 0 ? "X axis" : "Y axis");
    digitalWrite(currentDirPin, LOW);
    for (int i = 0; i < 10; i++) {
      digitalWrite(currentStepPin, HIGH);
      delayMicroseconds(10000);
      digitalWrite(currentStepPin, LOW);
      delayMicroseconds(10000);
      Serial.print(".");
    }
    Serial.println("\n>>> TEST Complete");
    showStatus();
    Serial.println();
    return;
  }
  
  if (firstChar == 'S') {
    stepsRemaining = 0;
    Serial.println(">>> STOPPED");
    showStatus();
    Serial.println();
    return;
  }
  
  if (firstChar == 'E') {
    digitalWrite(X_ENABLE_PIN, LOW);
    digitalWrite(Y_ENABLE_PIN, LOW);
    digitalWrite(Z_ENABLE_PIN, LOW);
    Serial.println(">>> ALL MOTORS ENABLED");
    showStatus();
    Serial.println();
    return;
  }
  
  if (firstChar == 'D') {
    digitalWrite(X_ENABLE_PIN, HIGH);
    digitalWrite(Y_ENABLE_PIN, HIGH);
    digitalWrite(Z_ENABLE_PIN, HIGH);
    Serial.println(">>> ALL MOTORS DISABLED");
    showStatus();
    Serial.println();
    return;
  }
  
  // Handle F and R commands
  if (firstChar == 'F' || firstChar == 'R') {
    Serial.print(">>> Processing ");
    Serial.print(firstChar == 'F' ? "FORWARD" : "REVERSE");
    Serial.print(" on ");
    Serial.println(currentAxis == 0 ? "X axis" : "Y axis");
    
    // Parse the command
    String rest = cmd.substring(1);
    rest.trim();
    
    // Find the space between steps and speed
    int spacePos = rest.indexOf(' ');
    if (spacePos == -1) {
      Serial.println(">>> ERROR: Need steps AND speed");
      Serial.println(">>> Format: F 1000 50");
      Serial.println();
      return;
    }
    
    // Extract steps and speed
    String stepsStr = rest.substring(0, spacePos);
    String speedStr = rest.substring(spacePos + 1);
    
    stepsStr.trim();
    speedStr.trim();
    
    // Convert to numbers
    long steps = stepsStr.toInt();
    int speed = speedStr.toInt();
    
    Serial.print(">>> Steps: ");
    Serial.print(steps);
    Serial.print("  Speed setting: ");
    Serial.println(speed);
    
    // Validate
    if (steps <= 0) {
      Serial.println(">>> ERROR: Steps must be greater than 0");
      Serial.println();
      return;
    }
    
    if (speed < 1 || speed > 100) {
      Serial.println(">>> ERROR: Speed must be between 1 and 100");
      Serial.println();
      return;
    }
    
    // Set direction
    if (firstChar == 'F') {
      digitalWrite(currentDirPin, LOW);
      Serial.println(">>> Direction: FORWARD");
    } else {
      digitalWrite(currentDirPin, HIGH);
      Serial.println(">>> Direction: REVERSE");
    }
    
    // Calculate step delay
    stepDelay = calculateStepDelay(speed);
    
    // Calculate actual steps per second
    int actualStepsPerSec = 1000000 / stepDelay;
    
    Serial.print(">>> Step delay: ");
    Serial.print(stepDelay);
    Serial.println(" microseconds");
    Serial.print(">>> Speed: ");
    Serial.print(actualStepsPerSec);
    Serial.println(" steps/second");
    Serial.println();
    
    // Set remaining steps
    stepsRemaining = steps;
    Serial.println(">>> MOVING...");
    Serial.println();
    
    return;
  }
  
  Serial.print(">>> UNKNOWN COMMAND: ");
  Serial.println(cmd);
  Serial.println(">>> Use: X, Y, F 1000 50, R 500 30, T, S, E, D, or STATUS");
  Serial.println();
}