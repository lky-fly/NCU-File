clc, clear

% 初始参数
uavspan = 2.795; %展长
uavchord = 0.351; % 弦长
uavS = 0.2:0.1:3; % 当前变量：机翼面积
%uavS = 0.982; % 机翼面积
%uavmass = 5:0.1:20; % 总质量
uavmass = 8.165; % 总质量
uavCD0 = 0.022; % 零升阻力系数
% uavCD0 = 0.005:0.005:0.1; % 零升阻力系数
% uavlambda = 1:0.5:16; % 展弦比
% uavApolar = 1./(uavlambda*pi*0.7); % 升致阻力因子
uavApolar = 0.057; % 升致阻力因子
envg = 9.81; % 重力加速度
envrho0 = 1.225; % 空气密度
Ct = 0.0984; % 拉力系数
Cm = 0.0068; % 扭矩系数
Dp = 0.381; % 直径cm
Kv = 465; % 标称空载KV值
Umax = 22.2; % 最大电压
Kdecay = 12; % 动拉力衰减系数

% 最大平飞速度
Vmax_list = [];
for uavSi = uavS % 修改这里
    V = 5:0.1:80;
    % Calculate P_px 
    % 计算定常直线平飞需用推力
    % 修改这里
    P_px = @(V) uavCD0 * 0.5 * envrho0 * uavSi * V.^2 + uavApolar * ( uavmass * envg )^2 ./ (0.5 * envrho0 * uavSi * V.^2 );

    % Calculate P_ky_V
    % 计算发动机给定参数下的可用推力
    N = Kv * Umax;
    P_ky = Ct * envrho0 * (N / 60)^2 * Dp^4;
    P_ky_V = @(V)P_ky - Kdecay * V /sqrt(P_ky);

    F = @(V) P_ky_V(V) - P_px(V);

    % 最大平飞速度
    Vmax = fsolve(F,[0.1,50]);
    Vmax_list(end+1) = Vmax(2)
end

% 远航速度
G = uavmass*envg;
V_yh = @(G)sqrt(2*G./(envrho0*uavS*sqrt(uavCD0/3./uavApolar)));

% 绘制速度变化曲线
figure()
plot(uavS,Vmax_list,'b--',uavS,V_yh(G),'r-')
axis([0 3.1 0 70]); 
legend('最大平飞速度', '远航速度')
xlabel('机翼面积（m^2）')
ylabel('飞行速度V(m/s)')
grid on
