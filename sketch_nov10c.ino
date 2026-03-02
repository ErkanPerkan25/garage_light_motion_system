/************************************************
 * Author: Eric Hansson
 * Date: 12/07/2023
 * file: sketch_nov10c.ino 
 * Purpose: This is to handle the NodeMCU and the
 * motion sensor and the led light. It also handles
 * sending the date and time to the Firebase database.
*************************************************/
// Packages for WiFi, Time, and Firebase
#include <ESP8266WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <Arduino.h>
#include <Firebase_ESP_Client.h>
// includes all the environment variables needed for the project
#include <secrets.h>

//Provide the token generation process info.
#include "addons/TokenHelper.h"
//Provide the RTDB payload printing info and other helper functions.
#include "addons/RTDBHelper.h"


// Define the pins for the sensor and LED
#define SENSOR_DATA_PIN D8
#define LED_PIN D6

// Declare object to get time with NTPClient
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org");

//Define Firebase Data object
FirebaseData fbdo;
// Firebase authorization variable
FirebaseAuth auth;
// Firbase config variable
FirebaseConfig config;
// User id variable
String uid;

// Variables for data path 
String datePath;
String timePath;

String databasePath;

unsigned long sendDataPrevMillis = 0;
int count = 0;
bool signupOK = false;

// For checking if the light is lit or not
int lit = 0;

// Function that will send data to the database
void sendString(String path, String value){
  // If everything is good, send the data to datbase and print message to the serial monitor
  if (Firebase.RTDB.setString(&fbdo, path.c_str(), value)){
    Serial.print("Writing value: ");
    Serial.print (value);
    Serial.print(" on the following path: ");
    Serial.println(path);
    Serial.println("PASSED");
    Serial.println("PATH: " + fbdo.dataPath());
    Serial.println("TYPE: " + fbdo.dataType());
  }
  else {
    Serial.println("FAILED");
    Serial.println("REASON: " + fbdo.errorReason());
  }
}

// Setting up all components
void setup() {
  Serial.begin(115200);
  // Setting the led pin as output
  pinMode(LED_PIN, OUTPUT);
  // Setting the sensor to input
  pinMode(SENSOR_DATA_PIN, INPUT);
 
  // To connect to Wifi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while(WiFi.status()!= WL_CONNECTED){
    Serial.print('.');
    delay(1000);
  }

  // Prints to the serial monitor to see if it gets connected
  Serial.println();
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());
  Serial.println();

  // setup for NTPClient
  timeClient.begin();

  timeClient.setTimeOffset(-21600);
  
  // Assign the api key (required)
  config.api_key = API_KEY;
  
  // Assign the user sign in credentials
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  // Assign the RTDB URL (required)
  config.database_url = DATABASE_URL;

  Firebase.reconnectWiFi(true);
  fbdo.setResponseSize(4096);

  // Assign callback function for the long running token generation task
  config.token_status_callback = tokenStatusCallback;

  // Assign the maximum retry of token generation
  config.max_token_generation_retry = 5;

  // Initialize the library with the Firebase authen and config
  Firebase.begin(&config, &auth);

  // Getting the user UID might take a while
  Serial.println("Getting User UID");
  while((auth.token.uid == "")){
    Serial.print(".");
    delay(1000);
  }

  // Print the user UID
  uid = auth.token.uid.c_str();
  Serial.print("User UID: ");
  Serial.println(uid);

  // Update database path
  databasePath = "/UsersData/" + uid;

  // Update database path for sensor reading
  datePath = databasePath + "/date";
  timePath = databasePath + "/time";
 
}

void loop() {
  // Updates the time
  timeClient.update();
 
  // Gets the epochTime which is used to make a time structure
  time_t epochTime = timeClient.getEpochTime();
  // Printing information to the serial monitor
  Serial.print("Epoch Time: ");
  Serial.println(epochTime);

  String formattedTime = timeClient.getFormattedTime();
  // Printing information to the serial monitor
  Serial.print("Formatted Time: ");
  Serial.println(formattedTime);

  //Get a time structure
  struct tm *ptm = gmtime ((time_t *)&epochTime); 

  // Gets the date
  int monthDay = ptm->tm_mday;
  // Printing information to the serial monitor
  Serial.print("Month day: ");
  Serial.println(monthDay);
  
  // Gets the month number
  int currentMonth = ptm->tm_mon+1;
  // Printing information to the serial monitor
  Serial.print("Month: ");
  Serial.println(currentMonth);

  // Gets the current year
  int currentYear = ptm->tm_year+1900;
  // Printing information to the serial monitor
  Serial.print("Year: ");
  Serial.println(currentYear);

  //Print complete date:
  String currentDate = String(currentYear) + "-" + String(currentMonth) + "-" + String(monthDay);
  Serial.print("Current date: ");
  Serial.println(currentDate);
  
  
  // Reads the data from the motion sensor, stores it
  int value = digitalRead(SENSOR_DATA_PIN);
  // If the data from the sensor is high, turn the LED on
  if(value == HIGH){
    // Debugging
    Serial.println("MOTION!!");
    lit = 1;
    // Send the date and time to the database
    sendString(timePath,formattedTime);
    sendString(datePath,currentDate);
    digitalWrite(LED_PIN, lit);
  }

  // If the data from sensor is low, turn the LED off
  if(value == LOW){
    lit = 0;
    digitalWrite(LED_PIN, lit);
  }

  // A delay of 1 second
  delay(1000);
}
