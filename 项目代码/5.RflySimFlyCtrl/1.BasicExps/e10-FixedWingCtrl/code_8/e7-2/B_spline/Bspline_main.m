clear

P=[0,10,25,38,80,99,105,150,180,200;
    0,22,26,12,46,31,15,10,37,50];

t=[0 0 0 0 0 1 2 3 4 5 6 6 6 6 6]*3;

% P=[0,30,50,90,125,150,180,200,260,270;
%     0,3,3,0,-3,-3,0,3.5,2.8,0];
% 
% t=[0 0 0 0 0 1 2 3 4 5 6 6 6 6 6]*3;

m = size(t,2)-1;
n = size(P,2)-1;
p=m-n-1;


tq = linspace(t(p+1),t(m-p+1),1000); % just tq = linspace(0,1,1000) if normalized
% tq = 0.1111;

Y = bspline_deboor(p,t,P,tq); % unweighted

dY = bspline_deboor_deriv(p,t,P,tq); % unweighted

figure(1)
plot(Y(1,:),Y(2,:),LineWidth=3,Color='k')
hold on
for i = 1:n+1
    plot(P(1,i),P(2,i),'.','MarkerSize',40,Color='k');
end
for i = 1:n
    plot([P(1,i),P(1,i+1)],[P(2,i),P(2,i+1)],Color='k');
end

xlabel("x (m)")
ylabel("y (m)")
set(gca,"FontSize",16,'FontName',"times new roman")
