function [X,Y] = arc(x,y,theta,dtheta,r,dir)
%圆上的点为(x,y),初始朝向为theta
%若dir>0，则逆时针旋转dtheta弧度。
%若dir<=0,则顺时针旋转dtheta弧度。
%(X,Y)为轨迹
X=x;Y=y;
if(dir>0)
    dtheta=abs(dtheta);%只能逆时针旋转
    xc=x-r*sin(theta);
    yc=y+r*cos(theta);
    for the=[theta-pi/2:dtheta/180:dtheta+theta-pi/2]
    X=[X xc+r*cos(the)];
    Y=[Y yc+r*sin(the)];
    end
else
    dtheta=-abs(dtheta);%只能顺时针旋转
    xc=x+r*sin(theta);
    yc=y-r*cos(theta);
    for the=[theta+pi/2:dtheta/180:dtheta+theta+pi/2]
    X=[X xc+r*cos(the)];
    Y=[Y yc+r*sin(the)];
    end
end
end

