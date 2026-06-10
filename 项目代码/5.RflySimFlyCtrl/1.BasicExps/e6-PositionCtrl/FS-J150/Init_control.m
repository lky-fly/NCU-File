%Pixhawk_CSC.Parameter( CELL_ARRAY )
%Where CELL_ARRAY is a MATLAB cell array composed of a value (int32 or single) and a string of the parameter. For instance:
%CAL_GYRO0_XSCALE = Pixhawk_CSC.Parameter( {single(1), 'CAL_GYRO0_XSCALE'}  )
%Parameters can either be int32 or single/floating precision. Please ensure you select the correct data type and the the string name matches.
SL_RFLY_FLT = Pixhawk_CSC.Parameter({single(100), 'SL_RFLY_FLT'});
SL_RFLY_INT = Pixhawk_CSC.Parameter({int32(50), 'SL_RFLY_INT'});

% 
% % % constant value
RAD2DEG = 57.2957795;
DEG2RAD = 0.0174533;
% % % throttle when UAV is hovering
THR_HOVER = 0.609;

%% control parameter
% attitude PID parameters
% Kp_PITCH_ANGLE = 7;
% Kp_PITCH_AngleRate = 0.03;
% Ki_PITCH_AngleRate = 0.05;
% Kd_PITCH_AngleRate = 0.0008;
% Kp_ROLL_ANGLE = 7;
% Kp_ROLL_AngleRate = 0.03;
% Ki_ROLL_AngleRate = 0.05;
% Kd_ROLL_AngleRate = 0.0008;
% Kp_YAW_AngleRate = 0.12;
% Ki_YAW_AngleRate = 0.1;
% Kd_YAW_AngleRate = 0.0005;
KP_PITCH_ANGLE = Pixhawk_CSC.Parameter({single(6.5), 'KP_PITCH_ANGLE'});
KP_PITCH_RATE = Pixhawk_CSC.Parameter({single(0.03), 'KP_PITCH_RATE'});
KI_PITCH_RATE = Pixhawk_CSC.Parameter({single(0.045), 'KI_PITCH_RATE'});
KD_PITCH_RATE = Pixhawk_CSC.Parameter({single(0.0008), 'KD_PITCH_RATE'});
KP_ROLL_ANGLE = Pixhawk_CSC.Parameter({single(6.5), 'KP_ROLL_ANGLE'});
KP_ROLL_RATE = Pixhawk_CSC.Parameter({single(0.03), 'KP_ROLL_RATE'});
KI_ROLL_RATE = Pixhawk_CSC.Parameter({single(0.05), 'KI_ROLL_RATE'});
KD_ROLL_RATE = Pixhawk_CSC.Parameter({single(0.0008), 'KD_ROLL_RATE'});
KP_YAW_ANGLERATE = Pixhawk_CSC.Parameter({single(0.12), 'KP_YAW_ANGLERATE'});
KI_YAW_ANGLERATE = Pixhawk_CSC.Parameter({single(0.1), 'KI_YAW_ANGLERATE'});
KD_YAW_ANGLERATE = Pixhawk_CSC.Parameter({single(0.0005), 'KD_YAW_ANGLERATE'});
% position PID parameters
% KPXP = 1.0;
% KPYP = 1.0;
% KPZP = 1.0;% 2.0
% KVXP = 1.4; KVXI = 0.2; KVXD = 0.05;
% KVYP = 1.4; KVYI = 0.2; KVYD = 0.05;
% KVZP = 0.5; KVZI = 0.12; KVZD = 0.000;
KPXP = Pixhawk_CSC.Parameter({single(1), 'KPXP'});
KPYP = Pixhawk_CSC.Parameter({single(1), 'KPYP'});
KPZP = Pixhawk_CSC.Parameter({single(1), 'KPZP'});
KVXP = Pixhawk_CSC.Parameter({single(1.4), 'KVXP'});
KVXI = Pixhawk_CSC.Parameter({single(0.2), 'KVXI'});
KVXD = Pixhawk_CSC.Parameter({single(0.05), 'KVXD'});
KVYP = Pixhawk_CSC.Parameter({single(1.4), 'KVYP'});
KVYI = Pixhawk_CSC.Parameter({single(0.2), 'KVYI'});
KVYD = Pixhawk_CSC.Parameter({single(0.05), 'KVYD'});
KVZP = Pixhawk_CSC.Parameter({single(0.5), 'KVZP'});
KVZI = Pixhawk_CSC.Parameter({single(0.12), 'KVZI'});
KVZD = Pixhawk_CSC.Parameter({single(0), 'KVZD'});
% % % % integral saturation
Saturation_I_RP_Max = 0.3;
Saturation_I_RP_Min = -0.3;
Saturation_I_Y_Max = 0.2;
Saturation_I_Y_Min = -0.2;
Saturation_I_ah = 3.43;
Saturation_I_az = 5;

% % % throttle amplitude
MAX_MAN_THR = 0.9;
MIN_MAN_THR = 0.05;
% % % % max control angle, default 35deg
MAX_CONTROL_ANGLE_ROLL = 35;
MAX_CONTROL_ANGLE_PITCH  = 35;
% % % max control angle rate, rad/s 
MAX_CONTROL_ANGLE_RATE_PITCH = 220;
MAX_CONTROL_ANGLE_RATE_ROLL = 220;
MAX_CONTROL_ANGLE_RATE_Y = 200;
% max control speed, m/s
MAX_CONTROL_VELOCITY_XY = 5;
MAX_CONTROL_VELOCITY_Z = 6;


