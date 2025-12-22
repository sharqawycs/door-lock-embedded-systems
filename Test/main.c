/*****************************************************************************
 * File: main.c
 * Description: Test selector for embedded system peripherals
 * 
 * Instructions:
 * 1. Uncomment ONE #define below to select which test to run
 * 2. Build project in IAR
 * 3. Flash to TM4C123GH6PM
 *****************************************************************************/

/* ==== SELECT ONE TEST (Uncomment ONE line) ==== */

/* Control_ECU Tests */
// #define TEST_MOTOR // done
// #define TEST_BUZZER // done
// #define TEST_MOTOR_BUZZER
// #define TEST_QUICK_DEMO
// #define TEST_ALL_CONTROL // done
// #define TEST_EEPROM // done
// #define TEST_UART
// #define TEST_DUAL_UART   // UART1 <-> UART2 on same board
// #define TEST_UART_LED    // UART test with LED indicators
// #define TEST_SIMPLE_UART // Simple UART0 output test
#define TEST_DUAL_UART_PRINT // UART1 <-> UART2 with printf output
// #define TEST_UART_LOOPBACK   // UART1 loopback (PB0 <-> PB1)

/* HMI_ECU Tests */
// #define TEST_KEYPAD // done
// #define TEST_KEYPAD_DEBUG // done
// #define TEST_LCD // done
// #define TEST_LCD_SIMPLE // done
// #define TEST_LCD_HARDWARE // done
// #define TEST_LCD_SCAN // done
// #define TEST_KEYPAD_LCD // done
// #define TEST_POTENTIOMETER // done 
// #define TEST_ALL_HMI // done


/* Include selected test file */
#ifdef TEST_MOTOR
    #include "Control_ECU/motorTest.h"
#endif

#ifdef TEST_BUZZER
    #include "Control_ECU/buzzerTest.h"
#endif

#ifdef TEST_MOTOR_BUZZER
    #include "Control_ECU/UART&motor&buzzerTest.h"
#endif

#ifdef TEST_QUICK_DEMO
    #include "Control_ECU/QuickTest.h"
#endif

#ifdef TEST_ALL_CONTROL
    #include "Control_ECU/AllTests.h"
#endif

#ifdef TEST_EEPROM
    #include "Control_ECU/eepromTest.h"
#endif

#ifdef TEST_UART
    #include "Control_ECU/UartTest.h"
#endif

#ifdef TEST_DUAL_UART
    #include "Control_ECU/DualUartTest.h"
#endif

#ifdef TEST_UART_LOOPBACK
    #include "Control_ECU/UartLoopbackTest.h"
#endif

#ifdef TEST_UART_LED
    #include "Control_ECU/UartLedTest.h"
#endif

#ifdef TEST_SIMPLE_UART
    #include "Control_ECU/SimpleUartTest.h"
#endif

#ifdef TEST_DUAL_UART_PRINT
    #include "Control_ECU/DualUartPrintTest.h"
#endif

#ifdef TEST_KEYPAD
    #include "HMI_ECU/KeypadTest.h"
#endif

#ifdef TEST_KEYPAD_DEBUG
    #include "HMI_ECU/KeypadTest_Debug.h"
#endif

#ifdef TEST_KEYPAD_LED
    #include "HMI_ECU/KeypadTest_LED.h"
#endif

#ifdef TEST_LCD
    #include "HMI_ECU/LcdTest.h"
#endif

#ifdef TEST_LCD_SIMPLE
    #include "HMI_ECU/LcdTest_Simple.h"
#endif

#ifdef TEST_LCD_HARDWARE
    #include "HMI_ECU/LcdTest_Hardware.h"
#endif

#ifdef TEST_LCD_SCAN
    #include "HMI_ECU/LcdTest_Scan.h"
#endif

#ifdef TEST_KEYPAD_LCD
    #include "HMI_ECU/Keypad&LcdTest.h"
#endif

#ifdef TEST_POTENTIOMETER
    #include "HMI_ECU/PotentiometerTest.h"
#endif

#ifdef TEST_ALL_HMI
    #include "HMI_ECU/HMI_AllTests.h"
#endif

/* main() is defined in the included test file above */