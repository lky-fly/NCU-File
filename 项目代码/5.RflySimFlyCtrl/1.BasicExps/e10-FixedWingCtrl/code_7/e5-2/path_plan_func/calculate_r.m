function [r] = calculate_r(x1,y1,the1,x2,y2,the2)
%直线1方向角：the1，与圆切点为(x1,y1)
%直线2方向角：the2，与圆切点为(x2,y2)
%可求得圆的半径r
the1=mod(the1,2*pi);
the2=mod(the2,2*pi);
if(abs(the1-the2)<1e-3)
    r=0;
else
    dtheta=mod(the1-the2,2*pi);
    if(dtheta>pi)
        dtheta=2*pi-dtheta;
    end 

    d=sqrt((x1-x2)^2+(y1-y2)^2);
    r=d/2/(sin(dtheta/2));
end
end

