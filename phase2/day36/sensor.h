#ifndef SENSOR_H
#define SENSOR_H
#define MAX_HISTORY 10
#include <stddef.h>

typedef struct {
  int temperature;
  int humidity;
  int brightness;
} SensorData;

typedef struct {
  SensorData history[MAX_HISTORY];
  size_t count;
} SensorHistory;

int checkSensor(const SensorData *p);

int inputSensor(SensorData *p);

int addSensor(SensorHistory *h, const SensorData *p);

int calculateAverage(const SensorHistory *h, SensorData *average);

#endif