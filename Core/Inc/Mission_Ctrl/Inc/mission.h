/*
 * mission.h
 *
 *  Created on: Mar 2, 2025
 *      Author: stanly
 */

#ifndef INC_MISSION_H_
#define INC_MISSION_H_

#ifdef __cplusplus
extern "C" {
#endif

// Mission control functions
void mission_init(void);                            // Initialize mission control
void mission_initial_pose(void* pvParameters);      // Set initial pose for the mission

/*Example:
void robot_start_1(void* pvParameter);
*/

#ifdef __cplusplus
}
#endif


#endif /* INC_MISSION_H_ */
