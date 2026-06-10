figure(1)
cla;
hold on
for i = 1: size(obs, 1)
    rectangle('Position', [obs(i,1)-obs(i,3), obs(i,2)-obs(i,3), obs(i,3) * 2, obs(i,3) * 2], 'Curvature', [1 1], 'Facecolor', [0,0,0]);
end
plot(xd,yd,LineWidth=3,Color='r')
plot(X(:,1),X(:,2),LineWidth=3,Color='b')
legend("期望轨迹","实际轨迹")
xlabel("X/米")
ylabel("Y/米")
set(gca,'Fontsize',14)

figure(2)
len = size(Xd,1);
t = stoptime/len:stoptime/len:stoptime;

subplot(211)
plot(t, Xd(:,1),LineWidth=2,Color='r')
hold on 
plot(t, X(:,1),LineWidth=2,Color='b')
legend("期望位置Xd(1)","实际位置X(1)")
xlabel("时间/秒")
ylabel("长度/米")

subplot(212)
plot(t, Xd(:,2),LineWidth=2,Color='r')
hold on 
plot(t, X(:,2),LineWidth=2,Color='b')
legend("期望位置Xd(2)","实际位置X(2)")
xlabel("时间/秒")
ylabel("长度/米")


figure(3)

subplot(211)
plot(t, Vd(:,1),LineWidth=2,Color='r')
hold on 
plot(t, V(:,1),LineWidth=2,Color='b')
legend("期望速度Vd(1)","实际速度V(1)")
xlabel("时间/秒")
ylabel("速度/米每秒")

subplot(212)
plot(t, Vd(:,2),LineWidth=2,Color='r')
hold on 
plot(t, V(:,2),LineWidth=2,Color='b')
legend("期望速度Vd(2)","实际速度V(2)")
xlabel("时间/秒")
ylabel("速度/米每秒")


figure(4)

subplot(211)
plot(t, Ad(:,1),LineWidth=2,Color='r')
hold on 
plot(t, A(:,1),LineWidth=2,Color='b')
legend("期望加速度Ad(1)","实际加速度A(1)")
xlabel("时间/秒")
ylabel("加速度")

subplot(212)
plot(t, Ad(:,2),LineWidth=2,Color='r')
hold on 
plot(t, A(:,2),LineWidth=2,Color='b')
legend("期望加速度Ad(2)","实际加速度A(2)")
xlabel("时间/秒")
ylabel("加速度")
