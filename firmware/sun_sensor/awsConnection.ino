// Connects to WiFi and gets the correct UTC time from the internet (NTP), since the ESP32 has no clock of its own (#11)

#include <WiFi.h>
#include <time.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "config.h"

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #include "secrets.example.h"   // fake values so the build check can compile without secrets.h
#endif


// Topics to publish to AWS, you will need to use these when setting up your S3 Bucket Rule inside of your AWS IoT to pull the right data from IoT to S3
#define AWS_IOT_PUBLISH_TOPIC   "esp32/pub"
#define AWS_IOT_SUBSCRIBE_TOPIC "esp32/sub"

// Secure net and PubSub to allow interfacing with AWS IOT
WiFiClientSecure net = WiFiClientSecure();
PubSubClient client(net);

// THIS REQUIRES PubSubClient AND ArduinoJson(Benoit Blanchon Version) LIBRARIES TO WORK CORRECTLY !

void connectAWS() {
  // Configure WiFiClientSecure to use the AWS IoT device credentials
  net.setCACert(AWS_CERT_CA);
  net.setCertificate(AWS_CERT_CRT);
  net.setPrivateKey(AWS_CERT_PRIVATE);
 
  // Connect to the MQTT broker on the AWS endpoint we defined earlier
  client.setServer(AWS_IOT_ENDPOINT, 8883);
 
  // Create a message handler
  client.setCallback(messageHandler);
 
  Serial.println("Connecting to AWS IOT");
 
  while (!client.connect(THINGNAME))
  {
    Serial.print(".");
    delay(100);
  }
 
  if (!client.connected())
  {
    Serial.println("AWS IoT Timeout!");
    return;
  }
 
  // Subscribe to a topic
  client.subscribe(AWS_IOT_SUBSCRIBE_TOPIC);
 
  Serial.println("AWS IoT Connected!");
}


// This publishMessage will need to be changed depending on what data you want to send
void publishMessage(double ratio_AWS, String state_AWS)
{
  Serial.println("Publishing...");
  StaticJsonDocument<200> doc;
  doc["Ratio"] = ratio_AWS;
  doc["State"] = state_AWS;
  doc["Degrees"] = 0.00;
  char jsonBuffer[512];
  serializeJson(doc, jsonBuffer); // print to client
 
  client.publish(AWS_IOT_PUBLISH_TOPIC, jsonBuffer);
  Serial.println("Published!");
}
 
void messageHandler(char* topic, byte* payload, unsigned int length)
{
  Serial.print("incoming: ");
  Serial.println(topic);
 
  StaticJsonDocument<200> doc;
  deserializeJson(doc, payload);
  const char* message = doc["message"];
  Serial.println(message);
}
