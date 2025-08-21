/*
 * motion.cpp
 *
 *  Created on: Mar 16, 2025
 *      Author: stanly
 */

#include "motion.h"

#include "stm32f4xx_hal.h"
#include "Servo.h"
#include "cmsis_os.h"

/* extern the timer variables here */
/* extern variable */ 

/* extern variable */

/* servo declaration */
/* Servo Servo_name(&HTIMx, Channel); */

/* servo declaration */

/* variable */
/* Declare your own Servo angle variable*/
/* int servo_angle; */
/* variable */

void motion_init(void){
    // Servo_name.init();
}

void motion_initial_pose(void){
    // Set initial servo angles
    // Servo_name.setAngle(initial_angle);
}

void servo_refresh_angle(void){
    // Servo_name.setAngle(new_angle);
}

/* Example:
void new_motion_function(void){
    Servo_name.setAngle(desired_angle);
    osDelay(100);                           //osDelay 是 FreeRTOS 的延时函数，可以直接使用且不影響其他程式進程
}
*/
