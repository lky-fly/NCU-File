% % % % % % % % Model Initialization % % % % % % % % 
clear
%% UAV
uav = struct;

%% B-spline generate
bspline;

%% Initial Condition
uav.ic = struct;
uav.ic.Gam = 0;
uav.ic.Chi = 0;
uav.ic.V = dxt(1);
uav.ic.East = xt(1);
uav.ic.North = yt(1);
uav.ic.Up = 100;
uav.ic.Mass = 1;
uav.ic.g = 9.8;



