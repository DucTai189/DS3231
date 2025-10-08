# DS3231 Real-Time Clock with STM32H755 Dual-Core

A comprehensive embedded project implementing DS3231 Real-Time Clock (RTC) functionality with OLED SSD1306 display using STM32H755 dual-core microcontroller.

## 📋 Project Overview

This project demonstrates interfacing the DS3231 precision RTC module with an STM32H755 dual-core microcontroller and displaying time information on an SSD1306 OLED display. The implementation utilizes both Cortex-M7 and Cortex-M4 cores of the STM32H755.

## 🚀 Features

- **DS3231 RTC Integration**: High-precision real-time clock with temperature compensation
- **OLED Display**: SSD1306 128x32 OLED for time visualization
- **Dual-Core Architecture**: Utilizes STM32H755's Cortex-M7 and Cortex-M4 cores
- **I2C Communication**: Reliable communication with both DS3231 and OLED
- **BCD Conversion**: Binary Coded Decimal handling for RTC data
- **Time Management**: Set and get time functionality

## 🛠 Hardware Requirements

- **STM32H755ZI-T6 Nucleo Board** (or compatible STM32H755 development board)
- **DS3231 RTC Module** with I2C interface
- **SSD1306 OLED Display** (128x32 pixels, I2C interface)
- **Connecting Wires** and breadboard
- **Power Supply** (typically 3.3V from Nucleo board)

## 🔌 Hardware Connections

### DS3231 RTC Module
| DS3231 Pin | STM32H755 Pin | Function |
|------------|---------------|----------|
| VCC        | 3.3V          | Power    |
| GND        | GND           | Ground   |
| SDA        | PB11 (I2C2_SDA) | I2C Data |
| SCL        | PB10 (I2C2_SCL) | I2C Clock |

### SSD1306 OLED Display
| OLED Pin   | STM32H755 Pin | Function |
|------------|---------------|----------|
| VCC        | 3.3V          | Power    |
| GND        | GND           | Ground   |
| SDA        | PB11 (I2C2_SDA) | I2C Data |
| SCL        | PB10 (I2C2_SCL) | I2C Clock |

*Note: Both devices share the same I2C bus (I2C2) with different slave addresses.*

## 📁 Project Structure

```
DS3231/
├── DS3231.ioc                 # STM32CubeMX configuration file
├── README.md                  # Project documentation
├── .gitignore                # Git ignore rules
├── CM4/                      # Cortex-M4 core files
│   ├── Core/
│   │   ├── Inc/              # Header files
│   │   ├── Src/              # Source files
│   │   └── Startup/          # Startup assembly
│   └── Drivers/              # HAL drivers
├── CM7/                      # Cortex-M7 core files (main application)
│   ├── Core/
│   │   ├── Inc/
│   │   │   ├── DS3231.h      # DS3231 RTC driver header
│   │   │   ├── OLED_SSD1306.h # OLED display driver header
│   │   │   ├── main.h        # Main application header
│   │   │   ├── i2c.h         # I2C configuration
│   │   │   └── gpio.h        # GPIO configuration
│   │   ├── Src/
│   │   │   ├── DS3231.c      # DS3231 RTC driver implementation
│   │   │   ├── OLED_SSD1306.c # OLED display driver
│   │   │   ├── main.c        # Main application logic
│   │   │   ├── i2c.c         # I2C implementation
│   │   │   └── gpio.c        # GPIO implementation
│   │   └── Startup/
│   └── Drivers/              # HAL drivers
├── Common/                   # Shared dual-core files
└── Drivers/                  # Common driver files
```

## 🔧 Software Configuration

### Development Environment
- **STM32CubeIDE** v1.16.0 or later
- **STM32CubeMX** for hardware configuration
- **STM32H7xx HAL Library**

### Key Configuration Parameters

#### DS3231 RTC Settings
- **I2C Address**: 0xD0 (0x68 << 1)
- **Communication**: I2C2 interface
- **Data Format**: BCD (Binary Coded Decimal)
- **Time Structure**: seconds, minutes, hours, day of week, date, month, year

#### SSD1306 OLED Settings
- **I2C Address**: 0x78 (0x3C << 1)
- **Resolution**: 128x32 pixels
- **Communication**: I2C2 interface
- **Display Mode**: Text and graphics

#### I2C Configuration
- **Speed**: 100 kHz (Standard Mode)
- **Pin Configuration**: 
  - SCL: PB10
  - SDA: PB11

## 📚 Code Structure

### DS3231 Driver (`DS3231.h` / `DS3231.c`)

```c
typedef struct {
    uint8_t seconds;   // 0-59
    uint8_t minutes;   // 0-59
    uint8_t hours;     // 0-23
    uint8_t dayOfWeek; // 1-7 (1 = Sunday)
    uint8_t date;      // 1-31
    uint8_t month;     // 1-12
    uint8_t year;      // 0-99 (2000-2099)
} DS3231_st;
```

**Key Functions:**
- `DS3231_SetTime()`: Set RTC time
- `DS3231_GetTime()`: Read current time
- `bcd_to_dec()`: Convert BCD to decimal
- `dec_to_bcd()`: Convert decimal to BCD

### OLED Driver (`OLED_SSD1306.h` / `OLED_SSD1306.c`)

**Key Functions:**
- `oled_init()`: Initialize OLED display
- `oled_clear()`: Clear display buffer
- `oled_draw_string()`: Draw text on display
- `oled_display()`: Update physical display

## 🚀 Getting Started

### 1. Clone the Repository
```bash
git clone <repository-url>
cd DS3231
```

### 2. Hardware Setup
1. Connect DS3231 and SSD1306 modules as per the connection diagram
2. Ensure proper power supply (3.3V)
3. Verify I2C connections

### 3. Software Setup
1. Open the project in STM32CubeIDE
2. Build the project for both CM4 and CM7 cores
3. Flash the firmware to STM32H755

### 4. Operation
1. The system initializes both DS3231 and OLED on startup
2. Time is displayed on the OLED in real-time
3. RTC maintains accurate time even during power cycles (with backup battery)

## 📝 Usage Examples

### Setting Time
```c
// Time is pre-configured in DS3231.h
// Current setting: 2025-06-29 18:22:00
DS3231_SetTime(&hi2c2);
```

### Reading Time
```c
DS3231_st currentTime;
DS3231_GetTime(&hi2c2, &currentTime);
printf("Time: %02d:%02d:%02d\n", 
       currentTime.hours, 
       currentTime.minutes, 
       currentTime.seconds);
```

## 🔍 Troubleshooting

### Common Issues

1. **I2C Communication Errors**
   - Check wiring connections
   - Verify I2C addresses (DS3231: 0xD0, OLED: 0x78)
   - Ensure pull-up resistors on I2C lines

2. **OLED Not Displaying**
   - Verify power supply to OLED
   - Check I2C communication
   - Ensure proper initialization sequence

3. **Time Not Updating**
   - Check DS3231 power supply
   - Verify RTC initialization
   - Ensure proper BCD conversion

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add some amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 👥 Authors

- **Your Name** - *Initial work* - [YourGitHub](https://github.com/yourusername)

## 🙏 Acknowledgments

- STMicroelectronics for STM32H755 HAL libraries
- Maxim Integrated for DS3231 RTC module documentation
- Solomon Systech for SSD1306 OLED controller documentation

## 📊 Project Status

- ✅ DS3231 RTC integration
- ✅ OLED SSD1306 display
- ✅ I2C communication
- ✅ Time display functionality
- ⏳ Advanced features (alarms, temperature reading)
- ⏳ User interface improvements

---

**Note**: This project demonstrates embedded systems programming with real-time clock functionality and display integration using modern STM32 dual-core architecture.