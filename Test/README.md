# Test Folder - Door Lock System Tests

## 🎯 What's Here
Unit and integration tests using **YOUR ACTUAL DRIVERS** from Control_ECU and HMI_ECU.

## ⚡ Quick Start

1. Open `Test/main.c`
2. **Uncomment ONE test:**
   ```c
   // #define TEST_MOTOR_SIMPLE     // Motor rotation only
   // #define TEST_BUZZER_SIMPLE    // Buzzer beeps only
   #define TEST_MOTOR_BUZZER       // Door simulation ⭐
   // #define TEST_UART             // UART communication
   // #define TEST_EEPROM           // Password storage
   // #define TEST_TIMER            // Delay validation
   // #define TEST_KEYPAD_LCD       // Keypad input on LCD
   ```
3. Build in IAR (F7)
4. Flash to TM4C123GH6PM (Ctrl+D)
5. Watch hardware!


## 📋 Available Tests

### Control_ECU Tests (Board #1)

| Test | File | What it does | Hardware |
|------|------|--------------|----------|
| Motor Simple | `test_motor_simple.h` | Rotate right 3s, left 3s, repeat | Motor + H-Bridge |
| Buzzer Simple | `test_buzzer_simple.h` | Long beep + 3 short beeps | Buzzer |
| **Motor+Buzzer** ⭐ | `test_motor_buzzer.h` | **Door open/close simulation** | Motor + Buzzer |
| Timer | `test_timer.h` | Validate DelayMs() with LEDs | Onboard RGB LEDs |
| UART | `test_uart.h` | Send test messages | USB-UART cable |
| EEPROM | `test_eeprom.h` | Save/read password | UART for output |

### HMI_ECU Tests (Board #2)

| Test | File | What it does | Hardware |
|------|------|--------------|----------|
| Keypad+LCD | `test_keypad_lcd.h` | Press key → shows on LCD | 4x4 Keypad + LCD |

---

## 🔧 IAR Project Setup

**IMPORTANT:** Your IAR project needs the source files from parent directories.

### Add Include Paths:
1. Right-click project → Options
2. C/C++ Compiler → Preprocessor → Additional include directories
3. Add:
   ```
   $PROJ_DIR$\..\Control_ECU\MCAL
   $PROJ_DIR$\..\Control_ECU\HAL
   $PROJ_DIR$\..\HMI_ECU\MCAL
   $PROJ_DIR$\..\HMI_ECU\HAL
   ```

### Add Source Files:
Right-click project → Add → Add Files:
- From `Control_ECU/MCAL/`: uart.c, timer.c, dio.c, eeprom.c
- From `Control_ECU/HAL/`: motor.c, buzzer.c
- From `HMI_ECU/MCAL/`: uart.c, timer.c, dio.c, adc.c (for HMI tests)
- From `HMI_ECU/HAL/`: keypad.c, lcd.c, leds.c (for HMI tests)

---

## 🎬 Test Details

### TEST_MOTOR_BUZZER (Recommended First Test)
Simulates full door operation cycle:
```
Beep → Motor opens (5s) → Success beep
Door stays open (3s)
Beep → Motor closes (5s) → Success beep
Wait (5s) → Repeat
```
**Perfect for demo!**

### TEST_UART
Connect USB-UART cable:
- TM4C PB1 (TX) → USB RX
- TM4C PB0 (RX) → USB TX
- GND → GND

Open terminal (9600 baud):
```
UART Test Started
====================
Test 00
Test 01
Test 02
...
```

### TEST_EEPROM
Saves password "12345" and timeout "30" to EEPROM, then reads back.
Results printed on UART (connect USB-UART cable).

### TEST_KEYPAD_LCD
Press any key on 4x4 keypad, see it displayed on LCD.
Works with 0-9, *, #.

---

## 🔍 Drivers Used

All tests use YOUR actual application drivers:

**Timer Functions:**
- `Timer_Init()` - Initialize TIMER1
- `DelayMs(uint32_t ms)` - Accurate delays

**Motor Functions:**
- `Motor_Init()`, `Motor_Right()`, `Motor_Left()`, `Motor_Stop()`

**Buzzer Functions:**
- `Buzzer_Init()`, `Buzzer_On()`, `Buzzer_Off()`

**UART Functions:**
- `UART_init()` - 9600 baud on UART1
- `UART_sendByte(uint8_t)`, `UART_sendString(const char*)`
- `UART_receiveByte()`

**EEPROM Functions:**
- `EEPROM_Init()`, `EEPROM_SavePassword()`, `EEPROM_GetPassword()`
- `EEPROM_SaveTimeout()`, `EEPROM_GetTimeout()`

**Keypad Functions:**
- `Keypad_Init()`, `Keypad_GetKey()` - Returns '0'-'9', '*', '#'

**LCD Functions:**
- `LCD_Init()`, `LCD_DisplayString()`, `LCD_DisplayChar()`
- `LCD_GoToRowColumn()`, `LCD_SendCommand(LCD_CLEAR)`

---

## ⚠️ Troubleshooting

**"Cannot open source file uart.c"**
→ Add `../Control_ECU/MCAL/uart.c` to IAR project

**"Undefined symbol Motor_Init"**
→ Add `../Control_ECU/HAL/motor.c` to IAR project

**Motor doesn't rotate**
→ Check H-Bridge connections and external power

**UART no output**
→ Verify 9600 baud, check PB0/PB1 connections

---

## 📚 Test Files Location

```
Test/
├── main.c                          ← Select test here
├── tests/                          ← Test implementations
│   ├── test_motor_simple.h
│   ├── test_buzzer_simple.h
│   ├── test_motor_buzzer.h        ⭐ Start here!
│   ├── test_timer.h
│   ├── test_uart.h
│   ├── test_eeprom.h
│   └── test_keypad_lcd.h
└── README.md                       ← You are here
```

Each test is self-contained with its own `main()` function.

---


## 🚀 Next Steps

1. Start with `TEST_MOTOR_BUZZER` - most impressive!
2. Try `TEST_UART` to see debug messages
3. Test `TEST_KEYPAD_LCD` on HMI board
4. Create your own integration tests

Good luck with your door lock system! 🔓
