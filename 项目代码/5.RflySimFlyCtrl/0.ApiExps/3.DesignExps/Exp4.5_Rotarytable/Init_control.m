
% 俯仰
Kp_PITCH_ANGLE = 5;
Kp_PITCH_AngleRate = 0.1;
Ki_PITCH_AngleRate = 0.05;
Kd_PITCH_AngleRate = 0.0001;

% 滚转
Kp_ROLL_ANGLE = 5;
Kp_ROLL_AngleRate = 0.1;
Ki_ROLL_AngleRate = 0.05;
Kd_ROLL_AngleRate = 0.0001;

% 偏航
Kp_YAW_ANGLE = 2;
Kp_YAW_AngleRate = 0.1;
Ki_YAW_AngleRate = 0.01;
Kd_YAW_AngleRate = 0.00;

% 积分饱和
Saturation_I_RP_Max = 0.2;
Saturation_I_RP_Min = -0.2;
Saturation_I_Y_Max = 0.1;
Saturation_I_Y_Min = -0.1;

% 最大角速率限制, rad/s 
MAX_CONTROL_ANGLE_RATE_PITCH = 5;
MAX_CONTROL_ANGLE_RATE_ROLL = 5;
MAX_CONTROL_ANGLE_RATE_YAW = 3;

% 启动模型
Rotarytable_Quadrotor_Control



