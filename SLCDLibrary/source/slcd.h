#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "fsl_common.h"
#include "fsl_slcd.h"
#include "fsl_debug_console.h"
#include "pin_mux.h"

/**
 * @brief Sets up the LCD
 */
void SLCD_Setup(void);


/**
 * @brief Delays the execution by cycling NOP instruction.
 * @param count The number of cycles to delay.
 */
void SLCD_TimeDelay(uint32_t count);


/**
 * @brief Sets a digit at a given position on the SLCD.
 * @param digit The digit to display (0-9).
 * @param position The position on the SLCD (0-3).
 */
void setDigit(uint32_t digit, uint32_t position);


/**
 * @brief Toggles the decimal point on the SLCD between the second and third digit.
 * @param x Non-zero to turn on the decimal point, zero to turn it off.
 */
void setPoint(uint32_t x);


/**
 * @brief Displays a four-digit number on the SLCD.
 * @param num The number to display; must be between 0 and 9999 inclusive.
 */
void setNumber(uint32_t num);


/**
 * @brief Displays a decimal number from 00.00 to 99.99 on the SLCD.
 * @param dec The decimal number to display; must be between 0.00 and 99.99 inclusive.
 */
void setDecimal(float dec);


void setPoint(uint32_t dig);



