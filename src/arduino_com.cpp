#include <Arduino.h>
unsigned long lastTimeMessageSent = millis();
void setup(){
 Serial.begin(115200);
 while(!Serial){}
 while(Serial.available()>0){
    Serial.read();
 }
}
void loop(){
    if(Serial.available()>0){
        String cmd = Serial.readStringUntil('\n');
        cmd.toUpperCase();
        Serial.println(cmd);
    }
    unsigned long timeNow = millis();
    if(timeNow - lastTimeMessageSent >= 3000){
        lastTimeMessageSent = timeNow;
        Serial.println("Message sent every 3 seconds");

    }

}