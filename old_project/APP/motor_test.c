/**
 * @file    motor_test.c
 * @brief   Application-level test for DC Motor HAL driver.
 *
 * This test verifies:
 *  - Motor initialization
 *  - Clockwise rotation
 *  - Counter-clockwise rotation
 *  - Stop functionality
 *
 * ECU: CONTROL_ECU
 * Layer: Application (Test)
 */

#include "motor.h"
#include "mcal_timer.h"   /* For Gptm_Init, Gptm_DelayMs */
#include "std_types.h"

/********************************************************************
 *                        Test Functions                            *
 ********************************************************************/

/**
 * @brief Runs a sequence of motor tests.
 */
void Motor_Test(void)
{
    /* Initialize motor */
    Motor_Init();

    /* --------------------------------------------------
     * Test 1: Rotate motor clockwise
     * -------------------------------------------------- */
    Motor_RotateCW();
    Gptm_DelayMs(3000);   /* Run CW for 30 seconds */

    /* Stop motor */
    Motor_Stop();
    Gptm_DelayMs(1000);

    /* --------------------------------------------------
     * Test 2: Rotate motor counter-clockwise
     * -------------------------------------------------- */
    Motor_RotateCCW();
    Gptm_DelayMs(3000);   /* Run CCW for 3 seconds */

    /* Stop motor */
    Motor_Stop();
    Gptm_DelayMs(1000);

    /* --------------------------------------------------
     * Test 3: Direction switching stress test
     * -------------------------------------------------- */
    for (uint8 i = 0; i < 3; i++)
    {
        Motor_RotateCW();
        Gptm_DelayMs(1000);

        Motor_Stop();
        Gptm_DelayMs(300);

        Motor_RotateCCW();
        Gptm_DelayMs(1000);

        Motor_Stop();
        Gptm_DelayMs(300);
    }

    /* --------------------------------------------------
     * Test finished – motor should be STOPPED
     * -------------------------------------------------- */
    Motor_Stop();
}

/********************************************************************
 *                            Main                                  *
 ********************************************************************/

int main(void)
{
    /* Initialize timer module (needed for delays) */
    Gptm_Init();

    /* Run motor test */
    Motor_Test();

    /* End of test: loop forever */
    while (1)
    {
        /* Idle loop */
        Gptm_DelayMs(1000);
    }
}
