#include <Arduino.h>
#include <motorDriver.h>
#include "motorDriver.h"
#include "sensorDriver.h"
#include "AWS.h"
#include "secrets.h"
#include <WiFiClientSecure.h>
#include <MQTTClient.h>
#include <ArduinoJson.h>
#include "WiFi.h"
#include <iostream>
using namespace std;
int16_t left_val;
int16_t center_val;
int16_t right_val;
int LeftFlag;
int CenterFlag;
int RightFlag;
static int freq = 20000;
static uint8_t resolution = 8;
static uint8_t Channel1 = 0;
static uint8_t Channel2 = 1;
void taskLED( void * parameter);
void taskSensorsReading( void * parameter);
void taskObstacleAvoiding( void * parameter);

#define LED_BOARD 2 //change here the pin of the board to V2
void setup(){
  pinMode(LED_BOARD, OUTPUT);
  Serial.begin(9600);
  delay(1000);

  /*Configuring Motor parameters*/
  motorobject.SETUP();  
  /*Configuring the sonsor parameters for measuring the distance*/
  sensorobject.SETUP();

   /*AWS parameters*/
  //  awsobject.stayConnected();
  //  awsobject.connectAWS();

  xTaskCreate(
                    taskLED,          /* Task function. */
                    "taskLED",        /* String with name of task. */
                    2048,             /* Stack size in bytes. */
                    NULL,             /* Parameter passed as input of the task */
                    1,                /* Priority of the task. */
                    NULL);            /* Task handle. */


 xTaskCreate(
                    taskSensorsReading,          /* Task function. */
                    "taskSensorsReading",        /* String with name of task. */
                    2048,              /* Stack size in bytes. */
                    NULL,             /* Parameter passed as input of the task */
                    1,                /* Priority of the task. */
                    NULL);            /* Task handle. */

 xTaskCreate(
                    taskObstacleAvoiding,          /* Task function. */
                    "taskObstacleAvoiding",        /* String with name of task. */
                    2048,              /* Stack size in bytes. */
                    NULL,             /* Parameter passed as input of the task */
                    1,                /* Priority of the task. */
                    NULL);            /* Task handle. */
}

void loop(){

delay(1000);
}

void taskLED( void * parameter )
{
  
    //example of a task that executes for some time and then is deleted
    for(;;)
    {
      
      Serial.println("  LED Blinking Task:");
      
      //Switch on the LED
      digitalWrite(LED_BOARD, HIGH); 
      // Pause the task for 1000ms
      //delay(1000); //This delay doesn't give a chance to the other tasks to execute
      vTaskDelay(500/ portTICK_PERIOD_MS); //this pauses the task, so others can execute
      // Switch off the LED
      //digitalWrite(LED_BOARD, LOW);
      // Pause the task again for 500ms
      //vTaskDelay(500 / portTICK_PERIOD_MS);
    }
    Serial.println("  Ending task: 1");
    vTaskDelete( NULL );
}
void taskSensorsReading( void * parameter)
{

    //create an endless loop so the task executes forever
    for( ;; )
    {

        // value[0]: left, value[1]: centre, value[2]: right (on the side with Pololu logo)
        int16_t *value = sensorobject.reading();
         left_val= value[0];
         center_val= value[1];
         right_val= value[2];
        // (reading() returns value + 100) mm = distance from the edge of the board
        //Serial.printf("\r% 5d % 5d % 5d", left_val, center_val, right_val);
         /*AWS parameters*/
        awsobject.publishMessage(*value); /*  int16_t *value = sensors.reading();*/ 
        //vTaskDelay(1000 / portTICK_PERIOD_MS); //this pauses the task, so others can execute
        vTaskDelay(500 / portTICK_PERIOD_MS); //this pauses the task, so others can execute


    }
        Serial.println("  Ending task 2"); //should not reach this point but in case...
        vTaskDelete( NULL );
}
void taskObstacleAvoiding( void * parameter)
{


    //create an endless loop so the task executes forever
    for( ;; )
    {
          Serial.println("  Obstacle Avoiding Task: ");
          if(left_val<200)
          {
            LeftFlag=1;
          }
          else
          { LeftFlag=0;}

          if(right_val<200) 
          {
            RightFlag=1;
          }
          else
          { RightFlag=0; }
          if(center_val<200) 
          {
            CenterFlag=1;
          }
          else
          { 
            CenterFlag=0;
          }
              //Avoiding obstacles
          // if(CenterFlag==LeftFlag==RightFlag==1)
          // {
          // motorobject.set_speed(MotorA,Forward,255);
          // motorobject.set_speed(MotorB,Forward,0);  
          // } 
          // if(CenterFlag==LeftFlag==1 && RightFlag==0)
          // {    
          // motorobject.deviate_right();
          // }
          // if(CenterFlag==1 && LeftFlag==RightFlag==0)
          // {
          // motorobject.set_speed(MotorA,Forward,255);
          // motorobject.set_speed(MotorB,Forward,0); 
          // }
          // if(CenterFlag==1 && LeftFlag==0 && RightFlag==1)
          // {     
          // motorobject.deviate_left();
          // }
          // if(CenterFlag==LeftFlag==0 && RightFlag==1)
          // {     
          // motorobject.deviate_left();
          // }
          // if(CenterFlag==0 && LeftFlag==1 && RightFlag==0) 
          // {
          // motorobject.deviate_right();
          // }
          // if(CenterFlag==0 && LeftFlag==RightFlag==1) 
          // {
          // motorobject.set_speed(MotorA,Forward,255);
          // motorobject.set_speed(MotorB,Forward,0);   
          // }
          // if(CenterFlag==LeftFlag==RightFlag==0) 
          // {
          // motorobject.set_speed(MotorA,Forward,255);
          // motorobject.set_speed(MotorB,Forward,255);   
          // }
          //vTaskDelay(1000 / portTICK_PERIOD_MS); //this pauses the task, so others can execute

        //Changing the frequency of LED
        int frq;
        if(CenterFlag==1)
        {
          frq = freq/200; 
          ledcChangeFrequency(Channel1,  frq, resolution);

        }

        if(RightFlag==1)
        {
           frq = freq/400; 
          ledcChangeFrequency(Channel1,  frq, resolution);
        }
        if(LeftFlag==1)
        {
          frq = freq/50; 

          ledcChangeFrequency(Channel1,  frq, resolution);
        }
        else
        {
          ledcChangeFrequency(Channel1, 10, resolution);
        }

        Serial.printf("Frequency %d\n", frq);
        vTaskDelay(500 / portTICK_PERIOD_MS); //this pauses the task, so others can execute

    }
        Serial.println("Ending task 2"); //should not reach this point but in case...
        vTaskDelete( NULL );
}




