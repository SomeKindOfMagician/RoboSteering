/*
 * pid.c
 *
 *  Created on: Apr 9, 2026
 *      Author: sito
 */

#include "pid.h"
float response = 0;



void calculate_response(PID *reg,float value)
{
	float error  = 0;
	error = reg->SP-value;

	response = error*reg->P;
	response = response + reg->P*error*reg->dT/reg->I;
	response = response + reg->P*reg->D*(error-2*reg->prev_error+reg->pp_error)/reg->dT;
	reg->out = response;
	reg->pp_error = reg->prev_error;
	reg->prev_error = error;
}
