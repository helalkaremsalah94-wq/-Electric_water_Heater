#include <avr/io.h>
#include <util/delay.h>
#include "HAL/LEDS/LED.h"
#include "HAL/BUTTON/BUTTON.h"
#include "HAL/LM35/LM35.h"
#include "HAL/SEGMENT/SEG.h"
#include "MCAL/TIMER0/TIMER0.h"
#include "MCAL/EEPROM/EEPROM.h"
#include <avr/interrupt.h>
#define SET_TEMP_ADDRESS 0

int main(void)
{
    
    /*Initialize the Peripherals*/
    LED_Init(DIO_PORTD, DIO_PIN4); // Initialize LED on PD4
    LED_Init(DIO_PORTD, DIO_PIN3); // Initialize cooling Element on PD3

    BUTTON_Init(DIO_PORTD, DIO_PIN2); // Initialize Button on PD2 ON/OFF
    BUTTON_Init(DIO_PORTD, DIO_PIN5); // Initialize Button on PD5 UP
    BUTTON_Init(DIO_PORTD, DIO_PIN6); // Initialize Button on PD6 DOWN



    LM35_Init(); // Initialize LM35 temperature sensor

    SEG_Init(); // Initialize Seven Segment Display
    SEG_TurnOff(); // Turn OFF boteh seven segment digits

    TIMER0_Init(); // Initialize Timer0
    TIMER0_Start(); // Start Timer0
    sei(); // Enable global interrupts
    
    uint8_t systemState = 0; // Store the system state (1 = ON , 0 = OFF)

    uint8_t temperature = 0; // Variable to store the temperature value
    
    uint8_t coolingState = 0; // 0 = Cooling OFF , 1 = Cooling ON
    
    uint8_t heaterState = 0 ; // 0 = OFF , 1 = ON

    uint32_t lastBlinkTime = 0 ; // Store the last time the LED state changed
    
    uint8_t ledState = 0 ; // Store the current LED state (0 = OFF, 1 = ON)

    uint8_t settingMode = 0; // Variable to indicate if the system is in setting mode or not

    uint8_t setTemperature = 0; // Variable to store the temperature value

    uint32_t lastDisplayBlinkTime = 0; // store the last time the display blink state changed

    uint8_t displayBlinkState = 0; // 0= Display OFF 2 digits , 1 = Display ON 2 digites
    
    uint32_t lastButtonTime = 0; // Variable to count the time spent in setting mode

    uint8_t temperatureReading[10]; // Array to store the last 10 temberature readings

    uint16_t temperatureSum = 0; // Variable to calculate the sum of tamperature readings

    uint8_t averageTemperature = 0; // store the average of the last 10 readings

    uint8_t readingIndex = 0; // Index of the array position

    uint8_t readingCount = 0; // Number of readings collected

    uint32_t lastSampleTime = 0;// Store the time of the last temperature samble

    setTemperature = EEPROM_Read(SET_TEMP_ADDRESS); // Read the set temperature from EEPROM

    if (setTemperature < 35 || setTemperature > 75) // Check if the set temperature is out of range
    {
        setTemperature = 60; // Set the default temperature to 60 if out of range
        EEPROM_Write(SET_TEMP_ADDRESS, setTemperature); // Write the default temperature to EEPROM
    }
       
    
    while(1)
    {
        /*ON/OFF BUTTON SYSTEM*/
    if(BUTTON_Read(DIO_PORTD, DIO_PIN2) == DIO_PIN_HIGH) // Check if button is pressed
    {
        _delay_ms(20); // Wait 20ms to confirm the button press
        
         if(BUTTON_Read(DIO_PORTD, DIO_PIN2) == DIO_PIN_HIGH) // Confirm button is still press
       {
          systemState = !systemState ; // Toggle system state between ON and OFF
        

          while (BUTTON_Read(DIO_PORTD, DIO_PIN2) == DIO_PIN_HIGH); // Wait until button is released 
       }
    }

        /*System Control */
    if(systemState == 0) // check if the system is OFF
    {
            heaterState = 0; //Turn OFF the heater state
            coolingState = 0; //Turn OFF the cooling state 
            ledState = 0; //Reset LED state to OFF

            LED_Off(DIO_PORTD, DIO_PIN4); // Turn OFF the heating LED
            LED_Off(DIO_PORTD, DIO_PIN3); // Turn OFF the heating LED

            SEG_TurnOff(); // Turn OFF both seven segment digits

            readingCount = 0; // Reset the number of collected readings
            readingIndex = 0; // Reset the array indix
            temperatureSum =0; // Reset the average temperature
            lastSampleTime = TIMER0_GetMilliseconds(); // Reset the sampling time reference
    }

    else
    {
        /*Temperature Sampling */
        if((TIMER0_GetMilliseconds() - lastSampleTime) >= 100) // Check if 100 have passed
        {
            lastSampleTime = TIMER0_GetMilliseconds(); // Update the last sampling time
            temperature = LM35_ReadTemperature(ADC_CHANNEL_0); // Rread temperature from LM35

            if (readingCount < 10) // check if the array is not full 
            {
              temperatureReading[readingIndex] = temperature; // store the new reading
              temperatureSum += temperature; // Add the reading to the sum
              readingCount++; // Increase the number of collected readings
            }
            else // If the array is already full
            {
              temperatureSum -= temperatureReading[readingIndex]; // Remove the oldest reading from the sum
              temperatureReading[readingIndex] = temperature; // Replase the oldest reading
              temperatureSum += temperature; // Add the new reading
             
            }
              readingIndex ++; // Move the next array position

            if(readingIndex >= 10)// Check if the end of the array is reached
            {
                readingIndex = 0; // Return to the first array position
            }
            
            if(readingCount == 10) // Check if 10 reading have been collected
            {
                averageTemperature = temperatureSum / 10; // Calculate the average temperature
            }
        }

        /* Heater Control */
        if (readingCount == 10) // check if 10 temperature reading have been collected 
        {  
            if (averageTemperature  < (setTemperature - 5)) // Check if temperature is below the lower limit
            {
             heaterState = 1; // Turn heater state ON
             coolingState = 0; // Turn cooling state OFF
            }
            else if (averageTemperature > (setTemperature + 5)) // Check if temperature is above the upper limit
            {
             heaterState = 0; // Turn heater state OFF
             coolingState = 1; // Turn cooling state On
            }
        }

        /* Heating led blinking */
        if (coolingState == 1) // Check if coolling is ON
        {
            LED_On(DIO_PORTD, DIO_PIN4); // Keep Heating LED ON during coooling
            ledState = 1; // Set LED state to ON
        }
        else if (heaterState == 1) // Check if the heater is ON
        {
            if((TIMER0_GetMilliseconds() - lastBlinkTime) >= 1000) // Check if 1000 milliseconds have
            {
            ledState = !ledState ; // Toggle the LED state 
            lastBlinkTime = TIMER0_GetMilliseconds(); // Update the last blink time
            }

            if (ledState == 1) // Check if the LED state is ON
            {
            LED_On(DIO_PORTD, DIO_PIN4); // Turn ON the heating LED
            }
            else // If the LED state is OFF
            {
            LED_Off(DIO_PORTD, DIO_PIN4); // Turn OFF the heating LED
            }
        }

        else // If the heater is OFF 
        {
           ledState = 0; // Reset the LED state to OFF
           LED_Off(DIO_PORTD, DIO_PIN4); // Turn OFF the heating LED 
        }
      

        /* Cooling LED Control */
        if(coolingState == 1) // Check if cooling is ON
        {
          LED_On(DIO_PORTD, DIO_PIN3); //Turn ON Cooling LED 
        }
        else // If Cooling state is OFF
        {
          LED_Off(DIO_PORTD, DIO_PIN3); // Turn OFF Cooling LED
        }
    }


       /*UP BUTTON*/
    if(BUTTON_Read(DIO_PORTD, DIO_PIN5) == DIO_PIN_HIGH) // Check if UP button is pressed
    {
        if(setTemperature < 75) // Check if the temperature is less than 75
        {
            setTemperature += 5; // Increase the temperature value
        }
         settingMode = 1; // Indicate that the system is in setting mode
         displayBlinkState = 1; // start with the display ON
         lastDisplayBlinkTime = TIMER0_GetMilliseconds(); // Reset display blink timer
         lastButtonTime = TIMER0_GetMilliseconds(); // Record the time when the button was pressed
         _delay_ms(200); // Delay for button debounce

         while(BUTTON_Read(DIO_PORTD, DIO_PIN5) == DIO_PIN_HIGH); // Wait until the button is released    
             
    }

    /*DOWN BUTTON*/
    if(BUTTON_Read(DIO_PORTD, DIO_PIN6) == DIO_PIN_HIGH) // Check if DOWN button is pressed
    {
        if(setTemperature >= 40) // Check if the temperature is greater than or equal to 40
        {
            setTemperature -= 5; // Decrease the temperature value
        }
         settingMode = 1; // Indicate that the system is in setting mode
         displayBlinkState = 1; // start with the display ON  
         lastDisplayBlinkTime = TIMER0_GetMilliseconds(); // Reset display blink timer
         lastButtonTime = TIMER0_GetMilliseconds(); // Record the time when the button was pressed
         _delay_ms(200); // Delay for button debounce

        while(BUTTON_Read(DIO_PORTD, DIO_PIN6) == DIO_PIN_HIGH); // Wait until the button is released    
             
    }
    

    /* SETTING MODE */
   
     if(settingMode == 1)
    {
         if((TIMER0_GetMilliseconds() - lastButtonTime) >= 5000) // Check if 5 seconds have passed since the last button press
        {
            settingMode = 0; // Exit setting mode
            EEPROM_Write(SET_TEMP_ADDRESS, setTemperature); 
        }
       
    }

    /* DISPLAY */
    if(systemState == 0) // Check if the system is OFF
    {
        SEG_TurnOff(); // Turn OFF both seven segment digits
    }
  
    else if(settingMode == 1) // Check if the system is in setting mode
    {
        if ((TIMER0_GetMilliseconds() - lastDisplayBlinkTime) >= 500) //Check if 500ms have passed
        {
           displayBlinkState = !displayBlinkState; // Toggle display state 

           lastDisplayBlinkTime = TIMER0_GetMilliseconds(); // Update blink timer
        } 

        if (displayBlinkState == 1 ) //Check if display shoud be ON 
        {
          SEG_DisplayNumber(setTemperature); // Display the set temperature
        }
        else // If display state is OFF
        {
          SEG_TurnOff(); //Turn OFF both digits
        }
    }
    else 
    {
      
        SEG_DisplayNumber(temperature); // Display the current temperature on the seven-segment display
    } 
    
   }   
} 