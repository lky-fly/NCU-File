#include "lky_9250.h"

void lky_accel(short ax,short ay,short az,float range,float *data)
{	
	   //先消除静态误差
	  if(state_x>0)
		{
			data[0]=((ax-state_x));//*range*9.8/32767.0)+9.8*sin((pitch/180)*3.1415926)+0.4;
			
		}else{
			
			data[0]=((ax+state_x));//*range*9.8/32767.0)+9.8*sin((pitch/180)*3.1415926)+0.4;
		}
		  if(state_y>0)
		{
			data[1]=((ay-state_y));//*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*sin((roll/180)*3.1415926);
		}else{
			
			data[1]=((ay+state_y));//*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*sin((roll/180)*3.1415926);
		}
		  if(state_z>0)
		{
			data[2]=((az-state_z));//*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*cos((roll/180)*3.1415926)-1.7;
		}else{
			
			data[2]=((az+state_z));//*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*cos((roll/180)*3.1415926)-1.7;
		}
		
			//将微笑的动态干扰过滤
		if(data[0]>-100&&data[0]<100)
		{
			data[0]=0;
		}
		if(data[1]>-100&&data[1]<100)
		{
			data[1]=0;
		}
		if(data[2]>-100&&data[2]<100)
		{
			data[2]=0;
		}
		
		//单位转换以及重力消除
		data[0]=data[0]*range*9.8/32767.0+9.8*sin((pitch/180)*3.1415926);
		data[1]=data[1]*range*9.8/32767.0-9.8*cos((pitch/180)*3.1415926)*sin((roll/180)*3.1415926);
		data[2]=data[2]*range*9.8/32767.0-9.8*cos((pitch/180)*3.1415926)*cos((roll/180)*3.1415926)-1.8;
	
		//将微笑的动态干扰过滤
		if(data[0]>-0.2&&data[0]<0.2)
		{
			data[0]=0;
		}
		if(data[1]>-0.2&&data[1]<0.2)
		{
			data[1]=0;
		}
		if(data[2]>-0.2&&data[2]<0.2)
		{
			data[2]=0;
		}
		
//		data[0]=((ax)*range*9.8/32767.0)+9.8*sin((pitch/180)*3.1415926);
//	
//		data[1]=((ay)*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*sin((roll/180)*3.1415926);
//	
//		data[2]=((az)*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*cos((roll/180)*3.1415926);

}


void start_correction_accel(void)
{

	unsigned int count1=0;//均值滤波的次数
	do{
		
		MPU_Get_Accelerometer(&data[0],&data[1],&data[2]);//得到加速度计原始值
		state_x=state_x+data[0];
		state_y=state_y+data[1];
	 // state_z=state_z+data[2];
		count1++;
		
	}while(count1!=0x400);
	
	state_x=state_x>>10;
	state_y=state_y>>10;
	//state_z=state_z>>10;
	
}

void start_correction_oula(void)
{
	float pi,ro,ya;
	
		unsigned int count2=0;//均值滤波的次数
	do{
	
		
		mpu_dmp_get_data(&pi,&ro,&ya);
		state_p=state_p+pi;
		state_r=state_r+ro;
	  state_y=state_y+ya;
		count2++;
		
	}while(count2!=0x400);
	
	state_p=state_p/1024;
	state_r=state_r/1024;
	state_y=state_y/1024;
	
}

void accel_inter(void)
{
	
//	if(((data2[0]>-0.25&&data2[0]<0.25)&&(data2[1]>-0.25&&data2[1]<0.25)&&(data2[2]>-0.25&&data2[2]<0.25)))
//	{
//		data2[0]=0;
//		data2[1]=0;
//		data2[2]=0;
//	}
		
	  v.vx=last_vx+data2[0]*DT;
  	v.vy=last_vy+data2[1]*DT;
	  v.vz=last_vz+data2[2]*DT;
	
		last_vx=v.vx;
		last_vy=v.vy;
		last_vz=v.vz;
	
	  movement_end(data2);
  	s.sx=last_sx+v.vx*DT;
	  s.sy=last_sy+v.vy*DT;
	  s.sz=last_sz+v.vz*DT;
    last_sx=s.sx;
		last_sy=s.sy;
		last_sz=s.sz;
	
}


void movement_end(float* data)
{
	
	
	if(data[0]==0)
	{
    countx++;
	}else{
		
		countx=0;
	}
	if(countx>=25)
	{
		v.vx=0;
	}
	
	if(data[1]==0)
	{
    county++;
	}else{
		
		county=0;
	}
	if(county>=25)
	{
		v.vy=0;
	}
	
	if(data[2]==0)
	{
    countz++;
	}else{
		
		countz=0;
	}
	if(countz>=25)
	{
		v.vz=0;
	}
	
	
}

void accel_test(void)
{
	 if(state_x>0)
		{
			data[0]=((data[0]-state_x));//*range*9.8/32767.0)+9.8*sin((pitch/180)*3.1415926)+0.4;
			
		}else{
			
			data[0]=((data[0]+state_x));//*range*9.8/32767.0)+9.8*sin((pitch/180)*3.1415926)+0.4;
		}
		  if(state_y>0)
		{
			data[1]=((data[1]-state_y));//*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*sin((roll/180)*3.1415926);
		}else{
			
			data[1]=((data[1]+state_y));//*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*sin((roll/180)*3.1415926);
		}
		  if(state_z>0)
		{
			data[2]=((data[2]-state_z));//*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*cos((roll/180)*3.1415926)-1.7;
		}else{
			
			data[2]=((data[2]+state_z));//*range*9.8/32767.0)-9.8*cos((pitch/180)*3.1415926)*cos((roll/180)*3.1415926)-1.7;
		}
		
		//将微笑的动态干扰过滤
		if(data[0]>-100&&data[0]<100)
		{
			data[0]=0;
		}
		if(data[1]>-100&&data[1]<100)
		{
			data[1]=0;
		}
		if(data[2]>-100&&data[2]<100)
		{
			data[2]=0;
		}
}



u8 mpu_dmp_get_correction_data(float *pitch,float *roll,float *yaw)
{
	float q0=1.0f,q1=0.0f,q2=0.0f,q3=0.0f;
	unsigned long sensor_timestamp;
	short gyro[3], accel[3], sensors;
	unsigned char more;
	long quat[4]; 
	if(dmp_read_fifo(gyro, accel, quat, &sensor_timestamp, &sensors,&more))return 1;	 
	
	if(sensors&INV_WXYZ_QUAT) 
	{
		q0 = quat[0] / q30;	//q30格式转换为浮点数
		q1 = quat[1] / q30;
		q2 = quat[2] / q30;
		q3 = quat[3] / q30; 
		//计算得到俯仰角/横滚角/航向角
		if(state_p>0)
		{
			*pitch = (asin(-2 * q1 * q3 + 2 * q0* q2)* 57.3)-state_p;	// pitch
		}else{
		
      *pitch = (asin(-2 * q1 * q3 + 2 * q0* q2)* 57.3)+state_p;
		}
		
		if(state_r>0)
		{
			*roll  = (atan2(2 * q2 * q3 + 2 * q0 * q1, -2 * q1 * q1 - 2 * q2* q2 + 1)* 57.3)-state_r;
			
		}else{
		
      *roll  = (atan2(2 * q2 * q3 + 2 * q0 * q1, -2 * q1 * q1 - 2 * q2* q2 + 1)* 57.3)+state_r;
		}
		
		if(state_ya>0)
		{
			*yaw   = (atan2(2*(q1*q2 + q0*q3),q0*q0+q1*q1-q2*q2-q3*q3) * 57.3)-state_ya;
			
		}else{

			*yaw   = (atan2(2*(q1*q2 + q0*q3),q0*q0+q1*q1-q2*q2-q3*q3) * 57.3)+state_ya;
		
		}
		
		
		//消除角度的动态误差
		if(*pitch>-1&&*pitch<1)
		{
			*pitch=0;
		}
		
		if(*roll>-1&&*roll<1)
		{
			*roll=0;
		}
		
		if(*yaw>-1&&*yaw<1)
		{
			*yaw=0;
		}
		
//		*pitch = (asin(-2 * q1 * q3 + 2 * q0* q2)* 57.3);	// pitch
//		*roll  = atan2(2 * q2 * q3 + 2 * q0 * q1, -2 * q1 * q1 - 2 * q2* q2 + 1)* 57.3;	// roll
//		*yaw   = atan2(2*(q1*q2 + q0*q3),q0*q0+q1*q1-q2*q2-q3*q3) * 57.3;	//yaw
	}else return 2;
	return 0;
}





