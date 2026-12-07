/*
 * ADC.h
 *
 *  Created on: Nov 18, 2026
 *      Author: mt819
 */

#ifndef MCAL_ADC_ADC_H_
#define MCAL_ADC_ADC_H_

#include "../../LIB/Std_Types.h"
#include "../../LIB/Bit_Math.h"

// تعريف قنوات الـ ADC (حسب توصيل حساس LM35، مثلاً على القناة الأولى ADC0)
#define ADC_CHANNEL_0    0
#define ADC_CHANNEL_1    1
#define ADC_CHANNEL_2    2
#define ADC_CHANNEL_3    3
#define ADC_CHANNEL_4    4
#define ADC_CHANNEL_5    5
#define ADC_CHANNEL_6    6
#define ADC_CHANNEL_7    7

// إعلانات الدوال (Prototypes)
void MADC_voidInit(void);
u16  MADC_u16GetChannelReading(u8 A_u8ChannelId);

#endif /* MCAL_ADC_ADC_H_ */
