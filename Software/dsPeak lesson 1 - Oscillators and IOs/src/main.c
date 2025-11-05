//****************************************************************************//
// File      :  main.c
//
// Includes  :  dspeak_generic.h
//              Project-related .h files
//
// Purpose   : dsPeak lesson 1 : Oscillator and I/Os
//
// The purpose of this 1st lesson is to learn the basics of how to configure the
// oscillators on dsPeak (Primary, FRC, PLL and secondary oscillator)
// We will also cover the basic theory of dsPeak I/Os, remappable peripherals,
// built-in pull-ups, change notice, analog and digital port configurations
// 
// Recommended dsPIC33E Family reference manuals / datasheet :
//      1) DS70000598C  - I/O Ports
//      2) DS70580C     - Oscillator
//      3) DS70616G     - MCU Datasheet
//      4) DS80000526H  - MCU Errata
//
// Recommended dsPeak documentation :
//      1) dsPeak schematic
//
// Intellitrol                   MPLab X v5.45                        07/07/2021  
// Jean-Francois Bilodeau, B.E.Eng/CPI #6022173 
// jeanfrancois.bilodeau@hotmail.fr
// www.github.com/lecejeff/dspeak
//****************************************************************************//
#include "dspeak_generic.h"
#include "lesson_1.h"

//----------------------------------------------------------------------------//
// dsPIC33EP512MU814 configuration fuses, do not remove
// Configuration settings can be changed in "Production -> Set configuration bits"
// FGS
#pragma config GWRP = OFF               // General Segment Write-Protect bit (General Segment may be written)
#pragma config GSS = OFF                // General Segment Code-Protect bit (General Segment Code protect is disabled)
#pragma config GSSK = OFF               // General Segment Key bits (General Segment Write Protection and Code Protection is Disabled)

#ifdef POSC_20MHz_70MIPS
// FOSCSEL
#pragma config FNOSC = FRC              // Primary oscillator at POR is FRC
#pragma config IESO = OFF               // Two-speed Oscillator Start-up Enable bit (Start up with user-selected oscillator source)
// FOSC
#pragma config POSCMD = HS              // Primary Oscillator Mode Select Bit (HS Crystal Oscillator Mode)
#endif

#ifdef POSC_FRC_66MIPS
// FOSCSEL
#pragma config FNOSC = FRCPLL           // Initial Oscillator Source Selection bits (Internal Fast RC with PLL (FRCPLL))
#pragma config IESO = OFF               // Two-speed Oscillator Start-up Enable bit (Start up with user-selected oscillator source)
// FOSC
#pragma config POSCMD = NONE            // Primary Oscillator Mode Select bits (Primary Oscillator disabled)
#endif

#pragma config OSCIOFNC = OFF           // OSC2 Pin Function Bit (OSC2 is clock output)
#pragma config IOL1WAY = OFF            // Peripheral pin select configuration (Allow multiple reconfigurations)
#pragma config FCKSM = CSECMD           // Clock Switching Mode bits (Clock-switching enabled, Fail-safe clock monitor disabled)

// FWDT
#pragma config WDTPOST = PS32768        // Watchdog Timer Postscaler bits (1:32,768)
#pragma config WDTPRE = PR128           // Watchdog Timer Prescaler bit (1:128)
#pragma config PLLKEN = ON              // PLL Lock Wait Enable bit (Clock switch to PLL source will wait until the PLL lock signal is valid.)
#pragma config WINDIS = OFF             // Watchdog Timer Window Enable bit (Watchdog Timer in Non-Window mode)
#pragma config FWDTEN = OFF             // Watchdog Timer Enable bit (Watchdog timer enabled/disabled by user software)

// FPOR
#pragma config FPWRT = PWR128           // Power-on Reset Timer Value Select bits (128ms)
#pragma config BOREN = ON               // Brown-out Reset (BOR) Detection Enable bit (BOR is enabled )
#pragma config ALTI2C1 = ON             // Alternate I2C pins for I2C1 (ASDA1/ASCK1 pins are selected as the I/O pins for I2C1)
#pragma config ALTI2C2 = ON             // Alternate I2C pins for I2C2 (ASDA2/ASCK2 pins are selected as the I/O pins for I2C2)

// FICD
#pragma config ICS = PGD1               // ICD Communication Channel Select bits (Communicate on PGEC1 and PGED1)
#pragma config RSTPRI = PF              // Reset Target Vector Select bit (Device will obtain reset instruction from Primary flash)
#pragma config JTAGEN = OFF             // JTAG Enable Bit (JTAG is disabled)

// FAS
#pragma config AWRP = OFF               // Auxiliary Segment Write-protect bit (Aux Flash may be written)
#pragma config APL = OFF                // Auxiliary Segment Code-protect bit (Aux Flash Code protect is disabled)
#pragma config APLK = OFF               // Auxiliary Segment Key bits (Aux Flash Write Protection and Code Protection is Disabled)
// End of dsPIC33EP512MU814 configuration fuses ------------------------------//

// Put relevant variables for the main and while(1) code here
uint8_t debounce = 1;
uint32_t counter = 0;
//

int main (void)
{
    // Before playing with oscillator, make sure watchdog timer is disabled
    RCONbits.SWDTEN = 0;                            // Watchdog timer disabled 
    INTCON1bits.NSTDIS = 0;                         // Nested interrupt enabled 
    
    exercise_1_oscillator();
    exercise_2_IO_ports();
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
    return 0;
}