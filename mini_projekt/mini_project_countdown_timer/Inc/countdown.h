/*
 * countdown.h
 *
 *  Created on: Dec 5, 2026
 *      Author: ZenBook
 */

#ifndef COUNTDOWN_H_
#define COUNTDOWN_H_

#include <stdint.h>
#define TICKS_PER_SECOND 100U

typedef enum
{
	COUNTDOWN_SETTING,
	    COUNTDOWN_RUNNING,
	    COUNTDOWN_PAUSED,
	    COUNTDOWN_FINISHED
} CountdownState_t;

typedef struct
{
	CountdownState_t state;
	uint16_t set_seconds;
	uint32_t remaining_ticks;
	uint32_t last_tick;
} Countdown_t;
void Countdown_Init(Countdown_t *timer,
                    uint16_t seconds,
                    uint32_t now);

void Countdown_Update(Countdown_t *timer,
                      uint16_t selected_seconds,
                      uint8_t events,
                      uint32_t now);

uint16_t Countdown_GetRemainingSeconds(
    const Countdown_t *timer);


#endif /* COUNTDOWN_H_ */
