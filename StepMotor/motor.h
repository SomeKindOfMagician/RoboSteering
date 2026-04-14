/*
 * motor.h
 *
 *  Created on: Mar 16, 2026
 *      Author: sito
 */

#ifndef SRC_MOTOR_H_
#define SRC_MOTOR_H_
#include <stdint.h>
struct motor {
	uint8_t stop;
	uint8_t enable;
	uint16_t full_rotation;

	float position;
	float direction;

	float microstep;
	float target_speed;
	float accel;

	uint32_t clock_frequency;
	float acc_psc;
	float psc;

	uint32_t acc_counter;
	uint32_t counter;
	float act_speed;

};

void recalculate_motor_values(struct motor* mot);
void change_microstep(struct motor* mot,uint8_t micro_index);
void move_motor(struct motor* mot,GPIO_TypeDef *port, uint16_t pin);

#endif /* SRC_MOTOR_H_ */
