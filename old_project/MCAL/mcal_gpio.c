/**
 * @file    mcal_gpio.c
 * @brief   MCAL - GPIO driver implementation for TM4C123.
 *
 * This module wraps TivaWare GPIO functions and exposes a small set of
 * APIs used by the HAL layer (LCD, keypad, buzzer, motor, etc.).
 *
 * Layer: MCAL
 */

#include "mcal_gpio.h"

/*====================================================================
 *                           TivaWare INCLUDES
 *===================================================================*/

#include <stdbool.h>
#include <stdint.h>

#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#define uint32_t uint32
#define uint16_t uint16
#define uint8_t uint8
#define uint64_t uint64
#include "std_types.h"

/*====================================================================
 *                       LOCAL DATA & CONFIGURATION
 *===================================================================*/

/*
 * Mapping from logical port ID (PORTA_ID..PORTF_ID) to:
 *  - GPIO base address
 *  - SysCtl peripheral ID
 */

static const uint32_t Gpio_PortBase[NUM_GPIO_PORTS] =
{
    GPIO_PORTA_BASE,  /* PORTA_ID */
    GPIO_PORTB_BASE,  /* PORTB_ID */
    GPIO_PORTC_BASE,  /* PORTC_ID */
    GPIO_PORTD_BASE,  /* PORTD_ID */
    GPIO_PORTE_BASE,  /* PORTE_ID */
    GPIO_PORTF_BASE   /* PORTF_ID */
};

static const uint32_t Gpio_PortPeriph[NUM_GPIO_PORTS] =
{
    SYSCTL_PERIPH_GPIOA,   /* PORTA_ID */
    SYSCTL_PERIPH_GPIOB,   /* PORTB_ID */
    SYSCTL_PERIPH_GPIOC,   /* PORTC_ID */
    SYSCTL_PERIPH_GPIOD,   /* PORTD_ID */
    SYSCTL_PERIPH_GPIOE,   /* PORTE_ID */
    SYSCTL_PERIPH_GPIOF    /* PORTF_ID */
};

/*====================================================================
 *                        LOCAL HELPER FUNCTIONS
 *===================================================================*/

/**
 * @brief Get pin mask (bit) from pin ID.
 */
static uint8_t Gpio_GetPinMask(Gpio_PinType pin)
{
    return (uint8_t)(1u << (uint8_t)pin);
}

/**
 * @brief Enable clock for a given port and wait until ready.
 */
static void Gpio_EnablePortClock(Gpio_PortType port)
{
    if (port >= NUM_GPIO_PORTS)
    {
        return;
    }

    SysCtlPeripheralEnable(Gpio_PortPeriph[port]);
    while (!SysCtlPeripheralReady(Gpio_PortPeriph[port]))
    {
        /* wait until ready */
    }
}

/**
 * @brief Unlock special pins if needed (PD7, PF0).
 *
 * TM4C123 has some locked pins; if you plan to use them as GPIO,
 * they must be unlocked. This function handles that generically.
 */
static void Gpio_UnlockPinsIfNeeded(Gpio_PortType port, uint8_t pinMask)
{
    uint32_t base = Gpio_PortBase[port];

    /*
     * PD7 and PF0 are locked by default on TM4C123.
     * Check if we are configuring one of those pins and unlock.
     */
    if ((port == PORTD_ID && (pinMask & GPIO_PIN_7)) ||
        (port == PORTF_ID && (pinMask & GPIO_PIN_0)))
    {
        HWREG(base + GPIO_O_LOCK) = GPIO_LOCK_KEY;
        HWREG(base + GPIO_O_CR) |= pinMask;
        HWREG(base + GPIO_O_LOCK) = 0;
    }
}

/*====================================================================
 *                        PUBLIC API IMPLEMENTATION
 *===================================================================*/

void GPIO_InitPort(Gpio_PortType port)
{
    /* Just enable clock & wait. Direction is handled per pin. */
    Gpio_EnablePortClock(port);
}

void GPIO_ConfigPinAsOutput(Gpio_PortType port, Gpio_PinType pin)
{
    if (port >= NUM_GPIO_PORTS)
    {
        return;
    }

    uint32_t base    = Gpio_PortBase[port];
    uint8_t  pinMask = Gpio_GetPinMask(pin);

    /* Enable clock first */
    Gpio_EnablePortClock(port);

    /* Unlock if necessary (PF0 / PD7) */
    Gpio_UnlockPinsIfNeeded(port, pinMask);

    /* Configure as digital output */
    GPIOPinTypeGPIOOutput(base, pinMask);
}

void GPIO_ConfigPinAsInput(Gpio_PortType port,
                           Gpio_PinType pin,
                           Gpio_InternalResistorType res)
{
    if (port >= NUM_GPIO_PORTS)
    {
        return;
    }

    uint32_t base    = Gpio_PortBase[port];
    uint8_t  pinMask = Gpio_GetPinMask(pin);

    /* Enable clock first */
    Gpio_EnablePortClock(port);

    /* Unlock if necessary (PF0 / PD7) */
    Gpio_UnlockPinsIfNeeded(port, pinMask);

    /* Configure as digital input */
    GPIOPinTypeGPIOInput(base, pinMask);

    /* Configure internal resistor / pad settings.
     * Drive strength: 2mA is enough for input. Adjust if needed.
     */
    switch (res)
    {
    case GPIO_RES_PULLUP:
        GPIOPadConfigSet(base, pinMask, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
        break;

    case GPIO_RES_PULLDOWN:
        GPIOPadConfigSet(base, pinMask, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPD);
        break;

    case GPIO_RES_DISABLED:
    default:
        GPIOPadConfigSet(base, pinMask, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD);
        break;
    }
}

void GPIO_WritePin(Gpio_PortType port,
                   Gpio_PinType pin,
                   Gpio_LevelType level)
{
    if (port >= NUM_GPIO_PORTS)
    {
        return;
    }

    uint32_t base    = Gpio_PortBase[port];
    uint8_t  pinMask = Gpio_GetPinMask(pin);

    if (level == GPIO_LEVEL_HIGH)
    {
        GPIOPinWrite(base, pinMask, pinMask);
    }
    else
    {
        GPIOPinWrite(base, pinMask, 0u);
    }
}

Gpio_LevelType GPIO_ReadPin(Gpio_PortType port,
                            Gpio_PinType pin)
{
    if (port >= NUM_GPIO_PORTS)
    {
        return GPIO_LEVEL_LOW;
    }

    uint32_t base    = Gpio_PortBase[port];
    uint8_t  pinMask = Gpio_GetPinMask(pin);

    uint8_t value = (uint8_t)GPIOPinRead(base, pinMask);

    return (value ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
}

void GPIO_TogglePin(Gpio_PortType port,
                    Gpio_PinType pin)
{
    if (port >= NUM_GPIO_PORTS)
    {
        return;
    }

    uint32_t base    = Gpio_PortBase[port];
    uint8_t  pinMask = Gpio_GetPinMask(pin);

    uint8_t current = (uint8_t)GPIOPinRead(base, pinMask);

    if (current)
    {
        GPIOPinWrite(base, pinMask, 0u);
    }
    else
    {
        GPIOPinWrite(base, pinMask, pinMask);
    }
}
