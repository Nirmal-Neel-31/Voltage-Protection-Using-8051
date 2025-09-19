#include <reg51.h>
#include <stdio.h>
#include <string.h>

// LCD connections (Port 2)
#define LCD_DATA P2
sbit RS = P3^0;  // Register Select
sbit RW = P3^1;  // Read/Write
sbit EN = P3^2;  // Enable

// Digital input from Arduino (Port 1)
#define DIGITAL_INPUT P1

// Relay control
sbit RELAY = P3^7;

// Function prototypes
void lcd_init();
void lcd_cmd(unsigned char);
void lcd_data(unsigned char);
void lcd_string(char *);
void delay_ms(unsigned int);
unsigned char read_digital();
float convert_to_voltage(unsigned char digital_value);
void display_voltage(float voltage);

void main() {
    unsigned char digital_value;
    float voltage;
    
    // Initialize peripherals
    lcd_init();
    RELAY = 0;   // Start with relay off
    
    lcd_string("Voltage Monitor");
    lcd_cmd(0xC0); // Move to second line
    lcd_string("Voltage: ");
    
    while(1) {
        digital_value = read_digital();
        voltage = convert_to_voltage(digital_value);
        display_voltage(voltage);
        
        // Control relay based on voltage
        if(voltage < 180.0 || voltage > 250.0) {
            RELAY = 0; // Turn off relay
        } else {
            RELAY = 1; // Turn on relay
        }
        
        delay_ms(500); // Update every 0.5 second
    }
}

// Read digital value from Arduino
unsigned char read_digital() {
    return DIGITAL_INPUT; // Read entire Port 1
}

// Convert digital value to voltage
float convert_to_voltage(unsigned char digital_value) {
    // Adjust this scaling based on how Arduino is sending data
    // Example: if Arduino sends 0-255 representing 0-300V
    return ((float)digital_value * 300.0) / 255.0;
}

// Display voltage on LCD
void display_voltage(float voltage) {
    char buffer[16];
    
    // Move cursor to voltage position
    lcd_cmd(0xC9);
    
    // Format voltage string
    sprintf(buffer, "%3.1fV   ", voltage);
    lcd_string(buffer);
    
    // Display status
    lcd_cmd(0xCD);
    if(voltage < 180.0) {
        lcd_string("LOW ");
    } else if(voltage > 250.0) {
        lcd_string("HIGH");
    } else {
        lcd_string("OK  ");
    }
}

// LCD initialization
void lcd_init() {
    delay_ms(20); // Power-on delay
    
    // Initialization sequence
    lcd_cmd(0x38); // 8-bit, 2 lines, 5x7 dots
    delay_ms(5);
    lcd_cmd(0x38);
    delay_ms(1);
    lcd_cmd(0x38);
    
    lcd_cmd(0x0C); // Display on, cursor off
    lcd_cmd(0x01); // Clear display
    delay_ms(2);
    lcd_cmd(0x06); // Entry mode: increment, no shift
}

// Send command to LCD
void lcd_cmd(unsigned char cmd) {
    LCD_DATA = cmd;
    RS = 0;
    RW = 0;
    EN = 1;
    delay_ms(2);
    EN = 0;
}

// Send data to LCD
void lcd_data(unsigned char dat) {
    LCD_DATA = dat;
    RS = 1;
    RW = 0;
    EN = 1;
    delay_ms(2);
    EN = 0;
}

// Display string on LCD
void lcd_string(char *str) {
    while(*str) {
        lcd_data(*str++);
    }
}

// Simple delay function
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i=0; i<ms; i++)
        for(j=0; j<1275; j++);
}
