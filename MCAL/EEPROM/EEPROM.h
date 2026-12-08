#ifndef EEPROM_H
#define EEPROM_H

#include <stdint.h>
#include <avr/io.h>

/*EEPROM Functions*/
/*Write Data to EEPROM*/
void EEPROM_Write(uint16_t address, uint8_t data);

/*Read Data from EEPROM*/
uint8_t EEPROM_Read(uint16_t address);

#endif // EEPROM_H