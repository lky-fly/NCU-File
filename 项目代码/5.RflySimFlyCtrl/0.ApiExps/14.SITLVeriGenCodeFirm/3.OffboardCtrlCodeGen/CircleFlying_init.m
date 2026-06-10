close all
clear

% 运行步长，频率的倒数
fixed_step_size = 1/30;

% PID参数
Pos_X_P=1.0;
Pos_X_I=0.0;
Pos_Y_P=1.0;
Pos_Y_I=0.0;
Pos_Z_P=1.0;
Pos_Z_I=0.0;
Yaw_P=1.0;
Yaw_I=0.1;
Saturation_I_ah=1.0;
MAX_YAW_RATE=1.0;
% 动捕室内场景
MAX_POS_ERR = 1;

% 追踪圆环参数
Circle_P = 4.0;
Circle_I = 0.5;
Circle_Speed = 1;

% 追踪圆环m文件
Pos_X_P_m = 1.0;
Pos_X_I_m = 0.05;
Pos_Y_P_m=1.0;
Pos_Y_I_m=0.05;
Circle_Speed_m = 1;
