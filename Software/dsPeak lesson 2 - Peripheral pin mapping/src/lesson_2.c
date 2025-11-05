/*
 * File:   lesson_2.c
 * Author: jeanf
 *
 * Created on July 11, 2021, 9:29 AM
 */
#include "lesson_2.h"

// Exercise 1 - Oscillator
// Setup FRC oscillator as main system clock
// Use the PLL to increase the input frequency close to the maximum of 140MHz
void exercise_1_oscillator (void)
{
    // Configure PLL prescaler, PLL postscaler, PLL divisor
    // Input FRC 7.37MHz. Output required is ~140MHz for ~70MIPS  
    // Configure PLL prescaler (N1), PLL postscaler (N2), PLL divisor (M)
    // Where Fout = Fin * (M / (N1 x N2))
    // M = PLLDIV + 2
    // N1 = PLLPRE + 2
    // N2 = 2 x (PLLPOST + 1)
    //
    // For ~140MHz operation, the PLL pre and postscaler values are :
    // PLLPRE = 0,  N1 = 2
    // PLLDIV = 70, M = 72
    // PLLPOST = 0, N2 = 2
    // Fout = 7.37MHz * (72 / (2*2)) = 132.66MHz = 66.33MIPS    
    PLLFBDbits.PLLDIV = 70;     // M = 72
    CLKDIVbits.PLLPRE = 0;      // N1=2
    CLKDIVbits.PLLPOST = 0;     // N2=2
    
    // Initiate Clock Switch to FRC oscillator with PLL (NOSC=0b001)
    __builtin_write_OSCCONH(0x01);
    __builtin_write_OSCCONL(OSCCON | 0x01);
    // Wait for Clock switch to occur
    while (OSCCONbits.COSC!= 0b001);
    // Wait for PLL to lock
    while (OSCCONbits.LOCK!= 1);       
}

// Exercise 2 - I/O ports
// Setup the on-board LED1 to an output and set it's value to ON (1)
// Setup on-board pushbutton BTN1 to an input and map the button state to LED2
void exercise_2_IO_ports (void)
{   
    uint8_t debounce = 1;
    uint32_t counter = 0;
    //------------------------ Direct register method ------------------------//
    //------------------------------------------------------------------------//
    // Initialize the LED1 I/O port to an output. LED1 is on RH8 (see dsPeak schematic)
    // First, the port must be initialized to an output. The register that sets
    // the port to an output is TRISx (TRIstate, X being port letter)
    // dsPIC mnemonic : 0 = output, 1 = input
    TRISHbits.TRISH8 = 0;   // This line sets RH8 to an output 
    
    // Then we must set the value of the output port to either 1 or 0 (VDD or GND)
    // The LED is connected with a resistor to GND. A '1' will light the LED and
    // a '0' will turn off the LED
    // The register that sets the value of the port is LATx (LATch, X being port letter)
    LATHbits.LATH8 = 1;     // This line sets RH8 to VDD and lights up LED1 
    
    // Now we want to initialize BTN1 to an input. We also want to map the LED2
    // to change state when the state of BTN1 canges :
    // If BTN1 = 1 (not pressed), the LED2 is ON (=1)
    // If BTN1 = 0 (pressed), the LED2 is OFF (=0)   

    // Initialize LED2 to an output. LED2 is on RH9
    TRISHbits.TRISH9 = 0;   // Set RH9 to an output
    
    // BTN1 is on RA9
    // Since RA9 can be an analog input (See port pin RA9 in the datasheet), 
    // we must disable the analog input feature of the I/O pin
    // Once the analog feature is off, set BTN1 to a digital input.
    ANSELAbits.ANSA9 = 0;   // Disable analog input on RA9
    TRISAbits.TRISA9 = 1;   //Sets RA9 to an input    

    //---------------------------- Define method -----------------------------//
    //------------------------------------------------------------------------//    
    // With known and fixed hardware (such as a development board like dsPeak),
    // it is good practice to define fixed I/O ports in a .h file and use a 
    // relevant name for the I/Os instead of using the TRISx and LATx registers.
    // In dspeak_generic.h, each individual I/O has a name defined that uses the
    // respective TRISx and LATx register to set the direction and value
    //DSPEAK_LED1_DIR = OUTPUT;   // This is the same as TRISHbits.TRISH8 = 0;
    //DSPEAK_LED1_STATE = HIGH;   // This is the same as LATHbits.LATH8 = 1;
    //DSPEAK_LED2_DIR = OUTPUT;   // This is the same as TRISHbits.TRISH9 = 0;
    //DSPEAK_LED2_STATE = HIGH;   // This is the same as LATHbits.LATH9 = 1;
    //DSPEAK_BTN1_DIR = INPUT;    // This is the same as TRISAbits.TRISA9 = 1;
    
    while (1)
    {
        if (PORTAbits.RA9 == 0)             // If button is pressed
        {
            if (++debounce > 50)            // Debouncer threshold reached?
            {
                debounce = 50;              // Saturate debouncer threshold
                DSPEAK_LED2_STATE = LOW;    // Change the LED state to OFF (=0)
            }
        }  
        
        else                                // If button is not pressed
        {
            if (--debounce < 1)             // Debouncer threshold reached?     
            {
                debounce = 1;               // Saturate debouncer threshold               
                DSPEAK_LED2_STATE = HIGH;   // Change the LED state to ON (=1)
            }
        }
        
        
        if (++counter > 2050000)            // Approx. 500ms counter @ 70MIPS
        {
            counter = 0;                    // Reset counter
            DSPEAK_LED1_STATE = !DSPEAK_LED1_STATE; // Flip LED1 state
        }
    }
}

