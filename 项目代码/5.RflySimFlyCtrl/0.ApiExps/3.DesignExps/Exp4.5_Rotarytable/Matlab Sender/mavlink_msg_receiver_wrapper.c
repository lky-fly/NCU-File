
/*
 * Include Files
 *
 */
#if defined(MATLAB_MEX_FILE)
#include "tmwtypes.h"
#include "simstruc_types.h"
#else
#include "rtwtypes.h"
#endif



/* %%%-SFUNWIZ_wrapper_includes_Changes_BEGIN --- EDIT HERE TO _END */

#define inline __inline
#include ".\mavlink\v2.0\common\mavlink.h"
/* %%%-SFUNWIZ_wrapper_includes_Changes_END --- EDIT HERE TO _BEGIN */
#define u_width 2048
#define y_width 1

/*
 * Create external references here.  
 *
 */
/* %%%-SFUNWIZ_wrapper_externs_Changes_BEGIN --- EDIT HERE TO _END */

/* extern double func(double a); */
/* %%%-SFUNWIZ_wrapper_externs_Changes_END --- EDIT HERE TO _BEGIN */

/*
 * Output functions
 *
 */
void mavlink_msg_receiver_Outputs_wrapper(const uint8_T *data,
			const uint16_T *len,
			uint32_T *timeStamp,
			real_T *controls)
{
/* %%%-SFUNWIZ_wrapper_Outputs_Changes_BEGIN --- EDIT HERE TO _END */

mavlink_message_t message;
mavlink_status_t status;
bool msgReceived = false;
for(int i=0;i<len[0];i++){
    msgReceived = mavlink_parse_char(MAVLINK_COMM_1, (uint8_t)data[i], &message, &status);
    if(msgReceived){
        switch(message.msgid)
        {
            case MAVLINK_MSG_ID_ACTUATOR_CONTROL_TARGET:{
                mavlink_actuator_control_target_t actuator_control;
                mavlink_msg_actuator_control_target_decode(&message, &actuator_control);
                timeStamp[0] = actuator_control.time_usec;
                for(int i=0;i<8;i++){
                    controls[i]=actuator_control.controls[i];
                }
                break;
            } 
            default:{
                break;
            }
        }
        msgReceived = false;
    }
}
/* %%%-SFUNWIZ_wrapper_Outputs_Changes_END --- EDIT HERE TO _BEGIN */
}


