clc;clear;

J = [0.041 0.131 0.261 0.331 0.375 0.435 0.507 0.589 0.641 0.7];
Ct = [0.101 0.0965 0.0861 0.0825 0.08 0.0681 0.0539 0.0411 0.03 0.02];

%% 拟合: '无标题拟合 1'。
[xData, yData] = prepareCurveData( J, Ct );

% 设置 fittype 和选项。
ft = 'linearinterp';

% 对数据进行模型拟合。
[fitresult, gof] = fit( xData, yData, ft, 'Normalize', 'on' );

rho = 1.225;
R = 0.1524;
omega = 300*pi;

for j = 0:1:80
    ct = fitresult(j/100);
    Tdyn(j+1) = ct * 4 * rho * R^4 * omega^2 / pi / pi;
end

T = Tdyn(1);
J = 0:0.01:0.8;
v = J.*R.*omega./pi;
% 已知的数据

% 定义目标函数
fun = @(k, v) T - k.*v./sqrt(T);

% 初始化拟合参数
k0 = 1; % 初始猜测的 k 值

% 进行非线性拟合
k_fit = lsqcurvefit(fun, k0, v, Tdyn);