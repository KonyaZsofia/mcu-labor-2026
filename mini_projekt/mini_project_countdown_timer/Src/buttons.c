/*
 * buttons.c
 *
 *  Created on: Dec 5, 2026
 *      Author: ZenBook
 */

#include "buttons.h"
#define DEBOUNCE_MS 30U
#define BUTTON_COUNT 3U

typedef struct
{
	GPIO_TypeDef *port;
	    uint16_t pin;

	    GPIO_PinState last_raw;
	    GPIO_PinState stable_state;

	    uint32_t last_change;
	    uint8_t event;
}Button_t;

static Button_t buttons[BUTTON_COUNT] =
{
    {
        .port = BTN_START_GPIO_Port,
        .pin = BTN_START_Pin,
        .event = BUTTON_START
    },
    {
        .port = BTN_PAUSE_GPIO_Port,
        .pin = BTN_PAUSE_Pin,
        .event = BUTTON_PAUSE
    },
    {
        .port = BTN_RESET_GPIO_Port,
        .pin = BTN_RESET_Pin,
        .event = BUTTON_RESET
    }
};

void Buttons_Init(void)
{
	uint32_t now = HAL_GetTick();
	for (uint8_t i = 0; i < BUTTON_COUNT; i++)
	{
		buttons[i].last_raw =
		            HAL_GPIO_ReadPin(buttons[i].port,
		                             buttons[i].pin);

		        buttons[i].stable_state =
		            buttons[i].last_raw;

		        buttons[i].last_change = now;

	}

}

uint8_t Buttons_Read(void)
{
	uint8_t events = BUTTON_NONE;
	uint32_t now = HAL_GetTick();

	for(uint8_t i = 0; i < BUTTON_COUNT; i ++)
	{
		GPIO_PinState raw =
		            HAL_GPIO_ReadPin(buttons[i].port,
		                             buttons[i].pin);
		if (raw != buttons[i].last_raw)
		        {
		            buttons[i].last_raw = raw;
		            buttons[i].last_change = now;
		        }if ((now - buttons[i].last_change)
		                >= DEBOUNCE_MS)
		        {
		            if (raw != buttons[i].stable_state)
		            {
		                buttons[i].stable_state = raw;


		                if (raw == GPIO_PIN_SET)
		                {
		                    events |= buttons[i].event;
		                }
		            }
		        }
		    }

		    return events;
		}



