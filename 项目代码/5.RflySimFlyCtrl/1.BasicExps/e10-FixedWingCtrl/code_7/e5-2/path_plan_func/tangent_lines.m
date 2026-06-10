function [PATH_t,X,Y] = tangent_lines(xic,yic,ri,xfc,yfc,rf)
%圆1：圆心为(xic,yic)半径为ri
%圆2：圆心为(xfc,yfc)半径为rf
%PATH_t为4行8列，每行为一个切线段向量表
%PATH_t第k行对应的切线的坐标点为(X(k,:),Y(k,:))
PATH_t=[
    0   0   0   0   0   1   1   0;
    0   0   0   0   0   -1  -1  0;
    0   0   0   0   0   1   -1  0;
    0   0   0   0   0   -1  1   0   
    ];
X=[ ; ; ; ];
Y=[ ; ; ; ];
d=sqrt((xic-xfc)^2+(yic-yfc)^2);
if (d>=ri+rf)
    if xfc-xic<0
    theta_fi=mod(atan((yfc-yic)/(xfc-xic)),2*pi)+pi;%从
    else
        theta_fi=mod(atan((yfc-yic)/(xfc-xic)),2*pi);
    end
    
    %按diri绕圆1旋转你离开圆1，按dirf绕圆2旋转进入圆2。
    %(diri、dirf大于0为逆时针，否则为顺时针)
    %下同
    diri=1;dirf=1;
    det_r=abs(ri-rf);
    dtheta=abs(asin(det_r/d));
    if(ri<=rf)
        %切线的方向角，下同
        theta_line=mod(theta_fi-dtheta,2*pi);
    else
        theta_line=mod(theta_fi+dtheta,2*pi);
    end
    PATH_t(1,1)=xic+ri*cos(mod(theta_line-sign(diri)*pi/2,2*pi));
    PATH_t(1,2)=yic+ri*sin(mod(theta_line-sign(diri)*pi/2,2*pi));
    PATH_t(1,3)=xfc+rf*cos(mod(theta_line-sign(dirf)*pi/2,2*pi));
    PATH_t(1,4)=yfc+rf*sin(mod(theta_line-sign(dirf)*pi/2,2*pi));
    PATH_t(1,5)=theta_line;
    
    diri=-1;dirf=-1;
    det_r=abs(ri-rf);
    dtheta=abs(asin(det_r/d));
    if(ri<=rf)
        theta_line=mod(theta_fi+dtheta,2*pi);
    else
        theta_line=mod(theta_fi-dtheta,2*pi);
    end
    PATH_t(2,1)=xic+ri*cos(mod(theta_line-sign(diri)*pi/2,2*pi));
    PATH_t(2,2)=yic+ri*sin(mod(theta_line-sign(diri)*pi/2,2*pi));
    PATH_t(2,3)=xfc+rf*cos(mod(theta_line-sign(dirf)*pi/2,2*pi));
    PATH_t(2,4)=yfc+rf*sin(mod(theta_line-sign(dirf)*pi/2,2*pi));
    PATH_t(2,5)=theta_line;
    
    diri=1;dirf=-1;
    dtheta=abs(asin((ri+rf)/d));%(ri+rf)/d)为ri/(d*(ri/(ri+rf)))化简结果
    theta_line=mod(theta_fi+dtheta,2*pi);
    PATH_t(3,1)=xic+ri*cos(mod(theta_line-sign(diri)*pi/2,2*pi));
    PATH_t(3,2)=yic+ri*sin(mod(theta_line-sign(diri)*pi/2,2*pi));
    PATH_t(3,3)=xfc+rf*cos(mod(theta_line-sign(dirf)*pi/2,2*pi));
    PATH_t(3,4)=yfc+rf*sin(mod(theta_line-sign(dirf)*pi/2,2*pi));
    PATH_t(3,5)=theta_line;
    PATH_t(3,5)=theta_line;
    
    diri=-1;dirf=1;
    dtheta=abs(asin((ri+rf)/d));%ri/(d*(ri/(ri+rf)))
    theta_line=mod(theta_fi-dtheta,2*pi);
    PATH_t(4,1)=xic+ri*cos(mod(theta_line-sign(diri)*pi/2,2*pi));
    PATH_t(4,2)=yic+ri*sin(mod(theta_line-sign(diri)*pi/2,2*pi));
    PATH_t(4,3)=xfc+rf*cos(mod(theta_line-sign(dirf)*pi/2,2*pi));
    PATH_t(4,4)=yfc+rf*sin(mod(theta_line-sign(dirf)*pi/2,2*pi));
    PATH_t(4,5)=theta_line;
    for k=1:4
        PATH_t(k,8)=sqrt((PATH_t(k,1)-PATH_t(k,3))^2+(PATH_t(k,2)-PATH_t(k,4))^2);
        [X(k,:) Y(k,:)]=myline(PATH_t(k,1),PATH_t(k,2),PATH_t(k,5),PATH_t(k,8));
    end
end
end




