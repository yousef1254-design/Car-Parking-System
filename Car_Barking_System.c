/*
 * Car_Barking_System.c
 *
 *  Created on: Nov 14, 2026
 *      Author: YOUSEF
 */


#include "std_types.h"
#include <util/delay.h>
#include "LCD.h"
#include "LED.h"
#include "BUZZER.h"
#include "ULTRASONIC.h"


#define DISTANCE_STOP_MAX_CM        5    /* <= 5  : all LEDs flash + buzzer + "Stop" */
#define DISTANCE_ALL_LEDS_MAX_CM    10   /* 6-10  : all LEDs ON                      */
#define DISTANCE_RG_LEDS_MAX_CM     15   /* 11-15 : Red + Green ON                   */
#define DISTANCE_RED_LED_MAX_CM     20   /* 16-20 : Red only, > 20: everything OFF   */




/* Turn the three LEDs on/off at once */
static void setLeds(uint8 red, uint8 green, uint8 blue)
{
    if (red)   { LED_on(LED_RED);   } else { LED_off(LED_RED);   }
    if (green) { LED_on(LED_GREEN); } else { LED_off(LED_GREEN); }
    if (blue)  { LED_on(LED_BLUE);  } else { LED_off(LED_BLUE);  }
}

static void controlOutputs(uint16 distance)
{
    static uint8 flash = 0;

    if ((distance == 0) || (distance > DISTANCE_RED_LED_MAX_CM))
    {
        setLeds(0, 0, 0);
        Buzzer_off();
        flash = 0;
    }
    else if (distance <= DISTANCE_STOP_MAX_CM)
    {
        /* All LEDs flashing + buzzer sounds */
        flash = !flash;
        setLeds(flash, flash, flash);
        Buzzer_on();
    }
    else if (distance <= DISTANCE_ALL_LEDS_MAX_CM)
    {
        setLeds(1, 1, 1);
        Buzzer_off();
    }
    else if (distance <= DISTANCE_RG_LEDS_MAX_CM)
    {
        setLeds(1, 1, 0);
        Buzzer_off();
    }
    else
    {
        setLeds(1, 0, 0);
        Buzzer_off();
    }
}


static void updateLcd(uint16 distance)
{
    static boolean labels_drawn = FALSE;
    static uint16  prev_distance = 0xFFFF;
    static uint8   prev_stop = 0xFF;
    uint8 stop = ((distance != 0) && (distance <= DISTANCE_STOP_MAX_CM)) ? 1 : 0;


    if (labels_drawn == FALSE)
    {
        LCD_displayStringRowColumn(0, 0, "Distance= ");
        LCD_displayStringRowColumn(0, 14, "cm");
        labels_drawn = TRUE;
    }

    if (distance != prev_distance)
    {
        LCD_moveCursor(0, 10);
        LCD_intgerToString(distance);
        if (distance < 100)
        {
            LCD_displayString(" ");
        }
        if (distance < 10)
        {
            LCD_displayString(" ");
        }
        prev_distance = distance;
    }

    if (stop != prev_stop)
    {
        if (stop)
        {
            LCD_displayStringRowColumn(1, 0, "Stop");
        }
        else
        {
            LCD_displayStringRowColumn(1, 0, "    ");
        }
        prev_stop = stop;
    }
}

int main(void)
{
    uint16 distance = 0;


    LCD_init();
    LEDS_init();
    Buzzer_init();
    Ultrasonic_init();

    while (1)
    {
        /* Measure the distance */
        distance = Ultrasonic_readDistance();

        /* LEDs + Buzzer */
        controlOutputs(distance);

        /* LCD */
        updateLcd(distance);

        /* Wait before the next measurement (also sets the flashing rate) */
        _delay_ms(100);
    }
}
