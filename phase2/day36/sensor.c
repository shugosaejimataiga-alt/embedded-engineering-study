#include "sensor.h"
#include <stddef.h>

int checkSensor(const SensorData *p)
{
  if (p == NULL) {
    return -1;
  }

  if (!(p->temperature >= -40 && p->temperature <= 85)) {
    return -1;
  }

  if (!(p->humidity >= 0 && p->humidity <= 100)) {
    return -1;
  }

  if (!(p->brightness >= 0 && p->brightness <= 10000)) {
    return -1;
  }

  return 0;
}


int inputSensor(SensorData *p)
{
  if (p == NULL) {
    return -1;
  }

  int result1;
  printf("温度入力してください");
  result1 = scanf("%d", &p->temperature);
  if (result1 != 1) {
    return -1;
  }

  int result2;
  printf("湿度入力してください");
  result2 = scanf("%d", &p->humidity);
  if (result2 != 1) {
    return -1;
  }

  int result3;
  printf("明るさを入力してください");
  result3 = scanf("%d", &p->brightness);
  if (result3 != 1) {
    return -1;
  }

  return 0;
}



int addSensor(SensorHistory *h, const SensorData *p)
{
  if (h == NULL || p == NULL) {
    return -1;
  }

  if (h->count >= MAX_HISTORY) {
    return -1;
  }

  int result = checkSensor(p);

  if (result != 0) {
    return -1;
  }

  h->history[h->count] = *p;
  h->count++;

  return 0;
}



int calculateAverage(const SensorHistory *h, SensorData *average)
{
  if (h = NULL || average == NULL) {
    return -1;
  }

  if (h->count >= MAX_HISTORY || h->count == 0) {
    return -1;
  }

  int totalTemperature = 0;
  int totalHumidity = 0;
  int totalBrightness = 0;

  for (size_t i = 0; i < h->count; i++) {
    totalTemperature += h->temperature[i];
    totalHumidity += h->humidity[i];
    totalBrightness += h->braightness[i];
  }

    average->temperature = totalTemperature / (int)h->count;
    average->humidity = totalHumidity / (int)h->count;
    average->brightness = totalBraightness / (int)h->count;
}