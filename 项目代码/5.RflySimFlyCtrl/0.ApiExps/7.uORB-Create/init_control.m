% call call msg\PX4uORBMsgGen.m to copy all msg files in msg to PX4PSP\Firmware\msg
% and modify CMakeFile.txt to import the msgs
addpath('.\msg')
PX4uORBMsgGen
