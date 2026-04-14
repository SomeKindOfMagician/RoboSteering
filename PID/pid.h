/*
 * pid.h
 *
 *  Created on: Apr 9, 2026
 *      Author: sito
 */

#ifndef SRC_PID_H_
#define SRC_PID_H_

typedef struct{
	float P;
	float I;
	float D;
	float dT;

	float out;
	float SP;
	float prev_error;
	float pp_error;
}PID;


void calculate_response(PID *reg,float value);


#endif /* SRC_PID_H_ */
