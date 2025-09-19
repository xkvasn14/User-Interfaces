#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include "sensorDebugging.h"
#include "distanceSensors.h"
#include "stateMachine.h"
#include "sensorFilter.h"
#include <BleKeyboard.h>
#include "mediaCommands.h"

// Change this to false when serial is not connected
#define DEBUG_MODE true
#define LOG_MODE false

#define GYRO_Y_ROTATION_ACTIVE_THRESHOLD 3.5f
#define GYRO_ROTATION_TIMEOUT_MS 1000

#define VOLUME_STEP_TOGGLE_PIN GPIO_NUM_23

// ---- Globals ----
Adafruit_MPU6050 mpu;
DistanceSensors dist_sensors;
SensorFilter filter = SensorFilter();
StateMachine stateMachine;

int64_t lastFlickedTimeMS = 0;
bool flickedWrist = false;

// --------- Functions --------------
void setupMPU()
{
  // Try to initialize!
  if (!mpu.begin())
  {
    if (DEBUG_MODE)
    {
      Serial.println("Failed to find MPU6050 chip");
    }
    while (1)
    {
      delay(10);
    }
  }

  // Configure Settings
  mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_10_HZ);

  delay(100);
}

/*------------------------------------*/

/// Executed only once
void setup()
{
  if (DEBUG_MODE)
  {
    // For terminal redraws with PuTTY
    // Serial.print("\033[3J");
  }
  Serial.begin(115200);
  pinMode(VOLUME_STEP_TOGGLE_PIN, INPUT_PULLUP);
  bleKeyboard.begin();
  bleKeyboard.setDelay(1);
  setupMPU();
  dist_sensors.initialize();
}

// Executed in a loop
void loop()
{
  // Read gyro sensor values
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Wrist movement detection
  int64_t currentTimeMS = esp_timer_get_time() / 1000;
  if(abs(g.gyro.y) > GYRO_Y_ROTATION_ACTIVE_THRESHOLD) {
    lastFlickedTimeMS = currentTimeMS;
    flickedWrist = true;
  }
  if(currentTimeMS > lastFlickedTimeMS + GYRO_ROTATION_TIMEOUT_MS) {
    // It has been some time since wrist movement occured
    flickedWrist = false;
  }

  // Read distance values
  dist_sensors.readDistances();
  float distance1 = dist_sensors.getDistance1();
  float distance2 = dist_sensors.getDistance2();
  int64_t time1 = dist_sensors.getStartTime1();
  int64_t time2 = dist_sensors.getStartTime2();

  filter.addDistances(distance1, distance2);
  float avgDistance1 = filter.getAvgDistance1();
  float avgDistance2 = filter.getAvgDistance2();

  if (DEBUG_MODE)
  {
    if (LOG_MODE)
    {
      // To log the outputs to a file use 'pio device monitor > logFile.txt' in the terminal
      SensorDebug::printDistanceForLogFormat(distance1, distance2, time1, time2);
    }
    else
    {
      for (int i = 0; i < 11; i++)
      {
        // For terminal redraws with PuTTY
        Serial.print("\033[A");
      }
      stateMachine.printCurrentState();
      SensorDebug::printAcceleration(a);
      SensorDebug::printRotation(g);
      SensorDebug::printStartTimes(time1, time2);
      SensorDebug::printDistance(distance1, distance2);
      SensorDebug::printAvgDistance(avgDistance1, avgDistance2);
    }
  }

  stateMachine.advanceState(avgDistance1, avgDistance2, time1, time2, a.acceleration, flickedWrist);

  if (DEBUG_MODE)
  {
    Serial.println("------------------");
  }

  delay(75);
  
}
