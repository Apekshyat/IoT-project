//----------------Library headers---------------

//Enables WIFI functionality on ESP8266
#include <ESP8266WiFi.h>     

//Sends HTTP requests to the cloud server  
#include <ESP8266HTTPClient.h>    

//---------------WIFI credentitals--------------

//WIFI username
const char* ssid = "siddharthaa";   

//WIFI password
const char* password = "Anghakholla9861"; 

//--------------Thingsboard device Information---------

//Device access token
const char* token = "Lk9536C4qmIUCaNCnQlP";   

//API endpoint to send telemetry data to thingsboard cloud
String server = "http://thingsboard.cloud/api/v1/Lk9536C4qmIUCaNCnQlP/telemetry";   

//---------=-----Initializations-------------------
//Stores gas sensor value that is received by Arduino
int gas = 0;            

//Stores gas state (safe / warning / danger)
String gasState = "";   

//Stores motion detection status (detected / not detected)
String motion = ""; 

//Stores led status (green / red / blue)    
String led = "";        

//----------------Setup Function-----------------------
void setup() {

  //Connecting NodeMcu to the network
  WiFi.begin(ssid, password); 
  
  //Keeps checking for the network connection until connected
  while (WiFi.status() != WL_CONNECTED) {

    //Waits 500 ms 
    delay(500);    
  }

  //Starts serial communication with Arduino at 9600 baud rate
  Serial.begin(9600);   
  
  //Swaping serial pins so Rx is available on D7 for Arduino Tx
  Serial.swap();   // RX = D7
}

//----------------Loop Functions--------------------
void loop() {

  //Checks if any data is received from Arduino via Serial
  if (Serial.available()) {

    //Reads one line received from Arduino until newline appears
    String data = Serial.readStringUntil('\n');

    //Remove unwanted spaces
    data.trim();

    //------------Parsing the data---------------

    //Checks if received data has Gas concentration information
    if (data.startsWith("Gas Concentration="))

      //Extract the numeric gas value from the receiver 'Arduino'
      gas = data.substring(18).toInt();


    //Checks if received data has gas state information
    else if (data.startsWith("GasState="))

      //Extract gas state (safe / warning / danger)
      gasState = data.substring(9);

    //Checks if received data has motion status information
    else if (data.startsWith("Motion="))

      //Extract motion detection status (detected / not detected)
      motion = data.substring(7);

    //Checks if received data has led status information
    else if (data.startsWith("LED=")) {

      //Extract led status (green / red / blue)  
      led = data.substring(4);

      //Datas are sent to cloud
      sendToCloud();
    }
  }
}

//------------Sending data to Thingsboard cloud-----------
void sendToCloud() {

  //Create http client object
  HTTPClient http;

  //Create wifi client object
  WiFiClient client;

  //Create json data to send telemetry to the Thingsboard dashboard
  String json =
    "{"
    "\"gas\":" + String(gas) + ","          //gas sensor value
    "\"gasState\":\"" + gasState + "\","    //gas state
    "\"motion\":\"" + motion + "\","        //motion status
    "\"led\":\"" + led + "\""               //led status
    "}";

  //Begin http connection to Thingsboard server
  http.begin(client, server);

  //Check if the data is in json format or not
  http.addHeader("Content-Type", "application/json");

  //Using http.POST, send telemetry data
  http.POST(json);

  //Close the http connection
  http.end();
}
