#include <rclcpp/rclcpp.hpp>
#include <rclcpp/logger.hpp>
#include <mavros_msgs/msg/state.hpp>
#include <mavros_msgs/msg/mavlink.hpp>
#include <mavlink/v2.0/common/mavlink.h>
#include<stdio.h>
#include <iostream>
#include <rclcpp/qos.hpp>

mavros_msgs::msg::State current_state;


void state_cb(const mavros_msgs::msg::State::SharedPtr msg){
    current_state = *msg;
}

bool convert(
  const mavlink_message_t & mmsg, mavros_msgs::msg::Mavlink & rmsg,
  uint8_t framing_status = mavros_msgs::msg::Mavlink::FRAMING_OK)
{
  const size_t payload64_len = (mmsg.len + 7) / 8;

  rmsg.framing_status = framing_status;

  // [[[cog:
  // for f in FIELD_NAMES:
  //     cog.outl(f"rmsg.{f} = mmsg.{f};")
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
  // [[[end]]] (checksum: 64ef6c1af60c622ed427e005d8ca4f2a)
  rmsg.payload64.assign(
    mmsg.payload64,
    mmsg.payload64 + payload64_len);

  // copy signature block only if message is signed
  if (mmsg.incompat_flags & MAVLINK_IFLAG_SIGNED) {
    rmsg.signature.assign(
      mmsg.signature,
      mmsg.signature + sizeof(mmsg.signature));
  } else {
    rmsg.signature.clear();
  }

  return true;
}


void SendHILCtrlMsg(float ctrls[16], int idx, mavros_msgs::msg::Mavlink &msg){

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
    convert(mess,msg);
    printf("Message Send.\n");
}

int main(int argc, char **argv)
{
    printf("Start.\n");
    rclcpp::init(argc, argv);

    auto sensor_qos = rclcpp::SensorDataQoS();

    auto node = rclcpp::Node::make_shared("ros2_node");
    auto state_sub = node->create_subscription<mavros_msgs::msg::State>
            ("/mavros/state", 10, &state_cb);

    auto mav_raw_pub = node->create_publisher<mavros_msgs::msg::Mavlink>("/uas1/mavlink_sink",sensor_qos);


    //the setpoint publishing rate MUST be faster than 2Hz
    rclcpp::Rate rate(2.0);

    printf("Waiting for connection.\n");
    // wait for FCU connection
    while(rclcpp::ok() && !current_state.connected){
        //判断mavros`是否连接上飞控
        rclcpp::spin_some(node);
        rate.sleep();
    }
    printf("Connected..\n");

    mavros_msgs::msg::Mavlink msg;
    int i=0;
    while(rclcpp::ok()){
        //切换offboard模式
        i++;

        float ctrls[16]={0};

        ctrls[0]=i;
        ctrls[1]=i+1;
        ctrls[2]=i+2;
        SendHILCtrlMsg(ctrls,0,msg);
        msg.header.stamp = node->get_clock()->now();
        mav_raw_pub->publish(msg);

        ctrls[0]=i+10;
        ctrls[1]=i+1+10;
        ctrls[2]=i+2+10;
        SendHILCtrlMsg(ctrls,1,msg);
        msg.header.stamp = node->get_clock()->now();
        mav_raw_pub->publish(msg);

        ctrls[0]=i+20;
        ctrls[1]=i+1+20;
        ctrls[2]=i+2+20;
        SendHILCtrlMsg(ctrls,2,msg);
        msg.header.stamp = node->get_clock()->now();
        mav_raw_pub->publish(msg);

        rclcpp::spin_some(node);
        rate.sleep();
    }

    return 0;
}
