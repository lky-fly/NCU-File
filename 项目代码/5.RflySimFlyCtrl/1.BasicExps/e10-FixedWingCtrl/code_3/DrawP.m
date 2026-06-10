clc, clear
% 绘制需用推力曲线、可用推力曲线

% 初始参数
uavspan = 2.795; %展长
uavchord = 0.351; % 弦长
uavS = 0.982; % 机翼面积
% uavS = 0.7539; % 机翼面积
uavmass = 8.165; % 总质量
uavCD0 = 0.022; % 零升阻力系数
uavApolar = 0.057; % 升致阻力因子
envg = 9.81; % 重力加速度
envrho0 = 1.225; % 空气密度
Ct = 0.0984; % 拉力系数
Cm = 0.0068; % 扭矩系数
Dp = 0.381; % 直径cm
Kv = 465; % 标称空载KV值
Umax = 22.2; % 最大电压
Kdecay = 12; % 动拉力衰减系数

V = 5:0.1:80;
% Calculate P_px 
% 计算定常直线平飞需用推力
% Q = 0.5 * envrho0 * uavS * V.^2;
P_px = @(V) uavCD0 * 0.5 * envrho0 * uavS * V.^2 + uavApolar * ( uavmass * envg )^2 ./ (0.5 * envrho0 * uavS * V.^2 );

% Calculate P_ky_V
% 计算发动机给定参数下的可用推力
N = Kv * Umax;
P_ky = Ct * envrho0 * (N / 60)^2 * Dp^4;
P_ky_V = @(V)P_ky - Kdecay * V /sqrt(P_ky);

F = @(V) P_ky_V(V) - P_px(V);

% 最大平飞速度
Vmax = fsolve(F,[0.1,50]);
Vmax = Vmax(2); 
% 久航速度
G = uavmass*envg;
V_lt = sqrt(2*G/(envrho0*uavS*sqrt(uavCD0/uavApolar)));
% 远航速度
V_ld = sqrt(2*G/(envrho0*uavS*sqrt(uavCD0/3/uavApolar)));

% Draw 图像绘制
figure()
plot(V,P_px(V),'r-',V,P_ky_V(V),'b--')
axis([0 90 0 100]); 
legend('需用推力曲线', '可用推力曲线')
xlabel('飞行速度V(m/s)')
ylabel('力F(N)')
grid on
