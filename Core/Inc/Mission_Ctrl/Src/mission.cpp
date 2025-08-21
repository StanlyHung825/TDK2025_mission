/*
 * mission.cpp
 *
 *  Created on: Mar 2, 2025
 *      Author: stanly
 */


#include "mission.h"

#include "motion.h"
#include "stm32f4xx_hal.h"
#include "Servo.h"
#include "cmsis_os.h"


/* extern variable */
extern int32_t mission_type;
extern int32_t mission_status;
extern int32_t task_created;
/* extern variable */

void mission_init(void){                            // Initialize mission control
    motion_init();
}

void mission_initial_pose(void* pvParameters){
    // Set initial pose for the mission
    /* Example:
     * motion_initial_pose();
     */
}

/* All new mission should follow this format:
 * Format:
 * void robot_start_1(void* pvParameter){
 *     mission_status = 0 + 10*mission_type;
 *
 *     // Add motion here
 *     air_pump_on();
 *     back_out_start_pos();
 *     // Add motion here
 *
 *     mission_status = 1 + 10*mission_type;
 *     task_created = 0;
 *     vTaskDelete(NULL);  // Delete current task when mission is complete
 * }
 */
