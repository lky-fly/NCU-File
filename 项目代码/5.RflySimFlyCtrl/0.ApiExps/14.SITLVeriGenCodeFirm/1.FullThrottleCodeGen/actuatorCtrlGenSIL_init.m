clear
clc

%Constant value
RAD2DEG = 57.2957795;
DEG2RAD = 0.0174533;
%throttle when UAV is hovering
THR_HOVER = 0.5;

%% control parameter
%Attitude PID parameters
Kp_PITCH_ANGLE = 6.5;
Kp_PITCH_AngleRate = 0.08;
Ki_PITCH_AngleRate = 0.12;
Kd_PITCH_AngleRate = 0.001;
Kp_ROLL_ANGLE = 6.5;
Kp_ROLL_AngleRate = 0.08;
Ki_ROLL_AngleRate = 0.12;
Kd_ROLL_AngleRate = 0.001;

Kp_YAW_AngleRate = 0.5;
Ki_YAW_AngleRate = 0.01;
Kd_YAW_AngleRate = 0.00;
%Position PID parameters
Kpxp = 1.0;
Kpyp = 1.0;
Kpzp = 1.0;
Kvxp = 1.8; Kvxi = 0.1; Kvxd = 0.01;
Kvyp = 1.8; Kvyi = 0.1; Kvyd = 0.01;
Kvzp = 1.0; Kvzi = 0.2; Kvzd = 0.005;
%integral saturation
Saturation_I_RP_Max = 0.3;
Saturation_I_RP_Min = -0.3;
Saturation_I_Y_Max = 0.2;
Saturation_I_Y_Min = -0.2;
Saturation_I_ah = 1;
Saturation_I_az = 2;

%max control angle,default 35deg
MAX_CONTROL_ANGLE_ROLL = 15;
MAX_CONTROL_ANGLE_PITCH  = 15;
%max control angle rate,rad/s 
MAX_CONTROL_ANGLE_RATE_PITCH = 5;
MAX_CONTROL_ANGLE_RATE_ROLL = 5;
MAX_CONTROL_ANGLE_RATE_Y = 5;
%Maximum control speed, m/s
MAX_CONTROL_VELOCITY_XY = 2;
MAX_CONTROL_VELOCITY_Z = 1;
%Throttle amplitude
MAX_MAN_THR = 0.9;
MIN_MAN_THR = 0.05;