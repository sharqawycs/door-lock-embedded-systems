#include "tm4c123gh6pm.h"
#include "HMI_ECU/dio.h"
#include "HMI_ECU/leds.h"
#include "HMI_ECU/timer.h"

/* LCD is connected to Port B:
 * PB2-PB5 = Data (D4-D7)
 * PB6 = RS
 * PB7 = EN
 */

int main(void)
{
    Timer_Init();
    init_leds();
    
    /* Initialize Port B pins as outputs */
    DIO_Init(PORTB, PIN2, OUTPUT);
    DIO_Init(PORTB, PIN3, OUTPUT);
    DIO_Init(PORTB, PIN4, OUTPUT);
    DIO_Init(PORTB, PIN5, OUTPUT);
    DIO_Init(PORTB, PIN6, OUTPUT);
    DIO_Init(PORTB, PIN7, OUTPUT);
    
    /* Signal: Test started */
    led_green_flash(3);
    DelayMs(1000);
    
    /* Toggle all LCD pins to verify connections */
    while (1)
    {
        /* Turn ON all pins - RED LED */
        led_red_flash(1);
        DIO_WritePin(PORTB, PIN2, HIGH);
        DIO_WritePin(PORTB, PIN3, HIGH);
        DIO_WritePin(PORTB, PIN4, HIGH);
        DIO_WritePin(PORTB, PIN5, HIGH);
        DIO_WritePin(PORTB, PIN6, HIGH);
        DIO_WritePin(PORTB, PIN7, HIGH);
        DelayMs(1000);
        
        /* Turn OFF all pins - GREEN LED */
        led_green_flash(1);
        DIO_WritePin(PORTB, PIN2, LOW);
        DIO_WritePin(PORTB, PIN3, LOW);
        DIO_WritePin(PORTB, PIN4, LOW);
        DIO_WritePin(PORTB, PIN5, LOW);
        DIO_WritePin(PORTB, PIN6, LOW);
        DIO_WritePin(PORTB, PIN7, LOW);
        DelayMs(1000);
    }
}
