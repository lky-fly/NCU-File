/*
 * File: AttitudeSystemCodeGen.h
 *
 * Code generated for Simulink model 'AttitudeSystemCodeGen'.
 *
 * Model version                  : 1.0
 * Simulink Coder version         : 8.13 (R2017b) 24-Jul-2017
 * C/C++ source code generated on : Thu Jul 27 14:06:13 2023
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_AttitudeSystemCodeGen_h_
#define RTW_HEADER_AttitudeSystemCodeGen_h_
#include <stddef.h>
#include <math.h>
#include <string.h>
#ifndef AttitudeSystemCodeGen_COMMON_INCLUDES_
# define AttitudeSystemCodeGen_COMMON_INCLUDES_
#include <drivers/drv_rc_input.h>
#include <px4_platform_common/px4_config.h>
#include <px4_platform_common/tasks.h>
#include <px4_platform_common/posix.h>
#include <unistd.h>
#include <stdio.h>
#include <poll.h>
#include <string.h>
#include <px4_platform_common/defines.h>
#include <uORB/uORB.h>
#include <drivers/drv_hrt.h>
#include <drivers/drv_board_led.h>
#include <uORB/topics/led_control.h>
#include <stdlib.h>
#include <nuttx/config.h>
#include <nuttx/sched.h>
#include <systemlib/err.h>
#include <uORB/topics/actuator_outputs.h>
#include <uORB/topics/sensor_combined.h>
#include <uORB/topics/vehicle_air_data.h>
#include <uORB/topics/vehicle_magnetometer.h>
#include <uORB/topics/vehicle_attitude.h>
#include <uORB/topics/vehicle_angular_velocity.h>
#include "rtwtypes.h"
#endif                                 /* AttitudeSystemCodeGen_COMMON_INCLUDES_ */

#include "AttitudeSystemCodeGen_types.h"
#include "rt_defines.h"
#include "rt_nonfinite.h"
#include "rtGetInf.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
# define rtmGetErrorStatus(rtm)        ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
# define rtmSetErrorStatus(rtm, val)   ((rtm)->errorStatus = (val))
#endif

typedef struct pollfd pollfd_t;
typedef struct led_control_s led_control_s_t;
typedef struct actuator_outputs_s actuator_outputs_s_t;

/* Block signals for system '<S5>/deadzone2' */
typedef struct {
  real_T y;                            /* '<S5>/deadzone2' */
} B_deadzone2_AttitudeSystemCod_T;

/* Block signals (auto storage) */
typedef struct {
  real_T Switch[4];                    /* '<S1>/Switch' */
  real_T DigitalClock;                 /* '<Root>/Digital Clock' */
  real_T Sum_f;                        /* '<S9>/Sum' */
  real_T TSamp;                        /* '<S14>/TSamp' */
  real_T Gain;                         /* '<S5>/Gain' */
  real_T y_j;                          /* '<S5>/deadzone1' */
  real_T TSamp_j;                      /* '<S15>/TSamp' */
  real_T Sum_hv;                       /* '<S11>/Sum' */
  real_T TSamp_h;                      /* '<S16>/TSamp' */
  real_T Saturation;                   /* '<S4>/Saturation' */
  real32_T sensor_combined_o1;         /* '<Root>/sensor_combined' */
  real32_T sensor_combined_o2;         /* '<Root>/sensor_combined' */
  real32_T sensor_combined_o3;         /* '<Root>/sensor_combined' */
  real32_T vehicle_attitude[4];        /* '<Root>/vehicle_attitude' */
  RGBLED_MODE_ENUM Switch_i;           /* '<S2>/Switch' */
  RGBLED_COLOR_ENUM Switch1;           /* '<S2>/Switch1' */
  uint16_T input_rc_o1;                /* '<Root>/input_rc' */
  uint16_T input_rc_o2;                /* '<Root>/input_rc' */
  uint16_T input_rc_o3;                /* '<Root>/input_rc' */
  uint16_T input_rc_o4;                /* '<Root>/input_rc' */
  uint16_T input_rc_o5;                /* '<Root>/input_rc' */
  B_deadzone2_AttitudeSystemCod_T sf_deadzone4;/* '<S5>/deadzone4' */
  B_deadzone2_AttitudeSystemCod_T sf_deadzone3;/* '<S5>/deadzone3' */
  B_deadzone2_AttitudeSystemCod_T sf_deadzone2;/* '<S5>/deadzone2' */
} B_AttitudeSystemCodeGen_T;

/* Block states (auto storage) for system '<Root>' */
typedef struct {
  actuator_outputs_s_t uORBWrite_uorb_msg;/* '<Root>/uORB Write' */
  led_control_s_t RGB_LED_sl_led_control_s;/* '<Root>/RGB_LED' */
  pollfd_t input_rc_input_rc_fd;       /* '<Root>/input_rc' */
  pollfd_t sensor_combined_sensor_fd;  /* '<Root>/sensor_combined' */
  pollfd_t sensor_combined_mag_fd;     /* '<Root>/sensor_combined' */
  pollfd_t sensor_combined_baro_fd;    /* '<Root>/sensor_combined' */
  pollfd_t vehicle_attitude_angeuler_fd;/* '<Root>/vehicle_attitude' */
  pollfd_t vehicle_attitude_angrad_fd; /* '<Root>/vehicle_attitude' */
  real_T UD_DSTATE;                    /* '<S14>/UD' */
  real_T DiscreteTimeIntegrator_DSTATE;/* '<S9>/Discrete-Time Integrator' */
  real_T UD_DSTATE_e;                  /* '<S15>/UD' */
  real_T DiscreteTimeIntegrator_DSTATE_n;/* '<S10>/Discrete-Time Integrator' */
  real_T UD_DSTATE_b;                  /* '<S16>/UD' */
  real_T DiscreteTimeIntegrator_DSTATE_c;/* '<S11>/Discrete-Time Integrator' */
  orb_advert_t RGB_LED_orb_advert_t;   /* '<Root>/RGB_LED' */
  orb_advert_t uORBWrite_uorb_advert;  /* '<Root>/uORB Write' */
  int8_T DiscreteTimeIntegrator_PrevRese;/* '<S9>/Discrete-Time Integrator' */
  int8_T DiscreteTimeIntegrator_PrevRe_g;/* '<S10>/Discrete-Time Integrator' */
  int8_T DiscreteTimeIntegrator_PrevRe_i;/* '<S11>/Discrete-Time Integrator' */
} DW_AttitudeSystemCodeGen_T;

/* Real-time Model Data Structure */
struct tag_RTM_AttitudeSystemCodeGen_T {
  const char_T *errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    struct {
      uint16_T TID[2];
    } TaskCounters;
  } Timing;
};

/* Block signals (auto storage) */
extern B_AttitudeSystemCodeGen_T AttitudeSystemCodeGen_B;

/* Block states (auto storage) */
extern DW_AttitudeSystemCodeGen_T AttitudeSystemCodeGen_DW;

/* Model entry point functions */
extern void AttitudeSystemCodeGen_initialize(void);
extern void AttitudeSystemCodeGen_step(void);
extern void AttitudeSystemCodeGen_terminate(void);

/* Real-time Model object */
extern RT_MODEL_AttitudeSystemCodeGe_T *const AttitudeSystemCodeGen_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S14>/Data Type Duplicate' : Unused code path elimination
 * Block '<S15>/Data Type Duplicate' : Unused code path elimination
 * Block '<S16>/Data Type Duplicate' : Unused code path elimination
 * Block '<Root>/Data Type Conversion2' : Eliminate redundant data type conversion
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'AttitudeSystemCodeGen'
 * '<S1>'   : 'AttitudeSystemCodeGen/Control System'
 * '<S2>'   : 'AttitudeSystemCodeGen/RGB_Mode_Subsystem'
 * '<S3>'   : 'AttitudeSystemCodeGen/quat2eul'
 * '<S4>'   : 'AttitudeSystemCodeGen/Control System/AttitudeControl'
 * '<S5>'   : 'AttitudeSystemCodeGen/Control System/InputConditioning'
 * '<S6>'   : 'AttitudeSystemCodeGen/Control System/LED '
 * '<S7>'   : 'AttitudeSystemCodeGen/Control System/pwm_out2'
 * '<S8>'   : 'AttitudeSystemCodeGen/Control System/reset_i'
 * '<S9>'   : 'AttitudeSystemCodeGen/Control System/AttitudeControl/PID_pitchRate'
 * '<S10>'  : 'AttitudeSystemCodeGen/Control System/AttitudeControl/PID_rollRate'
 * '<S11>'  : 'AttitudeSystemCodeGen/Control System/AttitudeControl/PID_yawRate'
 * '<S12>'  : 'AttitudeSystemCodeGen/Control System/AttitudeControl/P_pitch '
 * '<S13>'  : 'AttitudeSystemCodeGen/Control System/AttitudeControl/P_roll '
 * '<S14>'  : 'AttitudeSystemCodeGen/Control System/AttitudeControl/PID_pitchRate/Discrete Derivative'
 * '<S15>'  : 'AttitudeSystemCodeGen/Control System/AttitudeControl/PID_rollRate/Discrete Derivative'
 * '<S16>'  : 'AttitudeSystemCodeGen/Control System/AttitudeControl/PID_yawRate/Discrete Derivative'
 * '<S17>'  : 'AttitudeSystemCodeGen/Control System/InputConditioning/deadzone1'
 * '<S18>'  : 'AttitudeSystemCodeGen/Control System/InputConditioning/deadzone2'
 * '<S19>'  : 'AttitudeSystemCodeGen/Control System/InputConditioning/deadzone3'
 * '<S20>'  : 'AttitudeSystemCodeGen/Control System/InputConditioning/deadzone4'
 * '<S21>'  : 'AttitudeSystemCodeGen/Control System/InputConditioning/f1'
 * '<S22>'  : 'AttitudeSystemCodeGen/Control System/LED /Compare To Constant3'
 * '<S23>'  : 'AttitudeSystemCodeGen/Control System/reset_i/Compare To Constant3'
 */
#endif                                 /* RTW_HEADER_AttitudeSystemCodeGen_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
