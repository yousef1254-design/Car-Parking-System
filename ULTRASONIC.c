
/*
 * LED.h
 *
 *  Created on: Oct 29, 2026
 *      Author: YOUSEF
 */
#include "ULTRASONIC.h"
#include "ICU.h"
#include <avr/io.h>
#include <util/delay.h>

static volatile uint8  g_edgeCount = 0;
static volatile uint16 g_pulseTicks = 0;


void Ultrasonic_edgeProcessing(void)
{
    g_edgeCount++;

    if (g_edgeCount == 1)
    {

        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(FALLING);
    }
    else if (g_edgeCount == 2)
    {

        g_pulseTicks = ICU_getInputCaptureValue();
        ICU_clearTimerValue();
        ICU_setEdgeDetectionType(RAISING);
    }
}

void Ultrasonic_init(void)
{

    ICU_ConfigType icu_config = {F_CPU_8, RAISING};

    ICU_init(&icu_config);
    ICU_setCallBack(Ultrasonic_edgeProcessing);


    GPIO_setupPinDirection(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, PIN_OUTPUT);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, LOGIC_LOW);

#if (ULTRASONIC_ENABLE_GLOBAL_INT == 1)

    SREG |= (1<<7);
#endif
}

void Ultrasonic_Trigger(void)
{
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, LOGIC_HIGH);
    _delay_us(ULTRASONIC_TRIGGER_PULSE_US);
    GPIO_writePin(ULTRASONIC_TRIGGER_PORT_ID, ULTRASONIC_TRIGGER_PIN_ID, LOGIC_LOW);
}

uint16 Ultrasonic_readDistance(void)
{
    uint16 timeout = ULTRASONIC_TIMEOUT_MS * 100;
    uint16 ticks   = 0;
    uint16 distance = 0;

    g_edgeCount = 0;
    g_pulseTicks = 0;
    ICU_setEdgeDetectionType(RAISING);
    ICU_clearTimerValue();

    /* Send the trigger pulse */
    Ultrasonic_Trigger();

    /* Wait until both edges are captured (or timeout) */
    while ((g_edgeCount < 2) && (timeout > 0))
    {
        _delay_us(10);
        timeout--;
    }

    if (g_edgeCount < 2)
    {
        /* No echo received */
        ICU_setEdgeDetectionType(RAISING);
        return 0;
    }

    ticks = g_pulseTicks;

    distance = (uint16)((((float32)ticks * ULTRASONIC_ICU_PRESCALER *
                          (ULTRASONIC_SOUND_SPEED_CM_S / 2UL)) / (float32)F_CPU) + 0.5);

    return distance;
}
