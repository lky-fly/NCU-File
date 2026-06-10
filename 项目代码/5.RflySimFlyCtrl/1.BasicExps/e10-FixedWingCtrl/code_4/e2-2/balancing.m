%% airspeed effect
clc
clear all
syms de a T 
x=5:0.1:20;
for i=1:length(x)
    CL=-(0.23+4.58*a+0.13*de);
    CD=-(0.0434+0.0135*de+(-CL-0.23)/(pi*0.7*4.5));
    eq1=T*cos(a)+0.5*1.219*x(i).^2*0.32*CD;
    eq2=-T*sin(a)+0.5*1.219*x(i).^2*0.32*CL+1.9*9.80665;
    eq3=0.135-1.5*a-1.13*de;
    s=vpasolve(eq1,eq2,eq3,de,a,T);
    y1(i)=double(s.de);
    y2(i)=double(s.a);
    y3(i)=double(s.T);
end
figure(1)
plot(x,y1,'r') %% effect of airspeed on elevator
figure(2)
plot(x,y2,"b") %% effect of airspeed on angle of attack

%% Trim result
syms de a T V
V=11.4;
    CL=-(0.23+4.58*a+0.13*de);
    CD=-(0.0434+0.0135*de+(-CL-0.23)/(pi*0.7*4.5));
    eq1=T*cos(a)+0.5*1.219*V.^2*0.32*CD;
    eq2=-T*sin(a)+0.5*1.219*V.^2*0.32*CL+1.9*9.80665;
    eq3=0.135-1.5*a-1.13*de;
s=vpasolve(eq1,eq2,eq3,de,a,T);
s.de
s.a
s.T
CL=-(0.23+4.58*s.a+0.13*s.de);
CD=-(0.0434+0.0135*s.de+(-CL-0.23)/(pi*0.7*4.5));
D=0.5*1.219*V^2*0.32*CD;
L=0.5*1.219*V^2*0.32*CL;
de=s.de*180/pi; % Conversion radian to degree
a=s.a*180/pi;  % Conversion radian to degree

%% Thrust
syms x
V=11.4;
T=s.T;
T0=solve(x-2*V/sqrt(x)-T,x);
