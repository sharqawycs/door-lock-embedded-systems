/******************************************************************************
 * File: motor.c
 * Module: Motor Driver
 * Description: DC Motor HAL implementation for direction control
 * Hardware connections from 'ours' folder:
 *   IN1 -> PD0 (Motor input 1)
 *   IN2 -> PD1 (Motor input 2)
 ******************************************************************************/

#include "motor.h"
#include "../MCAL/dio.h"

/******************************************************************************
 *                              Pin Configuration                              *
 ******************************************************************************/

/*
 * Motor pins connected to Port D
 * IN1 -> PD0 (Motor input 1)
 * IN2 -> PD1 (Motor input 2)
 */
#define MOTOR_PORT      PORTD
#define MOTOR_IN1       PIN0
#define MOTOR_IN2       PIN1

/******************************************************************************
 *                          Function Definitions                               *
 ******************************************************************************/

/*
 * Motor_Init
 * Initializes PD0 and PD1 as output pins for motor control.
 * Sets both pins to LOW initially (motor stopped).
 */
void Motor_Init(void) {
    /* Initialize IN1 (PD0) as output */
    DIO_Init(MOTOR_PORT, MOTOR_IN1, OUTPUT);
    
    /* Initialize IN2 (PD1) as output */
    DIO_Init(MOTOR_PORT, MOTOR_IN2, OUTPUT);
    
    /* Start with motor stopped (both pins LOW) */
    DIO_WritePin(MOTOR_PORT, MOTOR_IN1, LOW);
    DIO_WritePin(MOTOR_PORT, MOTOR_IN2, LOW);
}

/*
 * Motor_Right
 * Rotates the motor clockwise: IN1=HIGH, IN2=LOW
 */
void Motor_Right(void) {
    DIO_WritePin(MOTOR_PORT, MOTOR_IN1, HIGH);
    DIO_WritePin(MOTOR_PORT, MOTOR_IN2, LOW);
}

/*
 * Motor_Left
 * Rotates the motor counter-clockwise: IN1=LOW, IN2=HIGH
 */
void Motor_Left(void) {
    DIO_WritePin(MOTOR_PORT, MOTOR_IN1, LOW);
    DIO_WritePin(MOTOR_PORT, MOTOR_IN2, HIGH);
}

/*
 * Motor_Stop
 * Stops the motor: IN1=LOW, IN2=LOW
 */
void Motor_Stop(void) {
    DIO_WritePin(MOTOR_PORT, MOTOR_IN1, LOW);
    DIO_WritePin(MOTOR_PORT, MOTOR_IN2, LOW);
}
