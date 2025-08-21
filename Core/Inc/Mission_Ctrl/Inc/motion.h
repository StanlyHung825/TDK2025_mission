/*
 * motion.h
 *
 *  Created on: Mar 16, 2025
 *      Author: stanly
 */

#ifndef INC_MOTION_H_
#define INC_MOTION_H_

#ifdef __cplusplus
extern "C" {
#endif

// Basic motion control initialization
void motion_init(void);
void motion_initial_pose(void);
void servo_refresh_angle(void);
// Add your own new motion control functions here

/* Example:
void new_motion_function(void);
*/

#ifdef __cplusplus
}
#endif



#endif /* INC_MOTION_H_ */
