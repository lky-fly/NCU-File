#ifndef LKY
#define LKY


#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "inv_mpu.h"
#include "dmpKey.h"
#include "dmpmap.h"
#include "inv_mpu_dmp_motion_driver.h"
#include "MPU9250.h"
#include "Delay.h"


#define DT 0.001
#define q30  1073741824.0f

struct V{
	float vx;
	float vy;
	float vz;
};
	
struct S{
	float sx;
	float sy;
	float sz;
};

extern float state_p,state_r,state_ya;//欧拉角的校正值
extern struct V v;
extern struct S s;
extern short data[3];//加速度原始数据
extern float last_sx,last_sy,last_sz;
extern int  countx , county, countz;
extern float data2[3];
extern float pitch,roll,yaw;
extern int state_x,state_y,state_z;//加速度计的校准值
extern float last_vx,last_vy,last_vz;



void lky_accel(short ax,short ay,short az,float range,float *data);
void start_correction_accel(void);//消除重力加速度的静态误差
void start_correction_oula(void);//消除欧拉角大的静态误差
void accel_inter(void);//积分函数
void movement_end(float* data);//速度滤波
void accel_test(void);//矫正后的原始数据
u8 mpu_dmp_get_correction_data(float *pitch,float *roll,float *yaw);



#endif

