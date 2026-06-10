import time
import math
import sys

import PX4MavCtrlV4 as PX4MavCtrl

#Create a new MAVLink communication instance, UDP sending port (CopterSim’s receving port) is 20100
mav = PX4MavCtrl.PX4MavCtrler(1)

#Turn on MAVLink to monitor CopterSim data and update it in real time. 
mav.InitMavLoop()
time.sleep(0.5)
startTime = time.time()
while True:
    if time.time() - startTime < 25: # 前5秒，以0.5m/s速度向上飞
        # 发送给rfly_ctrl消息，flag=1，ctrls=[0,0,-0.5,0]
        mav.SendHILCtrlMsg(ctrls=[0,0,-200,0],idx=0,flags=1)
    else:
        # 以0.1m/s向前飞
        mav.SendHILCtrlMsg(ctrls=[0.1,0,0,0],idx=0,flags=1)
        
    time.sleep(0.01)