clc
clear all
%%纵向运动方程
syms V a wy theta T0 de ad
CL0 = 0.38;
CLa = 18.5;
CLa_dot = 2.64;
CLDe = 0.24;
CLq = 7.4;
chord = 0.35134168157423973;
rho=1.219;
S=0.982;
CD0 = 0.022;
Apolar = 0.057;
A1 = 0.007;
mass = 8.1646626600000012;
g = 9.80665;
Iyy = 9.58;
Cm0 = 0.3;
Cma = -1.239;
CmDe = -3.2;
elarm = 1.21;
Cmq = -2.4;
gamma=0;
T=T0-0.047*sqrt(T0)*V;
CL=-(CL0+a*CLa+ad*CLa_dot+de*CLDe+CLq*wy*chord/V); 
CD=-(CD0+Apolar*(-CL)^2+A1*(-CL));
CM=Cm0+a*Cma+de*CmDe*elarm/chord+wy*Cmq;
fax=-0.5*rho*(V^2)*S*CD;
faz=-0.5*rho*(V^2)*S*CL;
f1=T*cos(a)-fax+mass*g*(-cos(a)*sin(theta)+sin(a)*cos(theta));
f2=-T*sin(a)-faz+mass*V*wy+mass*g*(sin(a)*sin(theta)+cos(a)*cos(theta));
f3=wy;
f4=0.5*rho*(V^2)*S*chord*CM/Iyy;

%矩阵E
E0=[mass 0 0 0; 0 mass*V+diff(faz,ad,1) 0 0; 0 0 1 0; 0 0 0 1];  %%diff(faz,ad,1)

%矩阵A
A11=diff(f1,V,1);
A21=diff(f2,V,1);
A31=diff(f3,V,1);
A41=diff(f4,V,1);
A12=diff(f1,a,1);
A22=diff(f2,a,1);
A32=diff(f3,a,1);
A42=diff(f4,a,1);
A13=diff(f1,theta,1);
A23=diff(f2,theta,1);
A33=diff(f3,theta,1);
A43=diff(f4,theta,1);
A14=diff(f1,wy,1);
A24=diff(f2,wy,1);
A34=diff(f3,wy,1);
A44=diff(f4,wy,1);
A0=[A11 A12 A13 A14; A21 A22 A23 A24; A31 A32 A33 A34; A41 A42 A43 A44];

%矩阵B
B11=diff(f1,T0,1);
B21=diff(f2,T0,1);
B31=diff(f3,T0,1);
B41=diff(f4,T0,1);
B12=diff(f1,de,1);
B22=diff(f2,de,1);
B32=diff(f3,de,1);
B42=diff(f4,de,1);
B0=[B11 B12; B21 B22; B31 B32; B41 B42];

%%带入平衡点，计算矩阵E、A、B
V=9; 
a=0.067792815685554847847857783108634; 
T0=10.432049119983324566558435001545; 
wy=0; 
ad=0; 
de=0.019600065858918004750699220402365; 
theta=0.067792815685554847847857783108634; 
E1=eval(E0);
A1=eval(A0);
B1=eval(B0);

%%求\dot(x)=Ax+Bu形式下的矩阵A、B
A=(inv(E1))*A1;
B=(inv(E1))*B1;



clc
clear all
%%横向运动方程
syms beta phi wx wz da dr
CYb = -1.098;
CYDr = 0.143;
Clb = -0.296;
Clp = -1.96;
span = 2.795;
mass = 8.1646626600000012;
g = 9.80665;
Ixx = 4.12;
Iyy = 9.58;
Izz = 9.85;
V=9;
T0=10.43205;
alpha=0.06779;
theta=0.06779; 
wy=0;
rho=1.219;
S=0.982;
Clr = 0.103;
ClDa = 0.1695;
ClDr = 0.106;
Cnb = 0.277;
Cnp = -0.0889;
Cnr = -0.19997;
CnDa = -0.023;
CnDr = -0.1997;
CY=beta*CYb+dr*CYDr;
Cl=beta*Clb+Clp*wx*span*0.5/V+Clr*wz*span*0.5/V+ClDa*da+dr*ClDr;
Cn=beta*Cnb+Cnp*wx*span*0.5/V+Cnr*wz*span*0.5/V+CnDa*da+CnDr*dr;
T=T0-0.047*sqrt(T0)*V;
fay=0.5*rho*(V^2)*S*CY;
f5=-T*cos(alpha)*sin(beta)+fay-mass*V*(-wx*sin(alpha)+wz*cos(alpha))+mass*g*(cos(alpha)*sin(beta)*sin(theta)+cos(beta)*sin(phi)*cos(theta)-sin(alpha)*sin(beta)*cos(phi)*cos(theta));
f6=wx+tan(theta)*(wy*sin(phi)+wz*cos(phi));
f7=(0.5*rho*(V^2)*S*span*Cl)/Ixx;
f8=(0.5*rho*(V^2)*S*span*Cn)/Izz;

%矩阵E
e0=[mass*V 0 0 0; 0 1 0 0; 0 0 1 0; 0 0 0 1];


%矩阵A
a11=diff(f5,beta,1);
a21=diff(f6,beta,1);
a31=diff(f7,beta,1);
a41=diff(f8,beta,1);
a12=diff(f5,phi,1);
a22=diff(f6,phi,1);
a32=diff(f7,phi,1);
a42=diff(f8,phi,1);
a13=diff(f5,wx,1);
a23=diff(f6,wx,1);
a33=diff(f7,wx,1);
a43=diff(f8,wx,1);
a14=diff(f5,wz,1);
a24=diff(f6,wz,1);
a34=diff(f7,wz,1);
a44=diff(f8,wz,1);
a0=[a11 a12 a13 a14; a21 a22 a23 a24; a31 a32 a33 a34; a41 a42 a43 a44];

%矩阵B
b11=diff(f5,da,1);
b21=diff(f6,da,1);
b31=diff(f7,da,1);
b41=diff(f8,da,1);
b12=diff(f5,dr,1);
b22=diff(f6,dr,1);
b32=diff(f7,dr,1);
b42=diff(f8,dr,1);
b0=[b11 b12; b21 b22; b31 b32; b41 b42];


%%带入平衡点，计算矩阵E、A、B
beta=0;
phi=0;
wy=0;
V=9;
e1=e0;
a1=eval(a0);
b1=eval(b0);

%%求\dot(x)=Ax+Bu形式下的矩阵A、B
A2=(inv(e1))*a1;
B2=(inv(e1))*b1;
