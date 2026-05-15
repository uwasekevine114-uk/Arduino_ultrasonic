//library
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
//server
const char* servername="http://192.168.137.1/shema/insert.php";
const char* ssid="uwase";
const char* pass="123456789";
//LED PINS
#define ledpin1 23
#define ledpin2 22
#define ledpin3 19
//sensor pin
#define trigpin 5
#define echopin 4
HTTPClient schema;

void setup(){
  Serial.begin(9600);
  pinMode(trigpin,OUTPUT);
  pinMode(echopin,INPUT);
  pinMode(ledpin1,OUTPUT);
  pinMode(ledpin2,OUTPUT);
  pinMode(ledpin3,OUTPUT);
Serial.println("Connecting to wifi");
WiFi.begin(ssid,pass);
while(WiFi.status()!=WL_CONNECTED){
  delay(200);
  Serial.print(".");
}
Serial.println("Connected to wifi");
Serial.print("IP address:");
Serial.println(WiFi.localIP());
}
void loop(){
digitalWrite(trigpin,LOW);
delay(2);
digitalWrite(trigpin,HIGH);
delay(5);
digitalWrite(trigpin,LOW);
long duration=pulseIn(echopin,HIGH);
float distance=duration*0.034/2;
Serial.print("Distance:");
Serial.print(distance);
Serial.println("cm");
if(WiFi.status()==WL_CONNECTED){
  HTTPClient schema;
  schema.begin(servername);
  schema.addHeader("Content-Type","application/json");
  StaticJsonDocument<300>Bryan;
  Bryan["Device_name"]="esp32";
  Bryan["distance"]=distance;
  String jsonDoc;
 serializeJson(Bryan, jsonDoc);
  int responseCode= schema.POST(jsonDoc);
  Serial.print("responseCode:");
  Serial.println(responseCode);
  if(responseCode){
    Serial.println("Data inserted successfully");
  }
  else{
    Serial.println("server failed");
  }

  schema.end();
}
else{
  Serial.print("Failed to connect to wifi");
}
if(distance<=20){
    digitalWrite(ledpin1,HIGH);
    digitalWrite(ledpin2,LOW);
    digitalWrite(ledpin3,LOW);
    delay(3000);
  }
  else if(distance>=21 && distance<=79){
    digitalWrite(ledpin2,HIGH);
    digitalWrite(ledpin1,LOW);
    digitalWrite(ledpin3,LOW);
    delay(3000);
  }
  else if(distance>=80){
    digitalWrite(ledpin3,HIGH);
    digitalWrite(ledpin2,LOW);
    digitalWrite(ledpin1,LOW);
    delay(3000);
  }
  else{
    Serial.println("Safe on the gate");
  }
delay(500);
}
