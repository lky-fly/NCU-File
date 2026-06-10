%% Longitudinal channel
A=[   -0.4767   -3.5453   -9.8066   -0.2547;
   -0.0634   -7.8499         0    0.8517;
         0         0         0    1.0000;
    1.8558  -91.5551         0  -61.8148];
tfinal=30;
x0=[0 0.05 0 0];
sys=ss(A,[],[],[]);
[y,tOut,x] = initial(sys,x0,tfinal);
y1=1;
data=x;
var1 = data(:, 1);
var2 = data(:, 2);
var3 = data(:, 3);
var4 = data(:, 4);
figure(1)
plot(tOut,var1, 'k-.', 'LineWidth', 0.5);
hold on;
plot(tOut,var3, 'k-', 'LineWidth', 0.5);
legend('\Delta V_{\rm{a}}', '\Delta \theta');
xlabel('时间（s）');
figure(2)
plot(tOut,var2, 'k-', 'LineWidth', 0.5);
hold on
plot(tOut,var4, 'k-.', 'LineWidth', 0.5);
legend('\Delta \alpha', '\Delta \omega_{y_{\rm{b}}}');
xlabel('时间（s）');

%% Lateral channel
A=[-1.0802    0.8552    0.1085   -0.9941;
    0 0 1 0.0191; 
    -12.7707   0  -7.6547  6.5982;
    5.3553         0   -1.5400   -3.4913];
tfinal=5;
x0=[0.05 0 0 0];
sys=ss(A,[],[],[]);
[y,tOut,x] = initial(sys,x0,tfinal);
data=x;
var1 = data(:, 1);
var2 = data(:, 2);
var3 = data(:, 3);
var4 = data(:, 4);
figure;
plot(tOut,var1, 'k-', 'LineWidth', 0.5);
hold on;
plot(tOut,var2, 'k-.' , 'LineWidth', 0.5);
plot(tOut,var3, 'k--', 'LineWidth', 0.5);
plot(tOut,var4, 'k.', 'LineWidth', 0.5);
legend('\Delta \beta', '\Delta \phi', '\Delta \omega_{x_{\rm{b}}}', '\Delta \omega_{z_{\rm{b}}}');
xlabel('时间（s）');
