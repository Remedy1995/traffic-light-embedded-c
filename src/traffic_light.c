#include "traffic_light.h"
#include "config.h"

static TrafficState currentState;
static unsigned long stateStartTime;

static void set_lights(int red, int yellow, int green)
{
    digitalWrite(RED_LED, red);
    digitalWrite(YELLOW_LED, yellow);
    digitalWrite(GREEN_LED, green);
}

void traffic_light_init()
{
    pinMode(RED_LED, OUTPUT);
    pinMode(YELLOW_LED, OUTPUT);
    pinMode(GREEN_LED, OUTPUT);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    currentState = GREEN_STATE;
    stateStartTime = millis();

    set_lights(LOW, LOW, HIGH);
}

void traffic_light_update()
{
    unsigned long currentTime = millis();

    switch(currentState)
    {
        case GREEN_STATE:

            if((currentTime - stateStartTime >= GREEN_TIME) || digitalRead(BUTTON_PIN) == LOW)
            {
                set_lights(LOW, HIGH, LOW);
                currentState = YELLOW_STATE;
                stateStartTime = currentTime;
            }

        break;

        case YELLOW_STATE:

            if(currentTime - stateStartTime >= YELLOW_TIME)
            {
                set_lights(HIGH, LOW, LOW);
                currentState = RED_STATE;
                stateStartTime = currentTime;
            }

        break;

        case RED_STATE:

            if(currentTime - stateStartTime >= RED_TIME)
            {
                set_lights(LOW, LOW, HIGH);
                currentState = GREEN_STATE;
                stateStartTime = currentTime;
            }

        break;
    }
}