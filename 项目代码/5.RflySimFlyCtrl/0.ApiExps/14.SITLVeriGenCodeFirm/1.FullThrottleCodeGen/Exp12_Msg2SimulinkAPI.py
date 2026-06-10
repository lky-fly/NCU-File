import time
import math
import sys

import PX4MavCtrlV4 as PX4MavCtrl

#Create a new MAVLink communication instance, UDP sending port (CopterSim’s receving port) is 20100
mav = PX4MavCtrl.PX4MavCtrler(1)

#Turn on MAVLink to monitor CopterSim data and update it in real time. 
mav.InitMavLoop()
time.sleep(0.5)

i=0
while True:
    i=i+1

    mav.SendHILCtrlMsg([1,1,1,1],0,3)
    
    time.sleep(0.5)