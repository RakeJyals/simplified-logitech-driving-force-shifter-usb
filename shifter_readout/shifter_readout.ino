// Pin definitions
const int reversePin = 13;
const int xAxisPin = A5;
const int yAxisPin = A0;


// Signal State Definitions
int reverseState = 0;
int xAxisValue = 0;
int yAxisValue = 0;

String outSignal;

void setup() {
  Serial.begin(9600);
  // Setting pins to read mode where required
  pinMode(reversePin, INPUT);
}

void loop() {
  delay(1);
  // Collect data
  reverseState = digitalRead(reversePin);
  xAxisValue = analogRead(xAxisPin);
  yAxisValue = analogRead(yAxisPin);
  
  // Create serial readout (xAxis,yAxis,reverseState)
  
  outSignal = String(xAxisValue) + ",";
  outSignal = outSignal + String(yAxisValue);
  outSignal = outSignal + ",";
  outSignal = outSignal + String(reverseState);
  Serial.println(outSignal);
}
