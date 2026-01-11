//-------------Initialize pins------------

//-------------Indicators-----------------

//Green indicator = Safe Condition
int green = 7;  

//Blue indicator = Motion Detection
int blue  = 6;   

//Red indicator = Warning / Danger Condition
int red   = 8;   

//---------------Alarm----------------------

//Buzzer = Alerts Warning/Danger Gas Level
int buzzer = 9;   

//--------------Sensors----------------------

//Analog pin for MQ2 Sensor = Gas Detection
int gas = A0;   

//Digital pin for IR Sensor = Motion Detection
int motion = 2; 

//----------------Threshold--------------------

//Safe Threshold = Safe Gas Concentration Limit
int safe_t = 310;   

//Danger Threshold = Danger gas concentration Limit
int danger_t = 600;


//----------------Setup Function-------------------

//This function only runs once
void setup() {     

  //Starts Serial communication at 9600 baud rate
  Serial.begin(9600); 

  //Configure the indicators and buzzer pins as 'OUTPUT'
  pinMode(green, OUTPUT);  
  pinMode(blue, OUTPUT);
  pinMode(red, OUTPUT);
  pinMode(buzzer, OUTPUT);

  //Configure the sensor pins as 'INPUT'

  //MQ2 Sensor
  pinMode(gas, INPUT);    

  //IR sensor with internal pull-up for stability
  pinMode(motion, INPUT_PULLUP);  
}

//-----------------Loop Function---------------------
//This function runs repeatedly
void loop() {   

  //Reads Gas Sensor values
  int gasvalue = analogRead(gas);   

  //Reads IR sensor motion status
  int motionvalue = digitalRead(motion); 

  //Resets the indicators and buzzer at the start of the each loop
  digitalWrite(green, LOW);
  digitalWrite(red, LOW);
  digitalWrite(blue, LOW);
  noTone(buzzer);

//-------------State variables-------------------

  //Stores Gas state ( Safe / Warning / Danger )
  const char* gasState;

  //Stores Motion State ( Detected / Not Detected )
  const char* motionState; 

  //Stores Buzzin State ( OFF / Alert / Slow_Beep / Fast_Beep )
  const char* buzzerState = "OFF";

  //Stores LED status ( Green / Red / Blue )
  const char* led;
  
//---------------Gas Logic--------------------

//If statement
//If gas value is below the safe threshold =310
  if (gasvalue < safe_t) {

    //Gas state is safe
    gasState = "SAFE";

    //Turns on green indicator
    digitalWrite(green, HIGH);

    //Led Status is green
    led = "GREEN";

    //Buzzer State is off
    buzzerState = "OFF";

    //Buzzer off
    noTone(buzzer);
  }

//Else if statement
//If gas value is at or above than danger threshold =600
  else if (gasvalue >= danger_t) {

    //Gas state is danger
    gasState = "DANGER";

    //Turns on red indicator
    digitalWrite(red, HIGH);

    //Led Status is red
    led = "RED";

    //Buzzer State is on fast beep
    buzzerState = "FAST_BEEP";

    //Buzzer at 2000hz beeping
    tone(buzzer, 2000);

    //Waits 80ms
    delay(80);

    //Buzzer off
    noTone(buzzer);
  }

//Else statement
//If Gas value is between safe and danger thresholds
  else {

    //Gas state is warning
    gasState = "WARNING";

    //Turns on red indicator
    digitalWrite(red, HIGH);

    //Led Status is red
    led = "RED";

    //Buzzer State is on slow beep
    buzzerState = "SLOW_BEEP";

    //Buzzer at 1200hz beeping
    tone(buzzer, 1200);

    //Waits 150ms
    delay(150);

    //Buzzer off
    noTone(buzzer);
  }

//-------------------Motion logic-----------------

//If statement
//If Motion is detected
  if (motionvalue == LOW) {

    //Motion State is Detected
    motionState = "DETECTED";

    //If Gas value is above safe threshold
    if (gasvalue > safe_t) {

      //Turns on red indicator
      digitalWrite(red, HIGH);

      //Turns on blue indicator
      digitalWrite(blue, HIGH);

      //Led Status is red and blue
      led = "RED + BLUE";

      //Buzzer State is alert
      buzzerState = "ALERT";

      //Buzzer at 1500hz beeping
      tone(buzzer, 1500);

      //Waits 100ms
      delay(100);

      //Buzzer off
      noTone(buzzer);
    }
  }

//Else statement  
  else {

    //Motion State is Not Detected
    motionState = "NOT DETECTED";

    //Buzzer off
    noTone(buzzer);
  }

//---------------Serial Output-----------------

//Prints gasvalue data in Gas Concentration
  Serial.print("Gas Concentration= ");
  Serial.println(gasvalue);

//Prints gasState data in GasState
  Serial.print("GasState= ");
  Serial.println(gasState);

//Prints motionState data in Motion
  Serial.print("Motion= ");
  Serial.println(motionState);

//Prints led status data in LED
  Serial.print("LED= ");
  Serial.println(led);

//Prints buzzerState data in buzzer
  Serial.print("Buzzer= ");
  Serial.println(buzzerState);

//Prints the dotted line
  Serial.println("...................................................");

//waits 450ms, before starting the loop again.
  delay(450);
}
