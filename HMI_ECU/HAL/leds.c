#include "leds.h"
#include "../MCAL/dio.h"
#include "../MCAL/timer.h"

#define LED_PORT  PORTF
#define LED_RED   PIN1
#define LED_GREEN PIN3

void init_leds(void)
{
    DIO_Init(LED_PORT, LED_RED, OUTPUT);
    DIO_Init(LED_PORT, LED_GREEN, OUTPUT);
    DIO_WritePin(LED_PORT, LED_RED, LOW);
    DIO_WritePin(LED_PORT, LED_GREEN, LOW);
}

void led_red_flash(uint8_t times)
{
    for(uint8_t i = 0; i < times; i++)
    {
        DIO_WritePin(LED_PORT, LED_RED, HIGH);
        DelayMs(500);
        DIO_WritePin(LED_PORT, LED_RED, LOW);
        DelayMs(500);
    }
}

void led_green_flash(uint8_t times)
{
    for(uint8_t i = 0; i < times; i++)
    {
        DIO_WritePin(LED_PORT, LED_GREEN, HIGH);
        DelayMs(500);
        DIO_WritePin(LED_PORT, LED_GREEN, LOW);
        DelayMs(500);
    }
}
