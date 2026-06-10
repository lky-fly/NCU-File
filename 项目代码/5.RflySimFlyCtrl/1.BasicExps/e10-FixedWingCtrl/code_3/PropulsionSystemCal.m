clc, clear
% 初始参数
uavspan = 2.795; %展长
uavchord = 0.351; % 弦长
uavS = 0.982; % 机翼面积
%uavS = 0.7539; % 机翼面积
uavmass =8.165 %22.365+1.4;%22.365+1.2; 8.165% 总质量
% b = 0.1239*sqrt(2.8217*uavmass*9.8);
% c = 0.0156*sqrt(2.8217*uavmass*9.8);
% uavS = b*c;

uavCD0 = 0.022; % 零升阻力系数
uavApolar = 0.057; % 升致阻力因子
% 环境参数
envg = 9.81; % 重力加速度
envrho0 = 1.225; % 空气密度
% 螺旋桨参数
Ct = 0.0984; % 拉力系数
Cm = 0.0068; % 扭矩系数
Dp = 0.381; % 直径cm
% 电机参数
Kv = 465; % 标称空载KV值
Umax = 22.2; % 最大电压
Kdecay = 12; % 动拉力衰减系数
Um0 = 10; % 空载电压
Im0 = 2.4; % 空载电流
Rm = 0.016; % 电机内阻
% 电调参数
%Ie = 80; % 电调最大电流
Re =0.008; % 电调内阻
%电池参数
Cb = 5000; % 电池容量
Cmin = Cb * 0.15; % 电池最小容量
Rb = 0.0084; % 电池内阻
Iother = 0.5; % 电流损耗
Ub= 22.2; % 电池电压

% 当前速度和需用推力
%V = 22; % 远航速度
%V = 14.6409;   %远航速度
V = 39.2865  %最大速度
%V = 11.1247  %久大速度
P_px = uavCD0 * 0.5 * envrho0 * uavS * V.^2 + uavApolar * ( uavmass * envg )^2 ./ (0.5 * envrho0 * uavS * V.^2 )

K=1;
equation = @(x) x - K*V/sqrt(x) - P_px;
% 使用fsolve求解方程
initialGuess = P_px;% 你的初始猜测值;
x_solution = fsolve(equation, initialGuess)


% 计算电机转速
N = 60 * sqrt(x_solution / (envrho0 * Dp^4 * Ct));
%N=7000;
% 计算螺旋桨转矩
M = Cm * envrho0 * (N / 60)^2 * Dp^5;

% 计算电机等效电流和电压
Im = M * Kv * Um0 / 9.55 / (Um0 - Im0 * Rm) + Im0;
Um = Im * Rm + (Um0 - Im0 * Rm) * N / (Kv * Um0);

% 计算电调输入油门、输入电流和输入电压
sigma = (Um + Im * Re) / Ub;
Ie = Im * sigma;
Ib = Ie + Iother;
Ue = Ub - Ib * Rb;

% 计算电池持续放电时间
Tb_s = (Cb - Cmin) / Ib;
Tb_mins = Tb_s * 60 /1000

% 计算飞行距离
L = V * Tb_mins*60
Cl=2*uavmass*envg/envrho0/uavS/V^2