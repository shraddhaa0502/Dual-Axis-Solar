#define BLYNK_TEMPLATE_ID "TMPL3CMB9TWQh"
#define BLYNK_TEMPLATE_NAME "ESP32Solar"
#define BLYNK_AUTH_TOKEN "qutDDm2bzlnMx_CSW-5O3oLB3btPPnYQ"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <ESP32Servo.h>
#define BLYNK_AUTH_TOKEN
"YOUR_BLYNK_AUTH_TOKEN"

// ---------------- WiFi ----------------
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "ESP32";
char pass[] = "12345678";

BlynkTimer timer;

// ---------------- DHT ----------------
#define DHTPIN 5
#define DHTTYPE DHT11  
DHT dht(DHTPIN, DHTTYPE);

// ---------------- LDR ----------------
#define LDR1 23
#define LDR2 21

// ---------------- Sensors ----------------
#define VOLTAGE_PIN 35

#define REF_VOLTAGE    3.3

#define R1             30000.0
#define R2             7500.0
#define ADC_RESOLUTION 4095.0
// ---------------- Servo ----------------
#define SERVO_PIN 15   // Horizontal
//#define SERVO2_PIN 35 // Vertical (changed from 20)

Servo servoMotor;
//Servo servo2;

int pos;

// ---------------- Outputs ----------------
#define LED1 25
#define LED2 26
#define MOTOR_PIN 2

// ---------------- Sensor + Tracking ----------------
void sendSensor()
{
  // ---- DHT ----
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(h) && !isnan(t)) {
    Blynk.virtualWrite(V3, t);
    Blynk.virtualWrite(V4, h);
  }

  // ---- LDR (ANALOG FIXED) ----
  int ldr1 = digitalRead(LDR1);
  int ldr2 = digitalRead(LDR2);

  // ---- Voltage ----
  int adc_value = analogRead(VOLTAGE_PIN);
  float voltage_adc = ((float)adc_value * REF_VOLTAGE) / ADC_RESOLUTION;
  float voltage = voltage_adc * (R1 + R2) / R2* 0.25;



  // ---- Send to Blynk ----
  Blynk.virtualWrite(V2, ldr1);
  Blynk.virtualWrite(V8, ldr2);
  Blynk.virtualWrite(V0, voltage);

  // ---- Serial ----
  Serial.print("Temp: "); Serial.print(t);
  Serial.print("C |Hum: "); Serial.print(h);
  Serial.print("% LDR1: "); Serial.print(ldr1);
  Serial.print(" LDR2: "); Serial.print(ldr2);
  Serial.print(" Volt: "); Serial.println(voltage, 2);

    if (ldr2 > ldr1) {
      // More light on left, move RIGHT (reversed)
    int pos = 0;
    // in steps of 1 degree
    servoMotor.write(pos);
    delay(15); // waits 15ms to reach the position
    }
    else if(ldr2 < ldr1) 
    {
    int pos = 90;
    // in steps of 1 degree
    servoMotor.write(pos);
    delay(15); // waits 15ms to reach the position
  
    } 
    else if(ldr1 == ldr2)
    {
      int pos = 45;
    servoMotor.write(pos);
    delay(15); // waits 15ms to reach the position
  }
    }


// ---------------- BLYNK CONTROLS ----------------

// LED1
BLYNK_WRITE(V5)
{
  digitalWrite(LED1, param.asInt());
}

// LED2
BLYNK_WRITE(V6)
{
  digitalWrite(LED2, param.asInt());
}

// Motor
BLYNK_WRITE(V7)
{
  digitalWrite(MOTOR_PIN, param.asInt());
}

// ---------------- SETUP ----------------
void setup()
{
  Serial.begin(115200);

  analogSetAttenuation(ADC_11db);

  pinMode(LDR1, INPUT);
  pinMode(LDR2, INPUT);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);

  servoMotor.attach(SERVO_PIN); 
  delay(2500);
  dht.begin();

  Blynk.begin(auth, ssid, pass);

  timer.setInterval(1000L, sendSensor);
}

// ---------------- LOOP ----------------
void loop()
{
  Blynk.run();
  timer.run();
}