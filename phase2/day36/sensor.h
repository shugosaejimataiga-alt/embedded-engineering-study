#ifndef SENSOR_H
#define SENSOR_H

typedef struct {
  int temperature;
  int humidity;
  int brightness;
} SensorData;

int checkSensor(const SensorData *p);

#endif