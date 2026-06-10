function [X,Y] = myline(x1,y1,theta,L)
%得到起点为(x1,y1),方向角为theta，长度为L的线段的坐标点（X,Y）
X=x1;
Y=y1;
if abs(cos(theta))<1e-10
    if sin(theta)>0
        for yi=[y1:L/100:y1+L]
            X=[X x1];
            Y=[Y yi];
        end
    else
         for yi=[y1:-L/100:y1-L]
             X=[X x1];
             Y=[Y yi];
         end
    end
else
    k=tan(theta);
    x2=x1+L*cos(theta);
    for xi=[x1:(x2-x1)/100:x2]
        X=[X xi];
        Y=[Y y1+k*(xi-x1)];
    end
end
end




