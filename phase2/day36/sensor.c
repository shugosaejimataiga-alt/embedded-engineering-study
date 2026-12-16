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