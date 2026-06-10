import time
import math
import sys

import PX4MavCtrlV4 as PX4MavCtrl


#Create a new MAVLink communication instance, UDP sending port (CopterSim’s receving port) is 20100
mav = PX4MavCtrl.PX4MavCtrler(20100)


#Turn on MAVLink to monitor CopterSim data and update it in real time. 
# 可以监听数来自20100端口，主要是outHILStateData结构体
mav.InitMavLoop()
time.sleep(0.5)

#Turn on MAVLink to monitor CopterSim data and update it in real time. 
# 开始监听数据来自30100端口，主要是SOut2Simulator，表示飞机真值数据
# 开始监听数据来自40100端口，主要是PX4ExtMsg，来自PX4内部向外发布的数据
mav.InitTrueDataLoop()
time.sleep(3)

ctrls=[1500,1500,1900,1500,1900,1100,1100,1100,1100,1100,1100,1100,1100,1100,1100,1100]
mav.SendHILCtrlMsg(ctrls)
# 发送SendToPX4UorbRflyCtrl数据，在PX4内部产生rfly_ctrl的uORB消息
# 本消息主要设置油门通道（3通道）置于最高，飞机起飞。同时5通道置于最高，控制器解锁。

time.sleep(3)
#Display Position information received from CopterSim
while True:
    print(mav.uavPosNED) # 飞控数据来自20100端口

    time.sleep(3)
    print(mav.truePosNED)# 真值数据来自30100端口

    time.sleep(3)
    print(mav.px4ext.controls) # 飞控Simulink控制器数据，来自40100端口


