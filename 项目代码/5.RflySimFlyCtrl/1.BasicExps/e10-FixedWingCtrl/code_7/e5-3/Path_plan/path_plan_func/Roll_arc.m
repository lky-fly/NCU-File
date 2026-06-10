function [dtheta] = Roll_arc(theta_i,theta_f,dir)
%计算从起始速度方向为theta_i转到终止速度方向为theta_f所需转动的弧度
%dir>0为逆时针，否则为顺时针
theta_i=mod(theta_i,2*pi);
theta_f=mod(theta_f,2*pi);
if(dir>0)
    if(theta_f>=theta_i)
        dtheta=theta_f-theta_i;
    else
        dtheta=2*pi-(theta_i-theta_f);
    end
else
    if(theta_f<=theta_i)
        dtheta=theta_i-theta_f;
    else
        dtheta=2*pi-(theta_f-theta_i);
    end
end
        
    
end

