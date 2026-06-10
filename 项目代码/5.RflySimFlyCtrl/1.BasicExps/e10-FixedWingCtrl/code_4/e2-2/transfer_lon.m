clear all
clc
%% The transfer function for the longitudinal system
syms s
A= [ -0.5490    3.6823   -9.8066   -0.1708;
   -0.1413   -5.3076         0    0.8517;
         0         0         0    1.0000;
    1.0212  -40.8565         0  -41.4523];
B=[-0.3502; -0.1477; 0; -58.6050];
C=[1 0 0 0;0 1 0 0;0 0 1 0;0 0 0 1];
D=[0;0;0;0];
[num,den]=ss2tf(A,B,C,D,1);
printsys(num,den)

%% Transfer function between pitch and elevator
syms s
I=eye(4);
A1= [    -0.5490    3.6823   -9.8066   -0.1708
   -0.1413   -5.3076         0    0.8517
         0         0         0    1.0000
    1.0212  -40.8565         0  -41.4523];
[V1,G1]=eig(A1);
a1=det(s*I-A1);
B1=[s+0.5490 -3.6823 -0.3502 0.1708;
    0.1413 s+5.3076 -0.1477 -0.8517;
    0 0 0 -1;
    -1.0212 40.8565 -58.6050 s+41.4523];
b1=det(B1);
f1=b1/a1;

%% Simplified transfer function between pitch and elevator 
syms s
I2=eye(2); % 2*2 Identity matrix
A2=[0 1;0 -41.4523];
a2=det(s*I2-A2); % determinant
B2=[0 -1; -58.6050 s+41.4523];
b2=det(B2);
f2=b2/a2;

%% Simplified transfer function for Short-period system
syms s
A=[-5.3076 0.8517;-40.8565 -41.4523];
B=[-0.1477;-58.6050];
C=[1 0;0 1];
D=[0;0];
[num,den]=ss2tf(A,B,C,D,1);
printsys(num,den)

%% Plot BODE of Short-period system
a=[-58.605 -305.0174];  
b=[1 46.7599 254.8097];  
G=tf(a,b);
bode(G)

syms s
solve(s^2 + 46.7599*s + 254.8097,s) 