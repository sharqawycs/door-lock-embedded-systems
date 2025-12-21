/**
 * @file    mcal_gpio.h
 * @brief   MCAL - GPIO driver for TM4C123 (Tiva C).
 *
 * Layer:   MCAL
 * Purpose:
 *   - Provide a simple, ECU-independent GPIO abstraction.
 *   - Wrap TivaWare GPIO functions in a project-wide API.
 *
 * This is the ONLY layer that should access TivaWare GPIO directly.
 */

#ifndef MCAL_GPIO_H_
#define MCAL_GPIO_H_

/*====================================================================
 *                             INCLUDES
 *===================================================================*/

#include "std_types.h"

/*====================================================================
 *                          TYPE DEFINITIONS
 *===================================================================*/

/**
 * @brief Logical port IDs used in the project.
 *
 * These are logical IDs, not base addresses. They are mapped to
 * real TivaWare port bases in mcal_gpio.c.
 */
typedef enum
{
    PORTA_ID = 0,
    PORTB_ID,
    PORTC_ID,
    PORTD_ID,
    PORTE_ID,
    PORTF_ID,
    NUM_GPIO_PORTS
} Gpio_PortType;

/**
 * @brief Logical pin IDs (0..7) within a port.
 *
 * Each pin corresponds to a bit in the port's data register.
 */
typedef enum
{
    PIN0_ID = 0,
    PIN1_ID,
    PIN2_ID,
    PIN3_ID,
    PIN4_ID,
    PIN5_ID,
    PIN6_ID,
    PIN7_ID
} Gpio_PinType;

/**
 * @brief Direction of a GPIO pin.
 */
typedef enum
{
    GPIO_DIR_INPUT = 0,
    GPIO_DIR_OUTPUT
} Gpio_DirType;

/**
 * @brief Logic level of a GPIO pin.
 */
typedef uint8 Gpio_LevelType;

#define GPIO_LEVEL_LOW   ((Gpio_LevelType)0u)
#define GPIO_LEVEL_HIGH  ((Gpio_LevelType)1u)

/**
 * @brief Internal resistor configuration for input pins.
 */
typedef enum
{
    GPIO_RES_DISABLED = 0,
    GPIO_RES_PULLUP,
    GPIO_RES_PULLDOWN
} Gpio_InternalResistorType;

/*====================================================================
 *                        API FUNCTION PROTOTYPES
 *===================================================================*/

/**
 * @brief Initialize a full GPIO port clock and basic config.
 *
 * This function:
 *   - Enables the clock for the given port.
 *   - Waits until the port is ready.
 *
 * It does NOT set direction of individual pins; use the other APIs.
 */
void GPIO_InitPort(Gpio_PortType port);

/**
 * @brief Configure a single pin as output.
 *
 * @param port   Logical port ID (PORTA_ID..PORTF_ID).
 * @param pin    Pin ID (PIN0_ID..PIN7_ID).
 *
 * Behavior:
 *   - Enables clock for the port (if not already).
 *   - Configures the pin as a digital output.
 */
void GPIO_ConfigPinAsOutput(Gpio_PortType port, Gpio_PinType pin);

/**
 * @brief Configure a single pin as input with optional internal resistor.
 *
 * @param port   Logical port ID.
 * @param pin    Pin ID.
 * @param res    Internal resistor configuration
 *               (GPIO_RES_DISABLED / GPIO_RES_PULLUP / GPIO_RES_PULLDOWN).
 */
void GPIO_ConfigPinAsInput(Gpio_PortType port,
                           Gpio_PinType pin,
                           Gpio_InternalResistorType res);

/**
 * @brief Write a logic level to a pin.
 *
 * @param port   Logical port ID.
 * @param pin    Pin ID.
 * @param level  GPIO_LEVEL_LOW or GPIO_LEVEL_HIGH.
 */
void GPIO_WritePin(Gpio_PortType port,
                   Gpio_PinType pin,
                   Gpio_LevelType level);

/**
 * @brief Read a logic level from a pin.
 *
 * @param port   Logical port ID.
 * @param pin    Pin ID.
 *
 * @return GPIO_LEVEL_LOW or GPIO_LEVEL_HIGH.
 */
Gpio_LevelType GPIO_ReadPin(Gpio_PortType port,
                            Gpio_PinType pin);

/**
 * @brief Toggle the current logic level of a pin.
 *
 * @param port   Logical port ID.
 * @param pin    Pin ID.
 */
void GPIO_TogglePin(Gpio_PortType port,
                    Gpio_PinType pin);

#endif /* MCAL_GPIO_H_ */
