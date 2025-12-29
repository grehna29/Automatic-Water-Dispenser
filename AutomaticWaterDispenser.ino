// Ultrasonic Sensor
#define trigPin 2
#define echoPin 3

// Air Pump
#define pumpPin 8

int range=2; // Detection range in inches

void setup() 
{
  Serial.begin(9600);

  // Initialize ultrasonic sensor pins
  pinMode(trigPin,OUTPUT);
  pinMode(echoPin,INPUT);

  // Initialize pump pin
  pinMode(pumpPin,OUTPUT);

  // Set initial state
  digitalWrite(pumpPin,LOW);
}

void loop() 
{
  long duration,inches;

  // Trigger the ultrasonic sensor
  digitalWrite(trigPin,LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin,HIGH);
  delayMicroseconds(5);
  digitalWrite(trigPin,LOW);

  // Read the echo pin
  duration =pulseIn(echoPin,HIGH);

  // Convert time to distance
  inches =microsecondsToInches(duration);

  // Control pump based on distance
  if (inches < range) 
  {
    Serial.println("Object detected - Pump ON");
    digitalWrite(pumpPin,HIGH);
  } 
  else 
  {
    Serial.println("No object - Pump OFF");
    digitalWrite(pumpPin, LOW);
  }
  delay(1000);
}

long microsecondsToInches(long microseconds) 
{
  return microseconds / 74 / 2;
}
