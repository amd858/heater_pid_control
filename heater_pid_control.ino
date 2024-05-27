#include <OneWire.h>
#include <DallasTemperature.h>
#include <PID_v1.h>
#define ONE_WIRE_BUS 2
#define PIN_OUTPUT 3

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
double Setpoint, Input = 255, Output;
double Kp = 35, Ki = 1.2, Kd = 20;
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

void setup() {
  pinMode(PIN_OUTPUT, OUTPUT);
  Serial.begin(115200);
  sensors.begin();
  Input = sensors.getTempCByIndex(0);
  Setpoint = 60;
  myPID.SetMode(AUTOMATIC);
  myPID.SetSampleTime(10);
  // myPID.SetOutputLimits(0, 255);
}
unsigned long previousMillis = 0;


void loop() {
  if (millis() - previousMillis >= 5000) {
    previousMillis = millis();
    // Serial.print("Requesting temperatures...");
  }
    sensors.requestTemperatures();  // Send the command to get temperatures

  Input = sensors.getTempCByIndex(0); 
  myPID.Compute();
  Serial.print(Input, 1);
  Serial.print("      ");
  Serial.println(Output);
  analogWrite(PIN_OUTPUT, Output);
  delay(100);
}
