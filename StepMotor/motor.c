/*
 * motor.c
 *
 *  Created on: Mar 16, 2026
 *      Author: sito
 */
#include "stm32f4xx_hal.h"
#include "motor.h"
#define MICRO1 0.125
#define MICRO2 0.0625
#define MICRO3 0.03125
#define MICRO4 0.015625

void change_direction(struct motor* mot,GPIO_TypeDef *dir_port, uint16_t dir_pin)
{
	mot->stop=1;
	mot->act_speed = 1;
	recalculate_motor_values(mot);
	if(mot->direction==1)
	{
		mot->direction= -1.0;
		HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_SET);
	}
	else
	{
		mot->direction=	1.0;
		HAL_GPIO_WritePin(dir_port, dir_pin, GPIO_PIN_RESET);
	}
	mot->stop=0;
}

void recalculate_motor_values(struct motor* mot)
{
	if(mot->act_speed > 1000)
	{
		mot->act_speed = 1000;
	}
	mot->psc = mot->clock_frequency/mot->act_speed * mot->microstep;
	mot->acc_psc= mot->clock_frequency/mot->accel * mot->microstep;
}

void change_microstep(struct motor* mot,uint8_t micro_index)
{
	switch(micro_index)
	{
	case 0:
		mot->microstep=MICRO1;
	case 1:
		mot->microstep=MICRO2;
	case 2:
		mot->microstep=MICRO3;
	case 3:
		mot->microstep=MICRO4;
	default:
		mot->microstep=MICRO1;
	}
}

void move_motor(struct motor* mot,GPIO_TypeDef *port, uint16_t pin)
{
	if((mot->counter> mot->psc + 1))
	{
		HAL_GPIO_WritePin(port,pin ,SET);
		HAL_GPIO_WritePin(port,pin,RESET);
		mot->counter = 0;
		mot->position = mot->position + mot->microstep*mot->direction;
	}
	mot->counter++;

	if((mot->acc_counter > mot->acc_psc + 1))
	{
		if(mot->act_speed < mot->target_speed)
		{
			mot->act_speed++;
			recalculate_motor_values(mot);
			mot->acc_counter = 0;
		}

		if(mot->act_speed > mot->target_speed)
		{
			mot->act_speed--;
			recalculate_motor_values(mot);
			mot->acc_counter = 0;
		}

	}
	mot->acc_counter++;
}
