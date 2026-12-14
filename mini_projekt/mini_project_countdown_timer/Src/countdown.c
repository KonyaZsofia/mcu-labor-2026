/*
 * countdown.c
 *
 *  Created on: Dec 5, 2026
 *      Author: ZenBook
 */

#include "countdown.h"
#include "buttons.h"

void Countdown_Init(Countdown_t *timer, uint16_t seconds, uint32_t now)
{
	timer->state = COUNTDOWN_SETTING;
	timer->set_seconds = seconds;
	timer->remaining_ticks = (uint32_t)seconds * TICKS_PER_SECOND;
	timer->last_tick = now;


}
void Countdown_Update(Countdown_t *timer, uint16_t selected_seconds, uint8_t events, uint32_t now)
{
	if(events & BUTTON_RESET)
	{
		Countdown_Init(timer, selected_seconds, now);
		return;
	}

	switch(timer->state)
	{
	case COUNTDOWN_SETTING:
		timer->set_seconds = selected_seconds;
		timer->remaining_ticks = (uint32_t)selected_seconds * TICKS_PER_SECOND;
		if(events & BUTTON_START)
		{
			timer->last_tick = now;
			timer->state = COUNTDOWN_RUNNING;
		}
		break;
	case COUNTDOWN_RUNNING:
	{
		uint32_t elapsed = now - timer->last_tick;
		timer->last_tick = now;
		if(elapsed >= timer->remaining_ticks)
		{
			timer->remaining_ticks = 0;
			timer->state = COUNTDOWN_FINISHED;
		}
		 else
		            {
		                timer->remaining_ticks -= elapsed;

		                if (events & BUTTON_PAUSE)
		                {
		                    timer->state = COUNTDOWN_PAUSED;
		                }
		            }

		            break;
		 }
	case COUNTDOWN_PAUSED:

	            if (events & BUTTON_PAUSE)
	            {
	                timer->last_tick = now;
	                timer->state = COUNTDOWN_RUNNING;
	            }

	            break;

	case COUNTDOWN_FINISHED:
		break;

	}
}


uint16_t Countdown_GetRemainingSeconds(const Countdown_t *timer)
{
	return (uint16_t)((timer->remaining_ticks + TICKS_PER_SECOND - 1U) / TICKS_PER_SECOND);

}


