#include "main.h"
#include "string.h"
#include "freertos.h"
#include "task.h"
#include "math.h"
#include "detect_task.h"
#include "Odometry_task.h"
#include "Wheel_Odometry.h"
void Odometry_task(void const * argument){


	while(1)  
	{
		update_odometry();
		
		vTaskDelay(10);
	}
}