#include "stm32f10x.h"                  // Device header"
#include "Delay.h"
#include "Serial.h"
#include "MPU9250.h"
#include "inv_mpu.h"
#include "lky_9250.h"
#include "Timer.h"

unsigned char a[1];
float pitch,roll,yaw;//欧拉角
short data[3];//加速度原始数据
float data2[3];//加速度处理后的数据
int state_x,state_y,state_z;//加速度计的校准值
float state_p,state_r,state_ya;//欧拉角的校正值
int  countx , county, countz;//速度滤波的计数参数
float last_vx,last_vy,last_vz;//上一次的速度值
float last_sx,last_sy,last_sz;//上一次的路程值


struct V v;//速度
struct S s;//路程



int main(void)
{
	
	delay_init();
	Serial_Init();
	mpu_dmp_init();
	Timer_Init();
	
	//得到欧拉角与加速度的矫正参考值
	start_correction_oula();
  start_correction_accel();
	
	while(1)
	{
		//数据获取
		//mpu_get_accel_fsr(a);
	  mpu_dmp_get_correction_data(&pitch,&roll,&yaw);//获取欧拉角矫正静态误差之后的值，并消除动态误差
	  MPU_Get_Accelerometer(&data[0],&data[1],&data[2]);//获取加速度原始数据
		
		//数据处理（消除静态误差以及动态误差单位转换以及重力消除）
	  lky_accel(data[0],data[1],data[2],2.0,data2);
		
		//accel_test();
	  //printf("%d\n",a[0]);
		//printf("pitch:%0.4f\troll:%0.4f\tyaw:%0.4f\n",pitch,roll,yaw);
		//printf("ax:%0.4f\tay:%0.4f\taz:%0.4f\n",(int)data2[0]*100,data2[1],data2[2]);
  //	printf("ax:%d\tay:%d\taz:%d\n",(int)data2[0]*100,(int)data2[1]*100,(int)data2[2]*100);
		//printf("ax:%d\tay:%d\taz:%d\n",data[0],data[1],data[2]);
		//printf("%0.4f\t%0.4f\t%0.4f\n",v.vx,v.vy,v.vz);
	//	printf("sx:%0.4f\tsy:%0.4f\tsz:%0.4f\n",s.sx,s.sy,s.sz);
		//printf("pitch:%0.4f\troll:%0.4f\tyaw:%0.4f\tax:%0.4f\tay:%0.4f\taz:%0.4f\n",pitch,roll,yaw,data2[0],data2[1],data2[2]);
	

	}
	
}

void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
	
		accel_inter();

		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}




