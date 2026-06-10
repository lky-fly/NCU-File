import time
import math
import sys

import PX4MavCtrlV4ROS as PX4MavCtrl
import ReqCopterSim

CopterID=1

# 使用ReqCopterSim接口自动获取CopterSim所在电脑IP，使得程序能够分布式运行
req = ReqCopterSim.ReqCopterSim() # 获取局域网内所有CopterSim程序的电脑IP列表
TargetIP = req.getSimIpID(CopterID) # 获取CopterSim的1号程序所在电脑的IP，作为目标IP
req.sendReSimIP(CopterID) # 请求回传数据到本电脑


#Create a new MAVLink communication instance, UDP sending port (CopterSim’s receving port) is 20100
mav = PX4MavCtrl.PX4MavCtrler(CopterID,TargetIP) # 初始化时设定远端IP，使得例程支持本地和分布式运行

print('Init mavros..')
#Turn on MAVLink to monitor CopterSim data and update it in real time. 
mav.InitMavLoop()
time.sleep(0.5)

i=0
while True:
    i=i+1

    print('send msg'+str(i))
    mav.SendHILCtrlMsg([i,i+1,i+2],0)
    mav.SendHILCtrlMsg([i+10,i+1+10,i+2+10],1)
    mav.SendHILCtrlMsg([i+20,i+1+20],2)
    
    time.sleep(0.5)