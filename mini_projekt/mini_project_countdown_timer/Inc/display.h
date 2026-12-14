/*
 * display.h
 *
 *  Created on: Dec 5, 2026
 *      Author: ZenBook
 */

#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "countdown.h"

void Display_Init(void);
void Display_Update(const Countdown_t *timer);

#endif /* DISPLAY_H_ */
