/*
 * main.c
 * Smart Cooling System - Slightly Faster Buzzer (8ms step)
 */

#include "LIB/STd_Types.h"
#include "LIB/Bit_Math.h"
#include "MCAL/DIO/DIO.h"
#include "MCAL/ADC/ADC.h"
#include "HAL/LCD/LCD.h"
#include <util/delay.h>

#define FAN_PIN    0
#define BUZZER_PIN 1

void main(void)
{
    u16 L_u16DigitalVal = 0;
    u16 L_u16Temp = 0;
    u8  L_u8Buffer[6];
    u8  L_u8Counter = 0;
    u8  L_u8AlarmCounter = 0;
    u8  L_u8AlarmFlag = 0;

    MADC_voidInit();
    HLCD_voidInit();

    SET_BIT(DDRD, FAN_PIN);
    SET_BIT(DDRD, BUZZER_PIN);

    HLCD_voidDisplayStr((u8*)"Smart Cooling");
    _delay_ms(300);

    HLCD_voidClrDisplay();
    HLCD_voidMoveCursor(0, 0);
    HLCD_voidDisplayStr((u8*)"Temp: ");

    while(1)
    {
        L_u16DigitalVal = MADC_u16GetChannelReading(ADC_CHANNEL_0);
        L_u16Temp = (u16)((L_u16DigitalVal * 22UL) / 226UL);

        if(L_u16Temp >= 100)
        {
            L_u8Buffer[0] = (L_u16Temp / 100) + '0';
            L_u8Buffer[1] = ((L_u16Temp / 10) % 10) + '0';
            L_u8Buffer[2] = (L_u16Temp % 10) + '0';
            L_u8Buffer[3] = 'C';
            L_u8Buffer[4] = ' ';
            L_u8Buffer[5] = '\0';
        }
        else
        {
            L_u8Buffer[0] = (L_u16Temp / 10) + '0';
            L_u8Buffer[1] = (L_u16Temp % 10) + '0';
            L_u8Buffer[2] = 'C';
            L_u8Buffer[3] = ' ';
            L_u8Buffer[4] = '\0';
        }

        HLCD_voidMoveCursor(0, 6);
        HLCD_voidDisplayStr(L_u8Buffer);

        if(L_u16Temp >= 40)
        {
            SET_BIT(PORTD, FAN_PIN);

            /* زمن ON أكبر من زمن OFF مع زمن خطوة أقل (8ms) */
            if(L_u8AlarmCounter < 2)
            {
                SET_BIT(PORTD, BUZZER_PIN);
            }
            else
            {
                CLR_BIT(PORTD, BUZZER_PIN);
            }

            L_u8AlarmCounter++;
            if(L_u8AlarmCounter >= 3)
            {
                L_u8AlarmCounter = 0;
            }

            HLCD_voidMoveCursor(0, 10);
            HLCD_voidDisplayStr((u8*)"ALARM!");
            L_u8AlarmFlag = 1;

            HLCD_voidMoveCursor(1, 0);
            HLCD_voidDisplayStr((u8*)"FAN: ON         ");
        }
        else
        {
            CLR_BIT(PORTD, BUZZER_PIN);
            L_u8AlarmCounter = 0;

            if(L_u8AlarmFlag == 1)
            {
                HLCD_voidMoveCursor(0, 10);
                HLCD_voidDisplayStr((u8*)"      ");
                L_u8AlarmFlag = 0;
            }

            if(L_u16Temp >= 35)
            {
                if(L_u8Counter < 3)
                    SET_BIT(PORTD, FAN_PIN);
                else
                    CLR_BIT(PORTD, FAN_PIN);

                HLCD_voidMoveCursor(1, 0);
                HLCD_voidDisplayStr((u8*)"FAN: ON         ");
            }
            else if(L_u16Temp >= 30)
            {
                if(L_u8Counter < 2)
                    SET_BIT(PORTD, FAN_PIN);
                else
                    CLR_BIT(PORTD, FAN_PIN);

                HLCD_voidMoveCursor(1, 0);
                HLCD_voidDisplayStr((u8*)"FAN: ON         ");
            }
            else if(L_u16Temp >= 25)
            {
                if(L_u8Counter == 0)
                    SET_BIT(PORTD, FAN_PIN);
                else
                    CLR_BIT(PORTD, FAN_PIN);

                HLCD_voidMoveCursor(1, 0);
                HLCD_voidDisplayStr((u8*)"FAN: ON         ");
            }
            else
            {
                CLR_BIT(PORTD, FAN_PIN);

                HLCD_voidMoveCursor(1, 0);
                HLCD_voidDisplayStr((u8*)"FAN: OFF        ");
            }
        }

        L_u8Counter++;
        if(L_u8Counter >= 4)
        {
            L_u8Counter = 0;
        }

        _delay_ms(8);
    }
}
