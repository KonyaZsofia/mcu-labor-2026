/*
 * display.c
 *
 *  Created on: Dec 5, 2026
 *      Author: ZenBook
 */


#include "display.h"
#include "OLED.h"
#include <stdio.h>
#include <string.h>

#define BAR_WIDTH 118U

static uint8_t first_update = 1U;
static uint16_t last_seconds = 0;
static uint16_t last_set_seconds = 0;
static CountdownState_t last_state;

void Display_Init(void)
{
	OLED_Init();
	first_update = 1U;
}

void Display_Update(const Countdown_t *timer)
{
	uint16_t seconds = Countdown_GetRemainingSeconds(timer);
	char time_text[16];
	char *status_text;
	uint8_t bar_width = 0;

	if (!first_update &&
	    seconds == last_seconds &&
	    timer->set_seconds == last_set_seconds &&
	    timer->state == last_state)
	{
	    return;
	}
	 snprintf(time_text, sizeof(time_text),
	             "%02u:%02u",
	             (unsigned int)(seconds / 60U),
	             (unsigned int)(seconds % 60U));

	 switch (timer->state)
	     {
	         case COUNTDOWN_SETTING:
	             status_text = "SET TIME";
	             break;

	         case COUNTDOWN_RUNNING:
	             status_text = "RUNNING";
	             break;

	         case COUNTDOWN_PAUSED:
	             status_text = "PAUSED";
	             break;

	         case COUNTDOWN_FINISHED:
	             status_text = "TIME IS UP!";
	             break;

	         default:
	             status_text = "UNKNOWN";
	             break;
	     }
	 if(timer->set_seconds > 0U)
	 {
		 bar_width = (uint8_t)(((uint32_t)seconds * BAR_WIDTH) / timer->set_seconds);

	 }
	 OLED_Fill(BLACK);
	 OLED_SetCursor(19, 0);
	 OLED_WriteString("DIGITAL TIMER",Font_7x10, WHITE);
	 OLED_SetCursor(24, 17);
	 OLED_WriteString(time_text, Font_16x26, WHITE);
	 OLED_DrawRectangle(4, 46, 123, 51, WHITE);
	 if (bar_width > 0U)
	     {
	         for (uint8_t y = 47; y <= 50; y++)
	         {
	             OLED_DrawLine(5, y,
	                           4 + bar_width, y,
	                           WHITE);
	         }
	     }
	 uint8_t status_x =
	         (uint8_t)((128U -
	                    strlen(status_text) * 6U) / 2U);

	     OLED_SetCursor(status_x, 55);
	     OLED_WriteString(status_text,
	                      Font_6x8, WHITE);

	     OLED_UpdateScreen();

	     last_seconds = seconds;
	        last_set_seconds = timer->set_seconds;
	        last_state = timer->state;

	        first_update = 0U;







}
