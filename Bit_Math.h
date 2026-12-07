/*
 * BIT_MATH.h
 *
 *  Created on: Aug 5, 2026
 *      Author: mt819
 */

#ifndef LIB_Bit_Math_H_
#define LIB_Bit_Math_H_

#define SET_BIT(reg,bit)  ((reg) |= (1<<bit))
#define TOG_BIT(reg,bit)  ((reg) ^= (1<<bit))
#define CLR_BIT(reg,bit)  ((reg) &= ~(1<<bit))
#define READ_BIT(REG,BIT)   (((REG) >> (BIT)) & 1)

#endif
