# Test Suite Summary - What I Created

## ✅ Created Test Files (Using YOUR ACTUAL Drivers)

All tests now reference the **real drivers** from `../Control_ECU/` and `../HMI_ECU/` folders.

### Unit Tests (Test/tests/)

1. **test_motor_simple.h**
   - Tests: Motor_Init(), Motor_Right(), Motor_Left(), Motor_Stop()
   - Behavior: Rotate right 3s → stop → rotate left 3s → repeat
   - Drivers: `../Control_ECU/HAL/motor.c`, `../Control_ECU/MCAL/timer.c`

2. **test_buzzer_simple.h**
   - Tests: Buzzer_Init(), Buzzer_On(), Buzzer_Off()
   - Behavior: Long beep (1s) → 3 short beeps (200ms)
   - Drivers: `../Control_ECU/HAL/buzzer.c`, `../Control_ECU/MCAL/timer.c`

3. **test_motor_buzzer.h** ⭐
   - Tests: Full door operation simulation
   - Behavior: Warning beep → open door 5s → success beep → wait 3s → warning beep → close door 5s → success beep
   - Drivers: motor.c, buzzer.c, timer.c
   - **This is the best demo test!**

4. **test_timer.h**
   - Tests: Timer_Init(), DelayMs()
   - Behavior: Blinks RGB LEDs at different intervals (100ms, 500ms, 1000ms)
   - Drivers: `../Control_ECU/MCAL/timer.c`, `../Control_ECU/MCAL/dio.c`

5. **test_uart.h**
   - Tests: UART_init(), UART_sendByte(), UART_sendString()
   - Behavior: Sends "Test 00" through "Test 99" every second on UART
   - Drivers: `../Control_ECU/MCAL/uart.c`, `../Control_ECU/MCAL/timer.c`
   - **Connect USB-UART cable to see output**

6. **test_eeprom.h**
   - Tests: EEPROM_Init(), EEPROM_SavePassword(), EEPROM_GetPassword(), EEPROM_SaveTimeout(), EEPROM_GetTimeout()
   - Behavior: Saves/reads password "12345" and timeout value, outputs results on UART
   - Drivers: `../Control_ECU/MCAL/eeprom.c`, `../Control_ECU/MCAL/uart.c`

7. **test_keypad_lcd.h**
   - Tests: Keypad_Init(), Keypad_GetKey(), LCD_Init(), LCD_DisplayChar(), LCD_DisplayString()
   - Behavior: Press keypad button → displays on LCD screen
   - Drivers: `../HMI_ECU/HAL/keypad.c`, `../HMI_ECU/HAL/lcd.c`, `../HMI_ECU/MCAL/timer.c`

---

## 📝 Updated Files

### Test/main.c
- Simplified test selection with #define switches
- Properly includes tests from `tests/` subdirectory
- Each test has its own main() function
- Currently set to `TEST_MOTOR_BUZZER` by default

### Test/README.md
- Complete usage guide
- Hardware setup instructions
- IAR project configuration steps
- Troubleshooting section
- Driver function reference

---

## 🔧 How to Build (IAR Embedded Workbench)

### Step 1: Add Include Paths
Project Options → C/C++ Compiler → Preprocessor → Additional include directories:
```
$PROJ_DIR$\..\Control_ECU\MCAL
$PROJ_DIR$\..\Control_ECU\HAL
$PROJ_DIR$\..\HMI_ECU\MCAL
$PROJ_DIR$\..\HMI_ECU\HAL
```

### Step 2: Add Source Files
Right-click project → Add → Add Files:

**For Control_ECU tests:**
- `../Control_ECU/MCAL/uart.c`
- `../Control_ECU/MCAL/timer.c`
- `../Control_ECU/MCAL/dio.c`
- `../Control_ECU/MCAL/eeprom.c`
- `../Control_ECU/HAL/motor.c`
- `../Control_ECU/HAL/buzzer.c`

**For HMI_ECU tests:**
- `../HMI_ECU/MCAL/uart.c`
- `../HMI_ECU/MCAL/timer.c`
- `../HMI_ECU/MCAL/dio.c`
- `../HMI_ECU/HAL/keypad.c`
- `../HMI_ECU/HAL/lcd.c`
- `../HMI_ECU/HAL/leds.c`

### Step 3: Select Test
Edit `Test/main.c`, uncomment ONE test:
```c
#define TEST_MOTOR_BUZZER  // ← This one is active
```

### Step 4: Build & Flash
- Press F7 to build
- Press Ctrl+D to flash to TM4C123GH6PM
- Watch hardware!

---

## 🎯 Key Improvements

### ✅ Fixed Issues:
1. **Now uses ACTUAL application drivers** instead of old copies
   - Real function names: `UART_init()`, `UART_sendByte()`, `DelayMs()`
   - Not the wrong names: `UART_Init()`, `UART_SendChar()`, etc.

2. **Proper file paths** 
   - Tests include from `../Control_ECU/MCAL/uart.h` (parent directory)
   - Not from `Control_ECU/uart1.h` (wrong copy in Test folder)

3. **Clean test selection**
   - Simple #define switches in main.c
   - No complex include logic
   - One test at a time

4. **Self-contained tests**
   - Each test has its own main() function
   - No external dependencies
   - Ready to build and run

---

## 🚀 Quick Start

**Recommended first test:**
```c
// In Test/main.c line 16:
#define TEST_MOTOR_BUZZER
```

This test demonstrates:
- Motor control (opens/closes door)
- Buzzer alerts (warning + success beeps)
- Timer delays (precise timing)
- Full integration

**Perfect for showing your instructor!** 🎓

---

## 📊 Driver Functions Used

These are the REAL functions from your application:

### Timer (Control_ECU/MCAL/timer.c)
```c
void Timer_Init(void);          // Initialize TIMER1
void DelayMs(uint32_t ms);      // Accurate millisecond delays
```

### Motor (Control_ECU/HAL/motor.c)
```c
void Motor_Init(void);          // Initialize motor GPIO
void Motor_Right(void);         // Rotate clockwise (open door)
void Motor_Left(void);          // Rotate counter-clockwise (close door)
void Motor_Stop(void);          // Stop motor
```

### Buzzer (Control_ECU/HAL/buzzer.c)
```c
void Buzzer_Init(void);         // Initialize buzzer GPIO
void Buzzer_On(void);           // Turn buzzer on
void Buzzer_Off(void);          // Turn buzzer off
```

### UART (Control_ECU/MCAL/uart.c)
```c
void UART_init(void);           // Initialize UART1, 9600 baud
void UART_sendByte(uint8_t);    // Send one byte
uint8_t UART_receiveByte(void); // Receive one byte
void UART_sendString(const char*); // Send string
```

### EEPROM (Control_ECU/MCAL/eeprom.c)
```c
void EEPROM_Init(void);
void EEPROM_SavePassword(uint8_t *password);
void EEPROM_GetPassword(uint8_t *password);
void EEPROM_SaveTimeout(uint8_t timeout);
uint8_t EEPROM_GetTimeout(void);
```

### Keypad (HMI_ECU/HAL/keypad.c)
```c
void Keypad_Init(void);
char Keypad_GetKey(void);       // Returns '0'-'9', '*', '#', or 0
```

### LCD (HMI_ECU/HAL/lcd.c)
```c
void LCD_Init(void);
void LCD_DisplayChar(char);
void LCD_DisplayString(const char*);
void LCD_GoToRowColumn(uint8_t row, uint8_t col);
void LCD_SendCommand(uint8_t);  // e.g., LCD_CLEAR
```

---

## 📂 File Structure

```
Test/
├── main.c                      ← Test selector (edit this)
├── systick.c/h                 ← System timing
├── tm4c123gh6pm.h              ← Register definitions
├── tests/                      ← NEW: Your test files
│   ├── test_motor_simple.h     ← Motor rotation
│   ├── test_buzzer_simple.h    ← Buzzer beeps
│   ├── test_motor_buzzer.h     ← Door simulation ⭐
│   ├── test_timer.h            ← Delay validation
│   ├── test_uart.h             ← UART communication
│   ├── test_eeprom.h           ← Password storage
│   └── test_keypad_lcd.h       ← Keypad + LCD
├── README.md                   ← Usage guide
└── TESTS_CREATED.md            ← This file

Uses drivers from:
../Control_ECU/MCAL/            ← Real UART, Timer, DIO, EEPROM
../Control_ECU/HAL/             ← Real Motor, Buzzer
../HMI_ECU/MCAL/                ← Real UART, Timer, DIO
../HMI_ECU/HAL/                 ← Real Keypad, LCD, LEDs
```

---

## ✅ What's Working Now

- ✅ Tests use ACTUAL application drivers
- ✅ Correct function names (UART_init, not UART_Init)
- ✅ Correct file paths (../Control_ECU/MCAL/uart.c)
- ✅ Simple test selection in main.c
- ✅ Complete documentation
- ✅ Ready to build in IAR

---

## 🎓 For Your Instructor

Show them `test_motor_buzzer.h` running on hardware:
1. Buzzer beeps (warning)
2. Motor opens door (5 seconds)
3. Buzzer beeps (success)
4. Door stays open (3 seconds)
5. Buzzer beeps (warning)
6. Motor closes door (5 seconds)
7. Buzzer beeps (success)
8. Repeats

This demonstrates:
- Hardware interface (GPIO)
- Timer accuracy (DelayMs)
- Integration (motor + buzzer + timer)
- Real-world application (door lock)

Good luck with your project! 🚀
