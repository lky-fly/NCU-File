addpath('C:\Users\bhcxq\Desktop\fixedwing-book-rfly\ch5\code\e5-3\Path_plan\path_plan_func');
rmin=90;%最小转弯半径

%出发点
xi=300;
yi=300;
alpha=0;
ri=rmin;
diri=-1;%大于0表示逆时针旋转，否则为顺时针旋转。

%终止点
xf=3500;
yf=3500;
beta=0;
rf=rmin;
dirf=-1;

%障碍物
obs_in=[
    800  500  200;
    2000  1700 400;
    2700  2600 450
];

%隧道
tunnel=[1400 1000 0 300];
diri_tunnel=-1;
dirf_tunnel=1;

if(~isempty(tunnel))
    [XTU,YTU]=myline(tunnel(1),tunnel(2),tunnel(3),tunnel(4));
    [L1,D1,X1,Y1]=dubins_path(xi,yi,alpha,ri,XTU(1),YTU(1),tunnel(3),rmin,diri,diri_tunnel,obs_in,tunnel);
    LTU=[-1 XTU(1) YTU(1) XTU(length(XTU)) YTU(length(YTU)) 0 0];
    [L2,D2,X2,Y2]=dubins_path(XTU(length(XTU)),YTU(length(YTU)),tunnel(3),rmin,xf,yf,beta,rf,dirf_tunnel,dirf,obs_in,tunnel);
    L=[L1;LTU;L2];
    Plan_X=[X1 XTU X2];
    Plan_Y=[Y1 YTU Y2];
    lenP=D1+D2;%路径长度
else
    [L,lenP,Plan_X,Plan_Y]=dubins_path(xi,yi,alpha,ri,xf,yf,beta,rf,diri,dirf,obs_in,[]);
end

figure
plot(Plan_X,Plan_Y);
hold on
FLYDATA = 0;
if FLYDATA == 1
    plot(Fly_x,Fly_y,'r-.');
end
plot(XTU,YTU,'*');
for k=1:1:size(obs_in,1)
    plot_circle(obs_in(k,1),obs_in(k,2),obs_in(k,3));
end
legend('规划路径','飞行路径')
H=get(gca);
axis_max=max([H.XLim H.YLim]);
axis_min=min([H.XLim H.YLim]);
axis([axis_min axis_max axis_min axis_max]);

save Plan_X Plan_X;
save Plan_Y Plan_Y;
save lenP lenP;
save tunnel tunnel;
save obs_in obs_in;

L%路径信息向量表

