% % % % % % % % Model Initialization % % % % % % % % 
clear
%% UAV
uav = struct;

%% Initial Condition
uav.ic = struct;
uav.ic.Gam = 0;
uav.ic.Chi = 0;
uav.ic.V = 4; 
uav.ic.East = -1;
uav.ic.North = -0.5;
uav.ic.Up = 10;
uav.ic.Mass = 1;
uav.ic.g = 9.8;