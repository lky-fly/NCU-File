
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
void mavlink_receiver_Outputs_wrapper(const uint8_T *data,
			const uint16_T *len,
			real_T *AngEular)
{
/* %%%-SFUNWIZ_wrapper_Outputs_Changes_BEGIN --- EDIT HERE TO _END */


/* This sample sets the output equal to the input
      y0[0] = u0[0]; 
 For complex signals use: y0[0].re = u0[0].re; 
      y0[0].im = u0[0].im;
      y1[0].re = u1[0].re;
      y1[0].im = u1[0].im;
 */

mavlink_message_t message;
mavlink_status_t status;
bool msgReceived = false;
for(int i=0;i<len[0];i++){
    msgReceived = mavlink_parse_char(MAVLINK_COMM_1, (uint8_t)data[i], &message, &status);
    if(msgReceived){
        switch(message.msgid)
        {
            case MAVLINK_MSG_ID_ATTITUDE:{
                mavlink_attitude_t att;
                mavlink_msg_attitude_decode(&message, &att);
                AngEular[0]=att.roll;
                AngEular[1]=att.pitch;
                AngEular[2]=att.yaw;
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


