%%pitchrate G(s)-G(z)
num=[0.3571 1];
den=[1.1425 1];
G=tf([num],[den]);
Ts=0.005;
Gd=c2d(G,Ts,'zoh');

%%pitch G(s)-G(z)
num=[2 1];
den=[3.2 1];
Gp=tf([num],[den]);
Ts=0.005;
Gpd=c2d(Gp,Ts,'zoh');

%%loop shaping Gp(s)-Gp(z)
% syms s
% Gp1=(0.25*(s^2+8.7638*s+19.8382)/(-19.5948*s-87.9826))*(40*(s+6)/s)*(1/((s/190+1)*(s/197+1)));
% collect(Gp1,s); %transfer Gp 
num=[-10 -527.5990 -5.3537e+03 -1.5289e+04];
den=[0.0016 0.3056 1.5483 0 -1];
Gpl=tf([num],[den]);
Ts=0.005;
Gpld=c2d(Gpl,Ts,'zoh');
