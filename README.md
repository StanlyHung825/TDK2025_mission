# TDK2025 Mission Project

This project is designed for STM32 microcontrollers and provides a modular framework for robotics missions and motion control using micro-ROS for mission command and status communication. The system uses FreeRTOS for task management and implements a mission control architecture that responds to external commands.

## File Structure

```
TDK2025_mission/
├── Core/
│   ├── Inc/
│   │   ├── Control_Lib/              # Hardware control libraries
│   │   │   ├── chassis_ctrl/         # Chassis movement control
│   │   │   ├── motor_ctrl/           # Motor control (speed, direction)
│   │   │   └── servo_ctrl/           # Servo motor control
│   │   ├── Mission_Ctrl/             # Mission and motion logic
│   │   │   ├── Inc/
│   │   │   │   ├── mission.h         # Mission function declarations
│   │   │   │   └── motion.h          # Motion function declarations
│   │   │   └── Src/
│   │   │       ├── mission.cpp       # Mission implementations
│   │   │       └── motion.cpp        # Motion implementations
│   │   └── uros/                     # Micro-ROS integration
│   │       ├── config.h              # ROS configuration
│   │       ├── uros_init.h           # uROS initialization
│   │       └── uros_init.cpp         # uROS implementation
│   ├── Src/
│   │   ├── main_program/
│   │   │   └── rtos-main.c           # Main RTOS task entry point
│   │   └── ...                       # HAL and system files
├── micro_ros_stm32cubemx_utils/      # Micro-ROS utilities and examples
└── ...
```

## How to Add a New Mission

**Missions are added by modifying existing files, not creating new ones.** Follow this process:

### 1. Define Your Mission Function
In `Core/Inc/Mission_Ctrl/Src/mission.cpp`, add your mission function following this format:

```cpp
void robot_start_1(void* pvParameter){
    mission_status = 0 + 10*mission_type;  // Set status: working

    // Add your mission logic here
    air_pump_on();
    back_out_start_pos();
    servo_refresh_angle();
    // Add more motion calls as needed

    mission_status = 1 + 10*mission_type;  // Set status: completed
    task_created = 0;
    vTaskDelete(NULL);  // Delete current task when mission is complete
}
```

### 2. Declare the Function
In `Core/Inc/Mission_Ctrl/Inc/mission.h`, add the function declaration:

```cpp
void robot_start_1(void* pvParameter);
```

### 3. Register in Mission Control
In `Core/Inc/uros/uros_init.cpp`, add your mission case to the `mission_control()` function:

```cpp
void mission_control(void) {
  switch(mission_type) {
    case 1:
      if(!task_created){
        xTaskCreate(robot_start_1, "Robot_Start_1", 256, NULL, osPriorityNormal, NULL);
        task_created = 1;
      }
      break;
    // Add more cases here...
  }
}
```

### 4. Mission Status Codes
- `mission_status = 0 + 10*mission_type`: Mission is running
- `mission_status = 1 + 10*mission_type`: Mission completed successfully
- `mission_status = 2 + 10*mission_type`: Mission failed (optional)

## How to Add Motion

**Motion functions are added by modifying the motion.cpp file:**

### 1. Define Motion Function
In `Core/Inc/Mission_Ctrl/Src/motion.cpp`:

```cpp
void new_motion_function(void){
    Servo_name.setAngle(desired_angle);
    osDelay(100);  // Use osDelay for non-blocking delays in FreeRTOS
}
```

### 2. Declare in Header
In `Core/Inc/Mission_Ctrl/Inc/motion.h`:

```cpp
void new_motion_function(void);
```

### 3. Initialize Hardware
In the `motion_init()` function, initialize your hardware:

```cpp
void motion_init(void){
    // Servo_name.init();
    // Initialize motors, servos, etc.
}
```

## How Does the Mission System Work?

### Mission Control Flow
1. **External Command**: Mission commands are received via micro-ROS subscriber (`robot/mission_cmd` topic)
2. **Mission Selection**: The `mission_control()` function uses a switch-case to select missions based on `mission_type`
3. **Task Creation**: Each mission runs as a separate FreeRTOS task
4. **Status Publishing**: Mission status is published via micro-ROS (`robot/mission_status` topic)
5. **Agent Management**: The system manages micro-ROS agent connection automatically

### Mission Judge System
The mission judge is implemented through:
- **Status Monitoring**: Mission status is tracked using global variables
- **ROS Communication**: Status is published to external systems for monitoring
- **Task Management**: Tasks are created/destroyed based on mission lifecycle
- **Agent Status**: Connection status with ROS agent is monitored

## How to Use the Control_Lib

### Motor Control
```cpp
#include "motor_ctrl.hpp"

// Initialize motor controller
MotorController motor1(&htim_encoder, &htim_pwm, TIM_CHANNEL_1, 
                       GPIOA, GPIO_PIN_5, kp, ki, kd);

motor1.init();                    // Initialize
motor1.setSpeed(100.0);          // Set speed in RPS
double current_speed = motor1.getSpeed();  // Get current speed
```

### Servo Control
```cpp
#include "Servo.h"

// Declare servo
Servo servo1(&htim, TIM_CHANNEL_1);

servo1.init();                   // Initialize
servo1.setAngle(90);            // Set angle in degrees
```

### Chassis Control
Use the chassis control library for coordinated movement of multiple motors/wheels.

## Development Guidelines

### Adding New Hardware
1. Add hardware initialization in `motion_init()`
2. Create control functions in `motion.cpp`
3. Declare functions in `motion.h`

### Mission Development
1. Follow the mission function template exactly
2. Use `osDelay()` for timing (FreeRTOS compatible)
3. Always set proper mission status codes
4. Delete task when mission completes

### ROS Integration
- Mission commands: `robot/mission_cmd` (std_msgs/Int32)
- Mission status: `robot/mission_status` (std_msgs/Int32)
- Configure ROS settings in `Core/Inc/uros/config.h`

## Building and Running

1. Open project in STM32CubeIDE
2. Build the project (make sure micro-ROS libraries are linked)
3. Flash to STM32F446RE
4. Start micro-ROS agent: `ros2 run micro_ros_agent micro_ros_agent serial --dev /dev/ttyACM0`
5. Send mission commands: `ros2 topic pub /robot/mission_cmd std_msgs/Int32 "data: 1"`
6. Monitor status: `ros2 topic echo /robot/mission_status`

---

For micro-ROS setup details, refer to `micro_ros_stm32cubemx_utils/README.md`.
