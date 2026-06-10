figure(1)
t = 0.1:0.1:50;

w1 = 1.5;
w2 = 1.5;

subplot(311)
plot(t, Xd(:,1),LineWidth=w1,Color='k',LineStyle='--')
hold on 
plot(t, X(:,1),LineWidth=w2,Color='k')
legend("期望位置(East)","实际位置(East)")
xlabel("时间/秒")
ylabel("长度/米")

subplot(312)
plot(t, Xd(:,2),LineWidth=w1,Color='k',LineStyle='--')
hold on 
plot(t, X(:,2),LineWidth=w2,Color='k')
legend("期望位置(North)","实际位置(North)")
xlabel("时间/秒")
ylabel("长度/米")

subplot(313)
plot(t, Xd(:,3),LineWidth=w1,Color='k',LineStyle='--')
hold on 
plot(t, X(:,3),LineWidth=w2,Color='k')
legend("期望位置(Up)","实际位置(Up)")
xlabel("时间/秒")
ylabel("长度/米")


figure(2)
t = 0.1:0.1:50;

subplot(311)
plot(t, Vd(:,1),LineWidth=w1,Color='k',LineStyle='--')
hold on 
plot(t, V(:,1),LineWidth=w2,Color='k')
legend("期望速度(East)","实际速度(East)")
xlabel("时间/秒")
ylabel("速度/米每秒")

subplot(312)
plot(t, Vd(:,2),LineWidth=w1,Color='k',LineStyle='--')
hold on 
plot(t, V(:,2),LineWidth=w2,Color='k')
legend("期望速度(North)","实际速度(North)")
xlabel("时间/秒")
ylabel("速度/米每秒")

subplot(313)
plot(t, Vd(:,3),LineWidth=w1,Color='k',LineStyle='--')
hold on 
plot(t, V(:,3),LineWidth=w2,Color='k')
legend("期望速度(Up)","实际速度(Up)")
xlabel("时间/秒")
ylabel("速度/米每秒")

figure(3)
t = 0.1:0.1:50;

subplot(311)
plot(t, Ad(:,1),LineWidth=w1,Color='k',LineStyle='--')
hold on 
plot(t, A(:,1),LineWidth=w2,Color='k')
legend("期望加速度(East)","实际加速度(East)")
xlabel("时间/秒")
ylabel("加速度")

subplot(312)
plot(t, Ad(:,2),LineWidth=w1,Color='k',LineStyle='--')
hold on 
plot(t, A(:,2),LineWidth=w2,Color='k')
legend("期望加速度(North)","实际加速度(North)")
xlabel("时间/秒")
ylabel("加速度")

subplot(313)
plot(t, Ad(:,3),LineWidth=w1,Color='k',LineStyle='--')
hold on 
plot(t, A(:,3),LineWidth=w2,Color='k')
legend("期望加速度(Up)","实际加速度(Up)")
xlabel("时间/秒")
ylabel("加速度")