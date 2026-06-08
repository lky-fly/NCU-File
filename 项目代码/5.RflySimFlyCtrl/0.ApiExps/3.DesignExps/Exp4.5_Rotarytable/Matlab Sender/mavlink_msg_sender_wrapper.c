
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
#define u_width 1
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
void mavlink_msg_sender_Outputs_wrapper(const uint32_T *timeStamp,
			const uint8_T *mode,
			const uint32_T *flags,
			const real32_T *controls,
			uint8_T *data,
			uint16_T *len)
{
/* %%%-SFUNWIZ_wrapper_Outputs_Changes_BEGIN --- EDIT HERE TO _END */


uint8_T out_msg[MAVLINK_MAX_PACKET_LEN]={0};
mavlink_message_t out_msg_ml;
uint8_T sysid = 1;
uint8_T compid = 0;
mavlink_msg_hil_actuator_controls_pack(sysid,compid, &out_msg_ml,timeStamp[0],controls,mode[0],flags[0]);
uint16_t MavlinkMessageSizes = mavlink_msg_to_send_buffer(out_msg,&out_msg_ml);
len[0] = MavlinkMessageSizes;
for(int i=0;i<MavlinkMessageSizes;i++){  data[i]=out_msg[i]; }
/* %%%-SFUNWIZ_wrapper_Outputs_Changes_END --- EDIT HERE TO _BEGIN */
}


