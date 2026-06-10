#include <ros/ros.h>
#include <mavros_msgs/State.h>
#include <mavros_msgs/Mavlink.h>
#include <mavlink/v2.0/common/mavlink.h>
#include<stdio.h>


mavros_msgs::State current_state;

int countHIl=0;

void state_cb(const mavros_msgs::State::ConstPtr& msg){
    current_state = *msg;
}

// 本函数提取自：mavros_msgs\mavlink_convert.h
bool convert(const mavlink_message_t &mmsg, mavros_msgs::Mavlink &rmsg, uint8_t framing_status = mavros_msgs::Mavlink::FRAMING_OK)
{
	const size_t payload64_len = (mmsg.len + 7) / 8;

	rmsg.framing_status = framing_status;

	// [[[cog:
	// for f in FIELD_NAMES:
	//     cog.outl("rmsg.%s = mmsg.%s;" % (f, f))
	// ]]]
	rmsg.magic = mmsg.magic;
	rmsg.len = mmsg.len;
	rmsg.incompat_flags = mmsg.incompat_flags;
	rmsg.compat_flags = mmsg.compat_flags;
	rmsg.seq = mmsg.seq;
	rmsg.sysid = mmsg.sysid;
	rmsg.compid = mmsg.compid;
	rmsg.msgid = mmsg.msgid;
	rmsg.checksum = mmsg.checksum;
	// [[[end]]] (checksum: 4f0a50d2fcd7eb8823aea3e0806cd698)
	rmsg.payload64 = mavros_msgs::Mavlink::_payload64_type(mmsg.payload64, mmsg.payload64 + payload64_len);

	// copy signature block only if message is signed
	if (mmsg.incompat_flags & MAVLINK_IFLAG_SIGNED)
		rmsg.signature = mavros_msgs::Mavlink::_signature_type(mmsg.signature, mmsg.signature + sizeof(mmsg.signature));
	else
		rmsg.signature.clear();

	return true;
}

void SendHILCtrlMsg(float ctrls[16], int idx, ros::Publisher pub){

    int mode=1;
    int flag=1;
    if(idx<0.5){
        mode=1;// rfly_ctrl消息
    }else if(idx<1.5){
        mode=101;//rfly_ctrl1消息
    }else if(idx<2.5){//rfly_ctrl2消息
        mode=201;
    }else{
        mode=1;// rfly_ctrl消息
    }

    mavlink_hil_actuator_controls_t hilctrl;
    hilctrl.mode = mode;
    hilctrl.flags = flag;
    for(int i=0;i<16;i++){
        hilctrl.controls[i]=ctrls[i];
    }
    mavlink_message_t mess;
    mavlink_msg_hil_actuator_controls_encode(0, 0, &mess, &hilctrl);
    mavros_msgs::Mavlink msg;
    convert(mess,msg);
    msg.header.stamp=ros::Time::now();
    countHIl++;
    msg.header.seq=countHIl;
    pub.publish(msg);
    printf("Message Send.\n");
}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "offb_node");
    ros::NodeHandle nh;
    ros::Subscriber state_sub = nh.subscribe<mavros_msgs::State>
            ("/mavros/state", 10, state_cb);

    ros::Publisher mav_raw_pub = nh.advertise<mavros_msgs::Mavlink>("/mavlink/to",10);

    //the setpoint publishing rate MUST be faster than 2Hz
    ros::Rate rate(2.0);

    // wait for FCU connection
    printf("Waiting for connection.\n");
    while(ros::ok() && !current_state.connected){
        //判断mavros`是否连接上飞控
        ros::spinOnce();
        rate.sleep();
    }
    printf("Connected..\n");

    int i=0;
    while(ros::ok()){
        //切换offboard模式
        i++;

        float ctrls[16]={0};

        ctrls[0]=i;
        ctrls[1]=i+1;
        ctrls[2]=i+2;
        SendHILCtrlMsg(ctrls,0,mav_raw_pub);

        ctrls[0]=i+10;
        ctrls[1]=i+1+10;
        ctrls[2]=i+2+10;
        SendHILCtrlMsg(ctrls,1,mav_raw_pub);

        ctrls[0]=i+20;
        ctrls[1]=i+1+20;
        ctrls[2]=i+2+20;
        SendHILCtrlMsg(ctrls,2,mav_raw_pub);

        ros::spinOnce();
        rate.sleep();
    }

    return 0;
}
