/*
 * buttons.h
 *
 *  Created on: Dec 5, 2026
 *      Author: ZenBook
 */

#ifndef BUTTONS_H_
#define BUTTONS_H_
#include "main.h"

#define BUTTON_NONE   0U
#define BUTTON_START  (1U << 0)
#define BUTTON_PAUSE  (1U << 1)
#define BUTTON_RESET  (1U << 2)

void Buttons_Init(void);
uint8_t Buttons_Read(void);


#endif /* BUTTONS_H_ */
