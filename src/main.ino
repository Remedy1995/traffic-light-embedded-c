#include "traffic_light.h"

void setup()
{
    Serial.begin(9600);
    traffic_light_init();
}

void loop()
{
    traffic_light_update();
}