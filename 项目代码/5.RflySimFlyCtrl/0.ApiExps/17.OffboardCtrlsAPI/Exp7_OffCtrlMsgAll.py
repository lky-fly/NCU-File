import time
import math
import sys

import PX4MavCtrlV4 as PX4MavCtrl

#Create a new MAVLink communication instance, UDP sending port (CopterSim’s receving port) is 20100
mav = PX4MavCtrl.PX4MavCtrler(1)

#Turn on MAVLink to monitor CopterSim data and update it in real time. 
mav.InitMavLoop()
time.sleep(0.5)


#Display Position information received from CopterSim
print(mav.uavPosNED)


#Turn on Offboard mode
mav.initOffboard()
# Send the desired position signal, fly to the target point 0,0, -1.7 position, the yaw angle is 0
mav.SendPosNED(0, 0, -1.7, 0) 
print("Send target Pos")
time.sleep(0.5)
#Send arm command to arm the drone
mav.SendMavArm(True) 
print("Send Arm Command")

time.sleep(10)

# Send the desired speed signal, 0.2m/s downwards, the z-axis downward is positive
mav.SendVelNED(0, 0, 0.2, 0) 
print("Send Velocity Speed")

time.sleep(10)

#Exit Offboard control mode
print("Send offboard stop")
mav.endOffboard()
time.sleep(1)

#Exit MAVLink data receiving mode
print("Send Mavlink stop")
mav.stopRun()
time.sleep(1)
#while True:
#    print(mav.uavPosNED)
#    time.sleep(2)
