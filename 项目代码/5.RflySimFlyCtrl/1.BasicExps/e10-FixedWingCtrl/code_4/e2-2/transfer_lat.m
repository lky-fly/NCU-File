clc 
clear all
%%sI-A
I=eye(4);
A=[-1.0802    0.8552    0.1085   -0.9941;
    0     0     1     0.0191;
    -12.7707    0   -7.6547    6.5982;
    5.3553      0   -1.5400   -3.4913];
[V,G]=eig(A);
syms s
a=det(s*I-A);  % determinant
B=[s+1.0802   0    -0.1085   0.9941;
    0     0     -1     -0.0191;
    12.7707       22.9921  s+7.6547    -6.5982;
    -5.3553     -0.2661   1.5400   s+3.4913];
b=det(B); % % determinant
C=[s+1.0802   0.2235    -0.1085   0.9941;
    0           0          -1     -0.0191;
    12.7707       4.7660  s+7.6547    -6.5982;
    -5.3553     -6.0658   1.5400   s+3.4913];
c=det(C);
f1=b/a; %transfer function between roll  and aileron 
f2=c/a; %transfer function between roll  and rudder


