#ifndef INC_CELL_1_H_
#define INC_CELL_1_H_

#include "stm32f1xx_hal.h"

/* Variables */
extern char lcdBuf[32];

extern float tap1;
extern float tap2;
extern float tap3;
extern float tap4;

extern float cell1;
extern float cell2;
extern float cell3;
extern float cell4;

extern float tap5;
extern float tap6;
extern float tap7;
extern float tap8;

extern float cell5;
extern float cell6;
extern float cell7;
extern float cell8;
/* Function from main.c */
float Read_ADC_Voltage(uint32_t channel);

/* User functions */
void Read_All_Cells(void);
void Display_All_Cells(void);
void Hold_Check(void);

#endif /* INC_CELL_1_H_ */
