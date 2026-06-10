function [] = plot_circle(x,y,r)
%以(x,y)为圆心，r为半径画圆
X=[];Y=[];
for the=[0:pi/180:2*pi]
    X=[X x+r*cos(the)];
    Y=[Y y+r*sin(the)];
end
plot(X,Y,'--');
end

