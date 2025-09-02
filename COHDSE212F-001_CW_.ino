#include <Servo.h>  //servo library
Servo myservo;      // create servo object to control servo

int Echo = 13;//Pin to D13
int Trig = 12;//Pin to D12

#define ENA 5
#define ENB 6
#define IN1 3
#define IN2 4
#define IN3 2
#define IN4 7

int Sensor1;  //line following sensor
int Sensor2;  //line following sensor
int Sensor3;  //line following sensor
int Sensor4;  //line following sensor

int SensorLeft;
int SensorRight;

int SensorMiddle1;
int SensorMiddle2; 
 

int rightDistance = 0, leftDistance = 0, middleDistance = 0;



    void stop() 
    {
      //stop function
  
        digitalWrite(ENA, LOW);//Set the speed of ENA to low 
        digitalWrite(ENB, LOW);//Set the speed of ENB to low
        Serial.println("Stop!");
    }
    void left()
    {
      // Left function
  
        analogWrite(ENA, 150);
        analogWrite(ENB, 150);
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, HIGH);
        delay(75);
        digitalWrite(IN3,HIGH);
        digitalWrite(IN4, LOW);
        delay(75);
        
        Serial.println("trun left");
    }
    void right()
    {
      // Right function
      
        analogWrite(ENA, 150);
        analogWrite(ENB, 150);        
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        delay(75);
        digitalWrite(IN3,LOW );
        digitalWrite(IN4, HIGH);
        delay(75);
        
        Serial.println("trun right");
    }
    void forward()
    {
        analogWrite(ENA, 80);
        analogWrite(ENB, 80);
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2,LOW);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        
        Serial.println("forward");
    }
    void back()
    {
      // Back function
      
        analogWrite(ENA, 115);
        analogWrite(ENB, 115);
        digitalWrite(IN1, LOW);
        digitalWrite(IN2,HIGH);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, HIGH);
        
        Serial.println("Back");
        delay(100);
    }



    //After Detecting an object
    void left1()
    {
       analogWrite(ENA, 150);
       analogWrite(ENB, 150);
       digitalWrite(IN1, LOW);
       digitalWrite(IN2, HIGH);
       delay(300);
       digitalWrite(IN3,HIGH);
       digitalWrite(IN4, LOW);
       delay(300);
    }
    void right1()
    {
        analogWrite(ENA, 150);
        analogWrite(ENB, 150);        
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2, LOW);
        delay(300);
        digitalWrite(IN3,LOW );
        digitalWrite(IN4, HIGH);
        delay(300);
    }
    void forward1()
    {
       // Forward function
       
        analogWrite(ENA, 100);
        analogWrite(ENB, 100);
        digitalWrite(IN1, HIGH);
        digitalWrite(IN2,LOW);
        digitalWrite(IN3, HIGH);
        digitalWrite(IN4, LOW);
        
        Serial.println("forward");
        delay(750);
    }
    
    float GetDistance()
    {
      float distance;
  
      // Send a low short pulse to Trig to trigger the ranging
  
        digitalWrite(Trig, LOW); //Send a low level to Trig
        delayMicroseconds(2); 
        digitalWrite(Trig, HIGH); 
        delayMicroseconds(10);
        digitalWrite(Trig, LOW);

        distance = pulseIn(Echo, HIGH) / 58.00;
     
        Serial.print("Distance = ");
        Serial.println(distance);//The serial output distance is converted into cm
        return distance;
     }



void setup() 
{ 
  
  myservo.attach(A0,700,2400);  // attach servo on pin 3 to servo object
  pinMode(Echo, INPUT);
  pinMode(Trig, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(8, INPUT);
  pinMode(9, INPUT);
  pinMode(10, INPUT);
  pinMode(11, INPUT);
  Serial.begin(9600);

  
  myservo.write(100);  //setservo position according to scaled value
  delay(100);

}





void loop()
{

    Sensor1         = digitalRead(8);
    Sensor2         = digitalRead(9);
    Sensor3         = digitalRead(10);
    Sensor4         = digitalRead(11);
    
    SensorLeft      = digitalRead(A2);//The sensor on the left
    SensorRight     = digitalRead(A5);//The sensor on the Right
    
    SensorMiddle1   = digitalRead(A3);//The sensor on the Middle
    SensorMiddle2   = digitalRead(A4);//The sensor on the Middle
    
    middleDistance  = GetDistance();  //getDistance();

    if(SensorMiddle1 == LOW && SensorMiddle2 == LOW )
    {
        stop();
    }
    else if ((Sensor4 == LOW || Sensor3 == LOW) && (Sensor2 == HIGH || Sensor1 == HIGH))
    {
        left();
    }
    
    else if((Sensor4 == HIGH || Sensor3 == HIGH) && (Sensor2 == LOW || Sensor1 == LOW))
    {
        right();
    }
    else if((Sensor4 == HIGH || Sensor3 == HIGH) && (Sensor2 == HIGH || Sensor1 == HIGH))
    {
        left();   
    }
    else  if(Sensor4 == LOW && Sensor3 == LOW && Sensor2 == LOW && Sensor1 == LOW)
    {
            if(!SensorLeft)
              {
                right();
                delay(300);                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  
              }
            if(!SensorRight)
              {
                left();
                delay(300);
              }
            if(middleDistance <= 20)
              {
                stop();
                delay(500);
                myservo.write(10);
                delay(500);
                rightDistance = GetDistance();//getDistance();

                delay(500);
                myservo.write(100);
                delay(500);
                myservo.write(180);
                delay(500);
                leftDistance = GetDistance();//getDistance();

                delay(500);
                myservo.write(100);
                delay(500);
     
                    if(rightDistance > leftDistance) 
                      {
                        back();
                        right1();
                        forward1();
                        left1();
                        forward1();
                        left1();
                        forward();
                      }
                    else if(rightDistance < leftDistance) 
                      {
                        back();
                        left1();
                        forward1();
                        right1();
                        forward1();
                        right1();
                        forward();
                      }   
                    else 
                      {
                        forward();
                      }
              }
          else
              {
                forward();
              } 
    }
    else  if((Sensor3 == HIGH || Sensor2 == HIGH ) && Sensor4 == LOW && Sensor1 == LOW)
    {
            if(!SensorLeft)
              {
                right();
                delay(300);                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  
              }
            if(!SensorRight)
              {
                left();
                delay(300);
              }
    
            if(middleDistance <= 20)
              {
                stop();
                delay(500);
                myservo.write(10);
                delay(500);
                rightDistance = GetDistance();//getDistance();

                delay(500);
                myservo.write(100);
                delay(500);
                myservo.write(180);
                delay(500);
                leftDistance = GetDistance();//getDistance();

                delay(500);
                myservo.write(100);
                delay(500);
     
                    if(rightDistance > leftDistance) 
                      {
                        back();
                        right1();
                        forward1();
                        left1();
                        forward1();
                        left1(); 
                        forward();
                      }
                    else if(rightDistance < leftDistance) 
                      {
                        back();
                        left1();
                        forward1();
                        right1();
                        forward1();
                        right1(); 
                        forward();
                      }        
                    else 
                      {
                        forward();
                      }
              }
            else
              {
                forward();
              }
    }
    
    else
    {
        analogWrite(ENA, 0);
        analogWrite(ENB, 0);
        digitalWrite(IN1, LOW);
        digitalWrite(IN2,LOW);
        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
    }
        
}
