// Pin definitions
const int reversePin = 13;
const int xAxisPin = A5;
const int yAxisPin = A0;


// Signal State Definitions
int reverseState;
int xAxisValue;
int yAxisValue;

// Other definitions
char currentState = '0';
char previousState = '0';
//bool recentReverse = false;
// !! Modify these as needed for your individual shifter and wiring !!
const int yThresholdUpper = 700;
const int yThresholdLower = 300;
const int xThresholdLeft = 375;
const int xThresholdRight = 600;

void setup() {
  Serial.begin(9600);
  // Setting pins to read mode where required
  pinMode(reversePin, INPUT);
}

void loop() {
  delay(6);  // Time measured in miliseconds, only need to read once every 6ms to keep up with 144hz refresh rate
  // Collect data
  reverseState = digitalRead(reversePin);
  xAxisValue = analogRead(xAxisPin);
  yAxisValue = analogRead(yAxisPin);
  
  // Determine state
  /* While there exists a more elegant way of doing this using arithmetic, that would compromise the number of 
     CPU cycles required with no additional benefit.
  */
  if (yAxisValue > yThresholdUpper) {
    if (xAxisValue < xThresholdLeft) {
     currentState = '1'; 
    }
    else if (xAxisValue < xThresholdRight) {
      currentState = '3';
    }
    else {
      currentState = '5';
    }
  }
  else if (yAxisValue < yThresholdLower) {
    if (xAxisValue < xThresholdLeft) {
      currentState = '2';
    }
    else if (xAxisValue < xThresholdRight) {
      currentState = '4';
    }
    else if (reverseState == 0) {
      currentState = '6';
    }
    else {
      currentState = '7';
      //recentReverse = true;
    }
  }
  else if (reverseState == 0) {
    currentState = '0';
  }
  else {
    //currentState = '8';  // TODO custom behavior for only sending this out if reverse is pushed and released without being put into gear (i.e. last 2 states were not 7, 8)
  }
  
  // Determine if new keypress is needed (not sure whether to only send updates upon changes)
  if (currentState != previousState) {
   previousState = currentState;
   Serial.println(currentState);
  }
}
