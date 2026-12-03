/*
 * cell_1.c
 *
 *  Created on: Jun 14, 2026
 *      Author: Adarsh Maurya
 */

#include "cell_1.h"
#include "lcd_3.h"
#include <stdio.h>

/* Global variables */

char lcdBuf[32];
uint8_t Hold_Flag = 0;

#define LOW_LIMIT   1.4f
#define HIGH_LIMIT  2.0f
#define DISCONNECT_LIMIT 0.20f

float Hold_Cell1, Hold_Cell2, Hold_Cell3, Hold_Cell4;
float Hold_Cell5, Hold_Cell6, Hold_Cell7, Hold_Cell8;

float tap1 = 0;
float tap2 = 0;
float tap3 = 0;
float tap4 = 0;
float tap5 = 0;
float tap6 = 0;
float tap7 = 0;
float tap8 = 0;

float cell1 = 0;
float cell2 = 0;
float cell3 = 0;
float cell4 = 0;
float cell5 = 0;
float cell6 = 0;
float cell7 = 0;
float cell8 = 0;

/* Voltage Divider Ratio
   20K(top) + 1K(bottom)
*/
#define CELL_RATIO 21.0f

void Read_All_Cells(void)
{
    tap1 = Read_ADC_Voltage(ADC_CHANNEL_0);
    tap2 = Read_ADC_Voltage(ADC_CHANNEL_1);
    tap3 = Read_ADC_Voltage(ADC_CHANNEL_2);
    tap4 = Read_ADC_Voltage(ADC_CHANNEL_3);
    tap5 = Read_ADC_Voltage(ADC_CHANNEL_4);
	tap6 = Read_ADC_Voltage(ADC_CHANNEL_5);
	tap7 = Read_ADC_Voltage(ADC_CHANNEL_6);
	tap8 = Read_ADC_Voltage(ADC_CHANNEL_7);

    /* Remove *CELL_RATIO if your ADC already measures
       the actual cell voltage.
    */

    cell1 = tap1 * CELL_RATIO;
    cell2 = (tap2-tap1) * CELL_RATIO;
    cell3 = (tap3-tap2) * CELL_RATIO;
    cell4 = (tap4-tap3) * CELL_RATIO;
    cell5 = (tap5-tap4) * CELL_RATIO;
	cell6 = (tap6-tap5) * CELL_RATIO;
	cell7 = (tap7-tap6) * CELL_RATIO;
	cell8 = (tap8-tap7) * CELL_RATIO;

    if(cell1 < 0.05f) cell1 = 0.0f;
    if(cell2 < 0.05f) cell2 = 0.0f;
    if(cell3 < 0.05f) cell3 = 0.0f;
    if(cell4 < 0.05f) cell4 = 0.0f;
    if(cell5 < 0.05f) cell5 = 0.0f;
	if(cell6 < 0.05f) cell6 = 0.0f;
	if(cell7 < 0.05f) cell7 = 0.0f;
	if(cell8 < 0.05f) cell8 = 0.0f;
}

void Display_All_Cells(void)
{
    LCD_SetCursor(0,0);
    sprintf(lcdBuf,"C1:%1.2f C2:%1.2f ",cell1,cell2);
    LCD_SendString(lcdBuf);

    LCD_SetCursor(1,0);
    sprintf(lcdBuf,"C3:%1.2f C4:%1.2f ",cell3,cell4);
    LCD_SendString(lcdBuf);

    LCD_SetCursor(2,0);
	sprintf(lcdBuf,"C5:%1.2f C6:%1.2f ",cell5,cell6);
	LCD_SendString(lcdBuf);

	LCD_SetCursor(3,0);
	sprintf(lcdBuf,"C7:%1.2f C8:%1.2f ",cell7,cell8);
	LCD_SendString(lcdBuf);
}

void Hold_Check(void)
{
    /* If already in HOLD mode */
    if(Hold_Flag)
    {
        /* Wait for RESET button */
        if(HAL_GPIO_ReadPin(RESET_GPIO_Port, RESET_Pin) == GPIO_PIN_SET)
        {
            Hold_Flag = 0;

            HAL_GPIO_WritePin(HIGH_GPIO_Port, HIGH_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LOW_GPIO_Port, LOW_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(BUZ_GPIO_Port, BUZ_Pin, GPIO_PIN_RESET);
        }
        return;
    }

    uint8_t lowFault = 0;
    uint8_t highFault = 0;

    /* Ignore disconnected cells (<=0.05V) */

    if((cell1 > 0.05f && cell1 < LOW_LIMIT) ||
       (cell2 > 0.05f && cell2 < LOW_LIMIT) ||
       (cell3 > 0.05f && cell3 < LOW_LIMIT) ||
       (cell4 > 0.05f && cell4 < LOW_LIMIT) ||
       (cell5 > 0.05f && cell5 < LOW_LIMIT) ||
       (cell6 > 0.05f && cell6 < LOW_LIMIT) ||
       (cell7 > 0.05f && cell7 < LOW_LIMIT) ||
       (cell8 > 0.05f && cell8 < LOW_LIMIT))
    {
        lowFault = 1;
    }

    if((cell1 > HIGH_LIMIT) ||
       (cell2 > HIGH_LIMIT) ||
       (cell3 > HIGH_LIMIT) ||
       (cell4 > HIGH_LIMIT) ||
       (cell5 > HIGH_LIMIT) ||
       (cell6 > HIGH_LIMIT) ||
       (cell7 > HIGH_LIMIT) ||
       (cell8 > HIGH_LIMIT))
    {
        highFault = 1;
    }

    if(lowFault || highFault)
    {
        Hold_Flag = 1;

        /* Freeze values */
        Hold_Cell1 = cell1;
        Hold_Cell2 = cell2;
        Hold_Cell3 = cell3;
        Hold_Cell4 = cell4;
        Hold_Cell5 = cell5;
        Hold_Cell6 = cell6;
        Hold_Cell7 = cell7;
        Hold_Cell8 = cell8;

        /* LED indication */
        HAL_GPIO_WritePin(LOW_GPIO_Port, LOW_Pin,
                          lowFault ? GPIO_PIN_SET : GPIO_PIN_RESET);

        HAL_GPIO_WritePin(HIGH_GPIO_Port, HIGH_Pin,
                          highFault ? GPIO_PIN_SET : GPIO_PIN_RESET);

        /* Turn ON buzzer */
        HAL_GPIO_WritePin(BUZ_GPIO_Port, BUZ_Pin, GPIO_PIN_SET);
    }
}
