#include "tm4c123gh6pm.h"
#include "Control_ECU/motor.h"
#include "HMI_ECU/timer.h"

int main(void)
{
    Timer_Init();
    Motor_Init();

    /* Rotate Right */
    Motor_Right();
    DelayMs(8000);

    Motor_Stop();
    DelayMs(500);

    /* Rotate Left */
    Motor_Left();
    DelayMs(8000);
    
    Motor_Stop();

    while (1);
}
