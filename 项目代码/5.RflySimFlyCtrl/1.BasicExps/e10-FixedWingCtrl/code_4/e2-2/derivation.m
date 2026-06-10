clc
clear all
%% Longitudinal function
syms V a wy theta T0 de ad
CL0 = 0.23;
CLa = 4.58;
CLa_dot = 1.97;
CLDe = 0.13;
CLq = 7.95;
chord = 0.3 ;
rho=1.219; 
S=0.32;
CD0 = 0.0434;
CDde = 0.0135;
CLmin=0.23;
AR = 4.5;
mass = 1.9;
g = 9.80665;
Iyy = 0.144;
Cm0 = 0.135;
Cma = -1.5;
CmDe = -1.13;
Cma_dot = -10.4;
Cmq = -50.8;
gamma=0;
T=T0-2*V/sqrt(T0);
CL=-(CL0+a*CLa+de*CLDe+(ad*CLa_dot+CLq*wy)*chord/V/2); 
CD=-(CD0+CDde*de+(-CL-CLmin)/(pi*0.7*AR));
CM=Cm0+a*Cma+de*CmDe+(wy*Cmq+ad*Cma_dot)*chord/V/2;
fax=-0.5*rho*(V^2)*S*CD;
faz=-0.5*rho*(V^2)*S*CL;
f1=T*cos(a)-fax+mass*g*(-cos(a)*sin(theta)+sin(a)*cos(theta));
f2=-T*sin(a)-faz+mass*V*wy+mass*g*(sin(a)*sin(theta)+cos(a)*cos(theta));
f3=wy;
f4=(0.5*rho*(V^2)*S*chord*CM)/Iyy;

%E
E0=[mass diff(fax,ad,1) 0 0; 
    0 mass*V+diff(faz,ad,1) 0 0; 
    0 0 1 0; 
    0 -diff(f4,ad,1) 0 1];  

%A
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

%B
B11=diff(f1,T0,1);
B21=diff(f2,T0,1);
B31=diff(f3,T0,1);
B41=diff(f4,T0,1);
B12=diff(f1,de,1);
B22=diff(f2,de,1);
B32=diff(f3,de,1);
B42=diff(f4,de,1);
B0=[B11 B12; B21 B22; B31 B32; B41 B42];

%%Plug in the reference point and calculate the matrix E, A and B
V=17; 
a=0.019055958; 
T0=12.64625837; %12.646258370085461871009503108474
wy=0; 
ad=0; 
de=0.019055958; %0.09417
theta=0.019055958; %0.01906
E1=eval(E0);
A1=eval(A0);
B1=eval(B0);

%%matrix A、B in dot(x)=Ax+Bu 
A=(inv(E1))*A1;
B=(inv(E1))*B1;


%% Lateral function
clc
clear all
syms beta phi wx wz da dr
CYb = -0.83;
CYDr = 0.191;
span = 1.2;
mass = 1.9;
g = 9.80665;
Ixx = 0.0894;
Iyy = 0.144;
Izz = 0.162;
Ixz = 0.014;
T0=9.6955768;
alpha=0.1087;
theta=0.1087; 
wy=0;
rho=1.219;
S=0.32;
Clb = -0.04;
Clr = 0.399;
Clp = -0.414;
ClDa = 0.0677;
ClDr = 0.0168;
Cnb = 0.0344;
Cnp = -0.0889;
Cnr = -0.411;
CnDa = -0.012;
CnDr = -0.0345;
V=11.4;
CY=beta*CYb+dr*CYDr;
Cl=beta*Clb+(Clp*wx+Clr*wz)*span*0.5/V+ClDa*da+dr*ClDr;
Cn=beta*Cnb+(Cnp*wx+Cnr*wz)*span*0.5/V+CnDa*da+CnDr*dr;
T=T0-2*V/sqrt(T0);
fay=0.5*rho*(V^2)*S*CY;
max=0.5*rho*(V^2)*S*span*Cl;
maz=0.5*rho*(V^2)*S*span*Cn;
f5=-T*cos(alpha)*sin(beta)+fay-mass*V*(-wx*sin(alpha)+wz*cos(alpha))+mass*g*(cos(alpha)*sin(beta)*sin(theta)+cos(beta)*sin(phi)*cos(theta)-sin(alpha)*sin(beta)*cos(phi)*cos(theta));
f6=wx+tan(theta)*(wy*sin(phi)+wz*cos(phi));
f7=(Izz*max+Ixz*maz+wy*wz*(Izz*Iyy-Izz*Izz-Ixz*Ixz)-wx*wy*(Iyy*Ixz-Izz*Ixz-Ixx*Ixz))/(Ixx*Izz-Ixz*Ixz);
f8=(Ixx*maz+Ixz*max+wx*wy*(Ixx*Ixx+Ixz*Ixz-Ixx*Iyy)+wy*wz*(Iyy*Ixz-Izz*Ixz-Ixx*Ixz))/(Ixx*Izz-Ixz*Ixz);

%E
e0=[mass*V 0 0 0; 0 1 0 0; 0 0 1 0; 0 0 0 1];


%A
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

%B
b11=diff(f5,da,1);
b21=diff(f6,da,1);
b31=diff(f7,da,1);
b41=diff(f8,da,1);
b12=diff(f5,dr,1);
b22=diff(f6,dr,1);
b32=diff(f7,dr,1);
b42=diff(f8,dr,1);
b0=[b11 b12; b21 b22; b31 b32; b41 b42];


%%Plug in the reference point and calculate the matrix E, A and B
beta=0;
phi=0;
wy=0;
V=11.4;
e1=e0;
a1=eval(a0);
b1=eval(b0);

%%matrix A、B in \dot(x)=Ax+Bu
A2=(inv(e1))*a1;
B2=(inv(e1))*b1;
