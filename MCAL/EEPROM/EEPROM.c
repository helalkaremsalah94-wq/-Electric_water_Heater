#include "EEPROM.h"
#include <avr/eeprom.h>

/*Write Data to EEPROM*/
void EEPROM_Write(uint16_t address, uint8_t data)
{
  eeprom_update_byte((uint8_t*)address, data); // Write data only if it differs
}

/*Read Data from EEPROM*/
uint8_t EEPROM_Read(uint16_t address)
{
    return eeprom_read_byte((uint8_t*)address); // Read data from EEPROM
}