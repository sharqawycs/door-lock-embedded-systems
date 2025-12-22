# Door Lock Embedded System

A dual-microcontroller door lock system with HMI interface and central control. The system consists of two TM4C123GH6PM boards communicating via UART to manage secure door access.

## System Overview

**Control ECU (Board 1):**
- Manages motor control for door lock mechanism
- Stores passwords in EEPROM
- Controls buzzer feedback
- Processes commands from HMI ECU via UART
- Handles password verification and storage

**HMI ECU (Board 2):**
- User interface with 4x4 keypad for input
- 16x2 LCD display for feedback
- LED indicators (Red, Green)
- Password entry and verification
- Door operation request interface
- ADC for future sensor integration

**Communication:**
- UART1 at 9600 baud between Control ECU and HMI ECU
- Command-based protocol for hardware operations

## Project Structure

```
Control_ECU/
├── APP/                    # Application layer
│   ├── cmd_handler.c/h    # UART command processing
│   ├── storage.c/h        # EEPROM storage management
│   └── main.c             # Entry point
├── HAL/                    # Hardware Abstraction Layer
│   ├── motor.c/h          # Door motor control
│   └── buzzer.c/h         # Buzzer feedback
└── MCAL/                   # Microcontroller Abstraction Layer
    ├── uart.c/h           # UART communication
    ├── timer.c/h          # Timer and delays
    ├── dio.c/h            # Digital I/O
    ├── eeprom.c/h         # EEPROM access
    └── systick.c/h        # System tick timer

HMI_ECU/
├── APP/                    # Application layer
│   ├── main.c             # Entry point
│   ├── password.c/h       # Password handling
│   ├── ui.c/h             # User interface logic
│   └── door_operations.c/h # Door operation sequences
├── HAL/                    # Hardware Abstraction Layer
│   ├── keypad.c/h         # 4x4 keypad driver
│   ├── lcd.c/h            # 16x2 LCD display
│   ├── i2c_lcd.c/h        # I2C LCD interface
│   ├── leds.c/h           # LED indicators
│   └── adc.c/h            # ADC input
└── MCAL/                   # Microcontroller Abstraction Layer
    ├── uart.c/h           # UART communication
    ├── timer.c/h          # Timer and delays
    ├── dio.c/h            # Digital I/O
    ├── adc.c/h            # ADC control
    └── systick.c/h        # System tick timer

Test/
├── main.c                 # Test selector
├── tests/                 # Individual test implementations
│   ├── test_motor_simple.h      # Motor rotation test
│   ├── test_buzzer_simple.h     # Buzzer beep test
│   ├── test_motor_buzzer.h      # Door simulation
│   ├── test_timer.h             # Timer validation
│   ├── test_uart.h              # UART communication test
│   ├── test_eeprom.h            # EEPROM read/write test
│   └── test_keypad_lcd.h        # Keypad + LCD test
└── README.md              # Test documentation

old_project/               # Legacy project files (reference only)
```

## Hardware Requirements

### Control ECU Board
- TM4C123GH6PM microcontroller
- DC motor with H-Bridge driver
- Buzzer (active or passive)
- EEPROM for password storage
- UART connection to HMI ECU

### HMI ECU Board
- TM4C123GH6PM microcontroller
- 4x4 membrane keypad
- 16x2 LCD display (I2C or parallel)
- 2x LED indicators (Red, Green)
- UART connection to Control ECU
- Optional: Push buttons, ADC sensors

### Communication
- 3-wire UART (TX, RX, GND) between boards
- Baud rate: 9600

## Building and Flashing

### Build Requirements
- IAR Embedded Workbench (for TM4C123GH6PM)
- TM4C123GH6PM development board
- Standard ARM toolchain

### Build Steps
1. Open `Control_ECU.ewp` for control board build
2. Open `HMI_ECU.ewp` for HMI board build
3. Build solution (F7)
4. Flash to board (Ctrl+D)

### IAR Project Configuration
- Both projects require include paths for MCAL and HAL layers
- Source files must be added from respective MCAL and HAL directories
- Debug and Release build configurations available

## Testing

The project includes comprehensive unit and integration tests in the `Test/` directory.

### Running Tests
1. Open `Test/Test.ewp` in IAR
2. Select desired test in `Test/main.c` by uncommenting the test define
3. Build (F7) and flash (Ctrl+D)
4. Observe hardware behavior or UART output

### Available Tests

**Control ECU Tests:**
- `TEST_MOTOR_SIMPLE`: Motor rotation validation (3s right, 3s left)
- `TEST_BUZZER_SIMPLE`: Buzzer beep sequence (1 long + 3 short)
- `TEST_MOTOR_BUZZER`: Full door open/close cycle simulation
- `TEST_TIMER`: Timer and delay validation with LED feedback
- `TEST_UART`: UART communication at 9600 baud
- `TEST_EEPROM`: EEPROM save/read operations for password and timeout

**HMI ECU Tests:**
- `TEST_KEYPAD_LCD`: Keypad input display on LCD (0-9, *, #)

### UART Test Output
```
UART Test Started
====================
Test 00
Test 01
Test 02
...
```

### UART Connection (for UART tests)
- TM4C PB1 (TX) → USB UART RX
- TM4C PB0 (RX) → USB UART TX
- GND → GND
- Terminal: 9600 baud, 8 data bits, 1 stop bit, no parity

## Core APIs

### Timer Functions (MCAL)
- `Timer_Init()` - Initialize TIMER1
- `DelayMs(uint32_t ms)` - Millisecond delays

### Motor Functions (HAL)
- `Motor_Init()` - Initialize motor control
- `Motor_Right()` - Rotate motor clockwise (unlock)
- `Motor_Left()` - Rotate motor counter-clockwise (lock)
- `Motor_Stop()` - Stop motor rotation

### Buzzer Functions (HAL)
- `Buzzer_Init()` - Initialize buzzer
- `Buzzer_On()` - Sound buzzer
- `Buzzer_Off()` - Stop buzzer

### UART Functions (MCAL)
- `UART_init()` - Initialize UART1 at 9600 baud
- `UART_sendByte(uint8_t)` - Send single byte
- `UART_sendString(const char*)` - Send string
- `UART_receiveByte()` - Receive single byte (blocking)

### EEPROM Functions (MCAL)
- `EEPROM_Init()` - Initialize EEPROM
- `EEPROM_SavePassword(const char*)` - Store password
- `EEPROM_GetPassword(char*)` - Retrieve password
- `EEPROM_SaveTimeout(uint16_t)` - Store timeout value
- `EEPROM_GetTimeout()` - Retrieve timeout value

### Keypad Functions (HAL)
- `Keypad_Init()` - Initialize 4x4 keypad
- `Keypad_GetKey()` - Get pressed key ('0'-'9', '*', '#', or 0 if none)

### LCD Functions (HAL)
- `LCD_Init()` - Initialize LCD display
- `LCD_DisplayString(const char*)` - Display string
- `LCD_DisplayChar(char)` - Display single character
- `LCD_GoToRowColumn(uint8_t row, uint8_t col)` - Set cursor position
- `LCD_SendCommand(LCD_CLEAR)` - Clear display or other commands
- `lcd_clear()` - Clear entire display
- `lcd_init()` - Alternative initialization

### LED Functions (HAL)
- `init_leds()` - Initialize LED pins
- `led_green_flash(uint8_t times)` - Flash green LED
- `led_red_flash(uint8_t times)` - Flash red LED

### ADC Functions (MCAL)
- `ADC_Init()` - Initialize analog-to-digital converter
- ADC input for sensor integration

## Command Protocol

The Control ECU processes commands from HMI ECU. Key system commands:
- `SYS_CHECK_PASSWORD_EXISTS` - Query if password is set
- `SYS_SAVE_PASSWORD` - Store new password
- `SYS_RESP_SUCCESS` - Success response

## System Features

### Password Management
- Passwords stored in EEPROM (persistent)
- First-time setup on HMI ECU
- Password change functionality
- Configurable password length

### Door Control
- Motor-controlled lock mechanism
- Unlock on correct password entry
- Automatic re-lock with timeout
- Configurable auto-lock timeout (stored in EEPROM)
- Buzzer feedback for operations

### User Interface
- LCD status display
- Keypad password entry
- LED indicators (success/failure)
- Visual feedback for door state

### UART Communication
- Asynchronous command processing
- 9600 baud communication
- Dual-board coordination
- Debug message capability

## Development Notes

### Code Organization
- MCAL layer: Low-level hardware drivers
- HAL layer: Hardware abstraction and intermediate operations
- APP layer: Application logic and user interface
- CORE layer: Core startup and configuration

### Testing Approach
- Unit tests for each hardware component
- Integration tests for complete system
- Individual test headers for easy isolation
- Real hardware testing with actual drivers

### Future Enhancements
- ADC sensor integration for door detection
- Network connectivity for remote access
- Advanced encryption for communication
- Multiple user support
- Activity logging



