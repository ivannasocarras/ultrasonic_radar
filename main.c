#include <msp430.h>
#include <stdio.h>
#include <Junior_Design.h>

// Store message in a character array
char Data[] = "Junior Design ";

// Reserve arrays for output messages
char Data2[] = " ";
char Data4[] = " ";
char Data3[] = "%";

// define the variables d1, d_1, d_10 here
int d1, d_1, d_10;

int main(void)
{
    // Go initialize the MSP430G2553 hardware to
    // setup I2C and the timers
    // Set the MCLk to 8 MHz and setup GPIO
    // for the ultrasonic sensor
    Init_HW();

    // Go initialize the LCD display
    LCD_Initialize();

    // clear the LCD screen here
    LCD_CLRscreen();

    // Use the LCD_String() function here
    LCD_String(Data);

    while(1)
    {
        // Turn on and off the LED to continuously run (toggle P1.0)
        P1OUT ^= BIT0;

        // Turn on Port 1 P1.1 LED on here
        P1OUT |= BIT1;

        // clear the LCD screen here
        LCD_CLRscreen();

        // LCD_String() function
        LCD_String(Data);

        // Start and trigger an ultrasonic sensor read 
        Ultrasonic_Trigger();

        // Wait at least 60 msec
        Delay_Timer(DELAYT_100ms);

        // Read the ultrasonic sensor each count = 10 usec
        // the variable d1 is defined in the begining of the
        // program as static unsigned long int d1
        d1 = Ultrasonic_Echo_Read();

        // Move the cursor to the second line
        LCD_Cursor_Postion(0x40);

        // Set the LCD cursor to no blink
        LCD_Cursor_On_No_Blink();

        // 10 x result gives 0.66929
        // this line converts the 10 usec counts to inches
        // and gives the integer part in d_1
        d_1 = (int)((float)d1 * 0.066929);

        // multiplying by 0.66929 give 10 time the result
        // the units are the first fractional digit
        // subtracting 10 x the integer result (d_1) extracts out the
        // first fractional digit
        d_10 = (int)((float)d1 * 0.66929) - d_1 * 10;

        // use the sprinf() function to display your result
        sprintf(Data2, "%dmm %d.%din", (int)((float)d1 * 3.4 / 2.0), d_1, d_10);
        LCD_String(Data2);

        // Read the potentiometer
        ADC_Result = ADC_Read();

        // Scale the duty cycle between 0 and 1023/10.23 = 100%
        Duty = (int)((float)ADC_Result / (float)10.23);

        // Store the value of Duty in a character array Data2
        sprintf(Data4, "%d", (int)Duty);

        // Display the value of the variable Duty on the LCD
        LCD_String(Data4);
        LCD_String(Data3);

        // Add 500 millisecond delay here
        Delay_Timer(50000);
    }
}