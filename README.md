8051 Microcontroller Voltage Monitor and Protection System
This C code implements a voltage monitoring and protection system using the 8051 (e.g., AT89S52) microcontroller. The system reads an 8-bit digital value (simulating an Analog-to-Digital Converter output, presumably from an external microcontroller like an Arduino or a dedicated ADC), converts it to an AC voltage reading, displays the status on a 16x2 LCD, and controls a protective relay to disconnect the load if the voltage falls outside safe operating limits (180V - 250V).

🎯 Features
Voltage Reading: Reads an 8-bit digital input (0-255) and scales it to a voltage value (0-300V).

LCD Display: Shows the current voltage reading and a status message (LOW, HIGH, or OK).

Over/Under-Voltage Protection: Controls a relay to protect the connected appliance/system.

Safe Zone: 180.0≤V≤250.0 Volts (Relay ON).

Unsafe Zone: V<180.0 or V>250.0 Volts (Relay OFF).

🧰 Hardware Requirements
8051 Microcontroller (e.g., AT89C51, AT89S52)

16x2 LCD Module (in 8-bit mode)

Digital Input Source (e.g., an Arduino or external ADC simulating a scaled voltage measurement)

Relay Module (connected via a driver circuit)

📌 Pin Connections (Defined in Code)
The code utilizes specific ports for LCD control, data input, and relay activation.

Component

8051 Pin/Port

Code Macro/Variable

Description

LCD Data

P2 (8 pins)

LCD_DATA (P2)

Data lines (D0-D7) for the LCD.

LCD RS

P3.0

RS (P3^0)

Register Select (0=Command, 1=Data).

LCD RW

P3.1

RW (P3^1)

Read/Write (Set to 0 for Write).

LCD EN

P3.2

EN (P3^2)

Enable signal.

Digital Input

P1 (8 pins)

DIGITAL_INPUT (P1)

8-bit input from the external ADC/source.

Relay Control

P3.7

RELAY (P3^7)

Controls the Relay ON (1) / OFF (0) status.

📐 Voltage Scaling Logic
The convert_to_voltage function performs the scaling from the 8-bit digital input (0-255) to the monitored voltage range (0-300V).

V 
out
​
 = 
255
Digital Value
​
 ×300.0 Volts
This means:

Digital input of 0 corresponds to 0.0 V.

Digital input of 255 corresponds to 300.0 V.

If the actual monitored voltage range is different, the 300.0 constant in the convert_to_voltage function must be adjusted.

💾 Functions Overview
Function

Description

main()

Initializes the LCD and relay, displays initial messages, enters the main loop for monitoring and control.

read_digital()

Reads the 8-bit digital value directly from Port 1.

convert_to_voltage(val)

Scales the 8-bit digital input (val) into a floating-point voltage.

display_voltage(vol)

Formats the voltage and displays it on the second line of the LCD, along with the protection status (LOW, HIGH, OK).

lcd_init()

Initializes the 16x2 LCD module in 8-bit mode.

lcd_cmd(cmd)

Sends a command byte (cmd) to the LCD.

lcd_data(dat)

Sends a data byte (dat) to the LCD for display.

lcd_string(str)

Sends a null-terminated string (str) to the LCD.

delay_ms(ms)

Provides a software delay in milliseconds (Note: delay loop constant 1275 may need calibration for different oscillator frequencies).
