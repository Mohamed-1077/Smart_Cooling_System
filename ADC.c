/*
 * ADC.c
 *
 *  Created on: Nov 18, 2026
 *      Author: mt819
 */
#include <avr/io.h>
#include "../../LIB/STd_Types.h"
#include "../../LIB/Bit_Math.h"
#include "ADC.h"

// تهيئة الـ ADC (تفعيل الـ ADC واختيار مرجع الجهد AVCC ومعدل التقسيم Prescaler)
void MADC_voidInit(void)
{
    // 1. اختيار مرجع الجهد AVCC (وضع REFS0 = 1, REFS1 = 0 على مسجلة ADMUX)
    SET_BIT(ADMUX, REFS0);
    CLR_BIT(ADMUX, REFS1);

    // 2. ضبط النتيجة لتكون جهة اليمين (Right Adjust) لقراءة الـ 10 بت كاملة
    CLR_BIT(ADMUX, ADLAR);

    // 3. ضبط الـ Prescaler على 64 (لتناسب تردد 8MHz والحصول على تردد تشغيل آمن للـ ADC)
    SET_BIT(ADCSRA, ADPS2);
    SET_BIT(ADCSRA, ADPS1);
    CLR_BIT(ADCSRA, ADPS0);

    // 4. تفعيل دائرة الـ ADC (Peripheral Enable)
    SET_BIT(ADCSRA, ADEN);
}

// دالة قراءة القيمة الرقمية من قناة محددة
u16 MADC_u16GetChannelReading(u8 A_u8ChannelId)
{
    // التأكد من عدم تجاوز رقم القناة المسموح به (0 إلى 7) وتطهير أول 5 بتات في ADMUX
    A_u8ChannelId &= 0x07;
    ADMUX &= 0xE0;          // مسح الأجزاء الخاصة بالقناة القديمة
    ADMUX |= A_u8ChannelId; // دمج رقم القناة الجديدة

    // بدء التحويل (Start Conversion)
    SET_BIT(ADCSRA, ADSC);

    // الانتظار حتى ينتهي التحويل (الاستعلام عن علم انتهاء التحويل ADIF باستخدام READ_BIT)
    while(READ_BIT(ADCSRA, ADIF) == 0);

    // تصفير علم التحويل عن طريق كتابة 1 عليه (Clear Flag)
    SET_BIT(ADCSRA, ADIF);

    // إرجاع النتيجة المكونة من 10 بت (الدمج بين ADCL و ADCH)
    return ADC;
}

