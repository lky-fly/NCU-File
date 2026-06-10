/*
 * File: AttitudeSystemCodeGen.c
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

#include "AttitudeSystemCodeGen.h"
#include "AttitudeSystemCodeGen_private.h"

/* Block signals (auto storage) */
B_AttitudeSystemCodeGen_T AttitudeSystemCodeGen_B;

/* Block states (auto storage) */
DW_AttitudeSystemCodeGen_T AttitudeSystemCodeGen_DW;

/* Real-time model */
RT_MODEL_AttitudeSystemCodeGe_T AttitudeSystemCodeGen_M_;
RT_MODEL_AttitudeSystemCodeGe_T *const AttitudeSystemCodeGen_M =
  &AttitudeSystemCodeGen_M_;
static void rate_scheduler(void);

/*
 *   This function updates active task flag for each subrate.
 * The function is called at model base rate, hence the
 * generated code self-manages all its subrates.
 */
static void rate_scheduler(void)
{
  /* Compute which subrates run during the next base time step.  Subrates
   * are an integer multiple of the base rate counter.  Therefore, the subtask
   * counter is reset when it reaches its limit (zero means run).
   */
  (AttitudeSystemCodeGen_M->Timing.TaskCounters.TID[1])++;
  if ((AttitudeSystemCodeGen_M->Timing.TaskCounters.TID[1]) > 249) {/* Sample time: [1.0s, 0.0s] */
    AttitudeSystemCodeGen_M->Timing.TaskCounters.TID[1] = 0;
  }
}

/*
 * Output and update for atomic system:
 *    '<S5>/deadzone2'
 *    '<S5>/deadzone3'
 *    '<S5>/deadzone4'
 */
void AttitudeSystemCodeGen_deadzone2(real_T rtu_u,
  B_deadzone2_AttitudeSystemCod_T *localB)
{
  real_T u;
  u = rtu_u;

  /* Function description: */
  /*   Control the range of the remote control input from RCMin to RCMax, and */
  /*   set a dead zone with a dead zone size of ㊣deadZone. The output y is */
  /*   normalized to 0~1.You can get the RC calibration parameters in QGC. */
  /* MATLAB Function 'Control System/InputConditioning/deadzone2': '<S18>:1' */
  /* '<S18>:1:6' RCMin = 1100; */
  /* '<S18>:1:7' RCMax = 1900; */
  /* '<S18>:1:8' RCMid = (RCMin + RCMax)/2; */
  /* '<S18>:1:9' deadZoneRate = 0.05; */
  /* '<S18>:1:10' deadZone = deadZoneRate*(RCMax - RCMin); */
  /* '<S18>:1:11' k = 1/(RCMax - RCMid - deadZone); */
  /*  saturation */
  /* '<S18>:1:13' if(u < RCMin) */
  if (rtu_u < 1100.0) {
    /* '<S18>:1:14' u = RCMin; */
    u = 1100.0;
  } else {
    if (rtu_u > 1900.0) {
      /* '<S18>:1:15' elseif(u > RCMax) */
      /* '<S18>:1:16' u = RCMax; */
      u = 1900.0;
    }
  }

  /* dead zone and normalize */
  /* '<S18>:1:19' if(u > RCMid + deadZone) */
  if (u > 1540.0) {
    /* '<S18>:1:20' y = (u-RCMid - deadZone)*k; */
    localB->y = ((u - 1500.0) - 40.0) * 0.0027777777777777779;
  } else if (u < 1460.0) {
    /* '<S18>:1:21' elseif(u < RCMid - deadZone) */
    /* '<S18>:1:22' y = (u - RCMid + deadZone)*k; */
    localB->y = ((u - 1500.0) + 40.0) * 0.0027777777777777779;
  } else {
    /* '<S18>:1:23' else */
    /* '<S18>:1:24' y = 0; */
    localB->y = 0.0;
  }
}

real32_T rt_atan2f_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  int32_T u0_0;
  int32_T u1_0;
  if (rtIsNaNF(u0) || rtIsNaNF(u1)) {
    y = (rtNaNF);
  } else if (rtIsInfF(u0) && rtIsInfF(u1)) {
    if (u0 > 0.0F) {
      u0_0 = 1;
    } else {
      u0_0 = -1;
    }

    if (u1 > 0.0F) {
      u1_0 = 1;
    } else {
      u1_0 = -1;
    }

    y = (real32_T)atan2((real32_T)u0_0, (real32_T)u1_0);
  } else if (u1 == 0.0F) {
    if (u0 > 0.0F) {
      y = RT_PIF / 2.0F;
    } else if (u0 < 0.0F) {
      y = -(RT_PIF / 2.0F);
    } else {
      y = 0.0F;
    }
  } else {
    y = (real32_T)atan2(u0, u1);
  }

  return y;
}

/* Model step function */
void AttitudeSystemCodeGen_step(void)
{
  real32_T theta;
  boolean_T rtb_Compare_c;
  boolean_T rtb_Compare;
  real32_T rtb_phi;
  real_T rtb_Saturation1;
  real_T rtb_Saturation2;
  real_T u0;
  real_T u0_tmp;

  /* S-Function (sfun_px4_input_rc): '<Root>/input_rc'
   *
   * Block description for '<Root>/input_rc':
   *  RC Input Block
   *
   *  This block provides user input control to the model.
   *  It uses the input_rc uORB topic.
   *
   *  The user has the ability to choose which channels are available as outputs from this block and also some optional outputs. These include
   *  Channels 1 through 18
   *  double data type indicating the PWM value from the controller
   *  measured pulse widths for each of the supported channels
   *  Channel Count
   *  uint32 data type of the number of channels which are detector by the PX4
   *  RC Failsafe
   *  boolean data types indicating that the RC Tx is sending the FailSafe signal (if equipped and properly setup)
   *  explicit failsafe flag: true on TX failure or TX out of range , false otherwise.
   *  Only the true state is reliable, as there are some (PPM) receivers on the market going into failsafe without telling us explicitly.
   *  RC Input Source
   *  Enumeration data type indicating which source the RC input is from.
   *  Valid values are found in the ENUM file: RC_INPUT_SOURCE_ENUM.m
   *            Enumeration members for class 'RC_INPUT_SOURCE_ENUM':
   *            RCINPUT_SOURCE_UNKNOWN         (0)
   *            RCINPUT_SOURCE_PX4FMU_PPM      (1)
   *            RCINPUT_SOURCE_PX4IO_PPM       (2)
   *            RCINPUT_SOURCE_PX4IO_SPEKTRUM  (3)
   *            RCINPUT_SOURCE_PX4IO_SBUS      (4)
   *            RCINPUT_SOURCE_PX4IO_ST24      (5)
   *            RCINPUT_SOURCE_MAVLINK         (6)
   *            RCINPUT_SOURCE_QURT            (7)
   *            RCINPUT_SOURCE_PX4FMU_SPEKTRUM (8)
   *            RCINPUT_SOURCE_PX4FMU_SBUS     (9)
   *            RCINPUT_SOURCE_PX4FMU_ST24     (10)
   *            RCINPUT_SOURCE_PX4FMU_SUMD     (11)
   *            RCINPUT_SOURCE_PX4FMU_DSM      (12)
   *            RCINPUT_SOURCE_PX4IO_SUMD      (13)
   *
   *  RSSI - Receive signal strength index
   *  receive signal strength indicator (RSSI): < 0: Undefined, 0: no signal, 255: full reception
   *  RC Lost Connection
   *  boolean data type indicating RC receiver connection status
   *  True, if no frame has arrived in the expected time, false otherwise.
   *  True usally means that the receiver has been disconnected, but can also indicate a radio link loss on "stupid" systems.
   *  Will remain false, if a RX with failsafe option continues to transmit frames after a link loss.
   *
   *  Sample Model: px4demo_input_rc.slx
   */
  {
    bool updated;
    orb_check(AttitudeSystemCodeGen_DW.input_rc_input_rc_fd.fd, &updated);
    if (updated) {
      struct input_rc_s pwm_inputs;

      /* copy input_rc raw data into local buffer (uint16)*/
      orb_copy(ORB_ID(input_rc),
               AttitudeSystemCodeGen_DW.input_rc_input_rc_fd.fd, &pwm_inputs);
      AttitudeSystemCodeGen_B.input_rc_o1 = pwm_inputs.values[0];
      AttitudeSystemCodeGen_B.input_rc_o2 = pwm_inputs.values[1];
      AttitudeSystemCodeGen_B.input_rc_o3 = pwm_inputs.values[2];
      AttitudeSystemCodeGen_B.input_rc_o4 = pwm_inputs.values[3];
      AttitudeSystemCodeGen_B.input_rc_o5 = pwm_inputs.values[4];
    }
  }

  /* RelationalOperator: '<S22>/Compare' incorporates:
   *  Constant: '<S22>/Constant'
   *  DataTypeConversion: '<S1>/Conversion3'
   */
  rtb_Compare_c = (AttitudeSystemCodeGen_B.input_rc_o5 >= 1500);

  /* RateTransition: '<Root>/Rate Transition' */
  if (AttitudeSystemCodeGen_M->Timing.TaskCounters.TID[1] == 0) {
    /* Switch: '<S2>/Switch' incorporates:
     *  Constant: '<S2>/Constant'
     *  Constant: '<S2>/Constant1'
     *  Constant: '<S2>/Constant2'
     *  Constant: '<S2>/Constant3'
     *  Switch: '<S2>/Switch1'
     */
    if (rtb_Compare_c) {
      AttitudeSystemCodeGen_B.Switch_i = SL_MODE_BLINK_FAST;
      AttitudeSystemCodeGen_B.Switch1 = SL_COLOR_RED;
    } else {
      AttitudeSystemCodeGen_B.Switch_i = SL_MODE_BREATHE;
      AttitudeSystemCodeGen_B.Switch1 = SL_COLOR_GREEN;
    }

    /* End of Switch: '<S2>/Switch' */

    /* S-Function (sfun_px4_rgbled): '<Root>/RGB_LED' */
    AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.mode =
      AttitudeSystemCodeGen_B.Switch_i;
    AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.color =
      AttitudeSystemCodeGen_B.Switch1;
    AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.num_blinks = 0;
    AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.priority = 0;
    AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.timestamp =
      hrt_absolute_time();
    orb_publish(ORB_ID(led_control),
                AttitudeSystemCodeGen_DW.RGB_LED_orb_advert_t ,
                &AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s);
  }

  /* End of RateTransition: '<Root>/Rate Transition' */

  /* S-Function (sfun_px4_uorb_write): '<Root>/uORB Write' incorporates:
   *  Constant: '<Root>/Constant'
   */
  {
    //struct actuator_outputs_s InputStruct;
    //memset( &InputStruct, 0, sizeof(InputStruct));

    /* assign input parameters to struct */
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.timestamp = (double)
      AttitudeSystemCodeGen_B.DigitalClock;
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[0] =
      AttitudeSystemCodeGen_B.Switch[0];
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[1] =
      AttitudeSystemCodeGen_B.Switch[1];
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[2] =
      AttitudeSystemCodeGen_B.Switch[2];
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[3] =
      AttitudeSystemCodeGen_B.Switch[3];
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[4] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[5] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[6] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[7] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[8] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[9] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[10] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[11] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[12] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[13] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[14] = (0.0);
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg.output[15] = (0.0);

    /* Publish data for subscribers */
    orb_publish(ORB_ID(actuator_outputs),
                AttitudeSystemCodeGen_DW.uORBWrite_uorb_advert,
                &AttitudeSystemCodeGen_DW.uORBWrite_uorb_msg);
  }

  /* S-Function (sfun_px4_sensor_combined): '<Root>/sensor_combined'
   *
   * Block description for '<Root>/sensor_combined':
   *  Sensor Combined Block
   *
   *  This block enables access to the various sensors available on the px4fmu-v2 hardware.
   *  The user can use these signals in the Simulink control model.
   *  The sample time needs to be provided in the mask dialog.
   *  Optional output ports can also be selected.
   *  Refer to the sample model: px4demo_attitude_control.slx
   *
   *  Signal definitions:
   *  Magnetometer (x,y,z) - single values 每 Magnetic field in NED body frame, in Gauss
   *  Accelerometer (x,y,z) - single values 每 Acceleration in NED body frame, in m/s^2
   *  Gyroscope (p,q,r) - single values 每 Angular velocity in radians per second
   *  Barometer (Altitude) - single value 每 Barometric pressure, already temperature compensated (millibars)
   *  RunTime (timestamp) - double value 每 Timestamp in microseconds since boot, from gyro
   *
   *  The sensor_combined block needs to have the px4io service running on the PX4 hardware in order to get valid signal values.

   */
  {
    bool updated_sensor = false;
    double acc_tm= 0;
    double gyro_tm= 0;

    /* obtained data sensor combined */
    struct sensor_combined_s raw;
    orb_check(AttitudeSystemCodeGen_DW.sensor_combined_sensor_fd.fd,
              &updated_sensor);
    if (updated_sensor) {
      /* copy sensors raw data into local buffer */
      orb_copy(ORB_ID(sensor_combined),
               AttitudeSystemCodeGen_DW.sensor_combined_sensor_fd.fd, &raw);
      gyro_tm = (double)raw.timestamp;
      acc_tm = (double)raw.accelerometer_timestamp_relative + gyro_tm;
    }

    /* read out the gyro X,Y,Z */
    if (updated_sensor) {
      AttitudeSystemCodeGen_B.sensor_combined_o1 = (float)raw.gyro_rad[0];
      AttitudeSystemCodeGen_B.sensor_combined_o2 = (float)raw.gyro_rad[1];
      AttitudeSystemCodeGen_B.sensor_combined_o3 = (float)raw.gyro_rad[2];
    }
  }

  /* S-Function (sfun_px4_vehicle_attitude): '<Root>/vehicle_attitude'
   *
   * Block description for '<Root>/vehicle_attitude':
   *  This block gives access to the running service that calculates the vehicle＊s attitude.  A uORB topic (vehicle_attitude (attitude measurements)) publisher MUST be running in order for this block to provide valid signal values.  The available ones as of v1.3 are:
   *  attitude_estimator_ekf 每 EKF-Extended Kalman Filter for attitude estimation
   *  attitude_estimator_so3 每 SO(3)-attitude estimation by using accelerometer, gyroscopes and magnetometer
   *  One of these MUST be running on the px4fmu in order for this block to return valid values.  Refer to the sample model: px4demo_attitude_control.slx. Attitude in NED (North-East-Down) body frame in SI units.
   *  Signal definitions:
   *  Roll 每 single value, Roll angle (rad, Tait-Bryan, NED)
   *  Pitch 每 single value, Pitch angle (rad, Tait-Bryan, NED)
   *  Yaw 每 single value, Yaw angle (rad, Tait-Bryan, NED)
   *  Quaternion (NED) 每 single(4) values (optional based on the uORB publisher)
   *
   */
  {
    bool updated;
    orb_check(AttitudeSystemCodeGen_DW.vehicle_attitude_angeuler_fd.fd, &updated);
    if (updated) {
      struct vehicle_attitude_s raw;
      orb_copy(ORB_ID(vehicle_attitude),
               AttitudeSystemCodeGen_DW.vehicle_attitude_angeuler_fd.fd, &raw);

      /* read out the Quaternion values */
      AttitudeSystemCodeGen_B.vehicle_attitude[0] = raw.q[0];
      AttitudeSystemCodeGen_B.vehicle_attitude[1] = raw.q[1];
      AttitudeSystemCodeGen_B.vehicle_attitude[2] = raw.q[2];
      AttitudeSystemCodeGen_B.vehicle_attitude[3] = raw.q[3];
    }
  }

  /* MATLAB Function: '<Root>/quat2eul' */
  /*  Conversion from Quaternion to Euler angles based on the PX4 Firmware */
  /*  v1.6.5 release. */
  /*   */
  /*  Quaternion -> DCM -> Euler Angles */
  /*  INPUT: */
  /*    q: Quaternion vector of the format: (a + bi + cj + dk) */
  /*  OUTPUT: */
  /*    [phi,theta,psi]: Euler angles in radians. */
  /* MATLAB Function 'quat2eul': '<S3>:1' */
  /* '<S3>:1:12' a = q(1); */
  /* '<S3>:1:13' b = q(2); */
  /* '<S3>:1:14' c = q(3); */
  /* '<S3>:1:15' d = q(4); */
  /* '<S3>:1:17' aSq = a*a; */
  /* '<S3>:1:18' bSq = b*b; */
  /* '<S3>:1:19' cSq = c*c; */
  /* '<S3>:1:20' dSq = d*d; */
  /* '<S3>:1:22' d_pi2 = pi/2; */
  /*  quaternion_to_dcm */
  /* '<S3>:1:25' dcm00 = aSq + bSq - cSq - dSq; */
  /*  dcm01 = 2*(b*c - a*d); */
  /* '<S3>:1:27' dcm02 = 2*(a*c + b*d); */
  /* '<S3>:1:28' dcm10 = 2*(b*c + a*d); */
  /*  dcm11 = aSq - bSq + cSq - dSq; */
  /* '<S3>:1:30' dcm12 = 2*(c*d - a*b); */
  /* '<S3>:1:31' dcm20 = 2*(b*d - a*c); */
  /* '<S3>:1:32' dcm21 = 2*(a*b + c*d); */
  /* '<S3>:1:33' dcm22 = aSq - bSq - cSq + dSq; */
  /*  dcm_to_euler */
  /* '<S3>:1:36' theta = asin(-dcm20); */
  theta = (real32_T)asin(-((AttitudeSystemCodeGen_B.vehicle_attitude[1] *
    AttitudeSystemCodeGen_B.vehicle_attitude[3] -
    AttitudeSystemCodeGen_B.vehicle_attitude[0] *
    AttitudeSystemCodeGen_B.vehicle_attitude[2]) * 2.0F));

  /* '<S3>:1:37' if abs(theta - d_pi2) < 1.0e-3 */
  if ((real32_T)fabs(theta - 1.57079637F) < 0.001) {
    /* '<S3>:1:38' phi = single(0.0); */
    rtb_phi = 0.0F;

    /* '<S3>:1:39' psi = atan2(dcm12, dcm02); */
  } else if ((real32_T)fabs(theta + 1.57079637F) < 0.001) {
    /* '<S3>:1:40' elseif abs(theta + d_pi2) < 1.0e-3 */
    /* '<S3>:1:41' phi = single(0.0); */
    rtb_phi = 0.0F;

    /* '<S3>:1:42' psi = atan2(-dcm12, -dcm02); */
  } else {
    /* '<S3>:1:43' else */
    /* '<S3>:1:44' phi = atan2(dcm21, dcm22); */
    rtb_phi = rt_atan2f_snf((AttitudeSystemCodeGen_B.vehicle_attitude[0] *
      AttitudeSystemCodeGen_B.vehicle_attitude[1] +
      AttitudeSystemCodeGen_B.vehicle_attitude[2] *
      AttitudeSystemCodeGen_B.vehicle_attitude[3]) * 2.0F,
      ((AttitudeSystemCodeGen_B.vehicle_attitude[0] *
        AttitudeSystemCodeGen_B.vehicle_attitude[0] -
        AttitudeSystemCodeGen_B.vehicle_attitude[1] *
        AttitudeSystemCodeGen_B.vehicle_attitude[1]) -
       AttitudeSystemCodeGen_B.vehicle_attitude[2] *
       AttitudeSystemCodeGen_B.vehicle_attitude[2]) +
      AttitudeSystemCodeGen_B.vehicle_attitude[3] *
      AttitudeSystemCodeGen_B.vehicle_attitude[3]);

    /* '<S3>:1:45' psi = atan2(dcm10, dcm00); */
  }

  /* MATLAB Function: '<S5>/deadzone2' incorporates:
   *  DataTypeConversion: '<S1>/Conversion8'
   */
  AttitudeSystemCodeGen_deadzone2((real_T)AttitudeSystemCodeGen_B.input_rc_o2,
    &AttitudeSystemCodeGen_B.sf_deadzone2);

  /* Saturate: '<S5>/Saturation8' */
  if (AttitudeSystemCodeGen_B.sf_deadzone2.y > 1.0) {
    u0 = 1.0;
  } else if (AttitudeSystemCodeGen_B.sf_deadzone2.y < -1.0) {
    u0 = -1.0;
  } else {
    u0 = AttitudeSystemCodeGen_B.sf_deadzone2.y;
  }

  /* End of Saturate: '<S5>/Saturation8' */

  /* Gain: '<S12>/Gain' incorporates:
   *  DataTypeConversion: '<S1>/Conversion2'
   *  Gain: '<S5>/Gain3'
   *  Gain: '<S5>/deg2rad2'
   *  MATLAB Function: '<Root>/quat2eul'
   *  Sum: '<S4>/Sum19'
   */
  u0 = (35.0 * u0 * 0.0174533 - theta) * 4.5;

  /* Saturate: '<S4>/Saturation3' */
  if (u0 > 220.0) {
    u0 = 220.0;
  } else {
    if (u0 < -220.0) {
      u0 = -220.0;
    }
  }

  /* End of Saturate: '<S4>/Saturation3' */

  /* Sum: '<S4>/Sum22' incorporates:
   *  DataTypeConversion: '<S1>/Conversion5'
   */
  AttitudeSystemCodeGen_B.Sum_f = u0 -
    AttitudeSystemCodeGen_B.sensor_combined_o2;

  /* SampleTimeMath: '<S14>/TSamp' incorporates:
   *  Gain: '<S9>/Derivative Gain'
   *
   * About '<S14>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  AttitudeSystemCodeGen_B.TSamp = 0.001 * AttitudeSystemCodeGen_B.Sum_f * 250.0;

  /* MATLAB Function: '<S5>/deadzone3' incorporates:
   *  DataTypeConversion: '<S1>/Conversion9'
   */
  AttitudeSystemCodeGen_deadzone2((real_T)AttitudeSystemCodeGen_B.input_rc_o3,
    &AttitudeSystemCodeGen_B.sf_deadzone3);

  /* Gain: '<S5>/Gain' incorporates:
   *  Constant: '<S5>/Constant'
   *  Sum: '<S5>/Sum'
   */
  AttitudeSystemCodeGen_B.Gain = (AttitudeSystemCodeGen_B.sf_deadzone3.y + 1.0) *
    0.5;

  /* MATLAB Function: '<S5>/f1' incorporates:
   *  Constant: '<S5>/thr_hover '
   */
  /* Function description: */
  /*   throttle curve. When the throttle is in the middle position, the output */
  /*   is hovering throttle value. */
  /* Input: */
  /*   in: normalized throttle, range from 0 to 1 */
  /*   hover: hovering throttle value */
  /* Output: */
  /*   y: processed throttle value */
  /* MATLAB Function 'Control System/InputConditioning/f1': '<S21>:1' */
  /* '<S21>:1:10' if in < 0.5 */
  if (AttitudeSystemCodeGen_B.Gain < 0.5) {
    /* '<S21>:1:11' y=2 * in * hover; */
    AttitudeSystemCodeGen_B.Gain = 2.0 * AttitudeSystemCodeGen_B.Gain * 0.609;
  } else {
    /* '<S21>:1:12' else */
    /* '<S21>:1:13' y=hover + 2 * (in - 0.5) * (1.0 - hover); */
    AttitudeSystemCodeGen_B.Gain = (AttitudeSystemCodeGen_B.Gain - 0.5) * 2.0 *
      0.391 + 0.609;
  }

  /* End of MATLAB Function: '<S5>/f1' */

  /* Saturate: '<S5>/Saturation10' */
  if (AttitudeSystemCodeGen_B.Gain > 1.0) {
    AttitudeSystemCodeGen_B.Gain = 1.0;
  } else {
    if (AttitudeSystemCodeGen_B.Gain < 0.0) {
      AttitudeSystemCodeGen_B.Gain = 0.0;
    }
  }

  /* End of Saturate: '<S5>/Saturation10' */

  /* RelationalOperator: '<S23>/Compare' incorporates:
   *  Constant: '<S23>/Constant'
   */
  rtb_Compare = (AttitudeSystemCodeGen_B.Gain <= 0.2);

  /* DiscreteIntegrator: '<S9>/Discrete-Time Integrator' */
  if ((rtb_Compare && (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRese <=
                       0)) || ((!rtb_Compare) &&
       (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRese == 1))) {
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE = 0.0;
  }

  if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE >= 0.3) {
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE = 0.3;
  } else {
    if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE <= -0.3) {
      AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE = -0.3;
    }
  }

  /* MATLAB Function: '<S5>/deadzone1' incorporates:
   *  DataTypeConversion: '<S1>/Conversion7'
   */
  AttitudeSystemCodeGen_B.y_j = AttitudeSystemCodeGen_B.input_rc_o1;

  /* Function description: */
  /*   Control the range of the remote control input from RCMin to RCMax, and */
  /*   set a dead zone with a dead zone size of ㊣deadZone. The output y is */
  /*   normalized to 0~1.You can get the RC calibration parameters in QGC. */
  /* MATLAB Function 'Control System/InputConditioning/deadzone1': '<S17>:1' */
  /* '<S17>:1:6' RCMin = 1100; */
  /* '<S17>:1:7' RCMax = 1900; */
  /* '<S17>:1:8' RCMid = (RCMin + RCMax)/2; */
  /* '<S17>:1:9' deadZoneRate = 0.05; */
  /* '<S17>:1:10' deadZone = deadZoneRate*(RCMax - RCMin); */
  /* '<S17>:1:11' k = 1/(RCMax - RCMid - deadZone); */
  /*  saturation */
  /* '<S17>:1:13' if(u < RCMin) */
  if (AttitudeSystemCodeGen_B.input_rc_o1 < 1100) {
    /* '<S17>:1:14' u = RCMin; */
    AttitudeSystemCodeGen_B.y_j = 1100.0;
  } else {
    if (AttitudeSystemCodeGen_B.input_rc_o1 > 1900) {
      /* '<S17>:1:15' elseif(u > RCMax) */
      /* '<S17>:1:16' u = RCMax; */
      AttitudeSystemCodeGen_B.y_j = 1900.0;
    }
  }

  /*  dead zone and normalize */
  /* '<S17>:1:19' if(u > RCMid + deadZone) */
  if (AttitudeSystemCodeGen_B.y_j > 1540.0) {
    /* '<S17>:1:20' y = (u-RCMid - deadZone)*k; */
    AttitudeSystemCodeGen_B.y_j = ((AttitudeSystemCodeGen_B.y_j - 1500.0) - 40.0)
      * 0.0027777777777777779;
  } else if (AttitudeSystemCodeGen_B.y_j < 1460.0) {
    /* '<S17>:1:21' elseif(u < RCMid - deadZone) */
    /* '<S17>:1:22' y = (u - RCMid + deadZone)*k; */
    AttitudeSystemCodeGen_B.y_j = ((AttitudeSystemCodeGen_B.y_j - 1500.0) + 40.0)
      * 0.0027777777777777779;
  } else {
    /* '<S17>:1:23' else */
    /* '<S17>:1:24' y = 0; */
    AttitudeSystemCodeGen_B.y_j = 0.0;
  }

  /* End of MATLAB Function: '<S5>/deadzone1' */

  /* Saturate: '<S5>/Saturation9' */
  if (AttitudeSystemCodeGen_B.y_j > 1.0) {
    AttitudeSystemCodeGen_B.y_j = 1.0;
  } else {
    if (AttitudeSystemCodeGen_B.y_j < -1.0) {
      AttitudeSystemCodeGen_B.y_j = -1.0;
    }
  }

  /* End of Saturate: '<S5>/Saturation9' */

  /* Gain: '<S13>/Gain' incorporates:
   *  DataTypeConversion: '<S1>/Conversion1'
   *  Gain: '<S5>/Gain1'
   *  Gain: '<S5>/deg2rad1'
   *  Sum: '<S4>/Sum18'
   */
  u0 = (35.0 * AttitudeSystemCodeGen_B.y_j * 0.0174533 - rtb_phi) * 4.5;

  /* Saturate: '<S4>/Saturation4' */
  if (u0 > 220.0) {
    u0 = 220.0;
  } else {
    if (u0 < -220.0) {
      u0 = -220.0;
    }
  }

  /* End of Saturate: '<S4>/Saturation4' */

  /* Sum: '<S4>/Sum21' incorporates:
   *  DataTypeConversion: '<S1>/Conversion4'
   */
  AttitudeSystemCodeGen_B.y_j = u0 - AttitudeSystemCodeGen_B.sensor_combined_o1;

  /* SampleTimeMath: '<S15>/TSamp' incorporates:
   *  Gain: '<S10>/Derivative Gain'
   *
   * About '<S15>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  AttitudeSystemCodeGen_B.TSamp_j = 0.001 * AttitudeSystemCodeGen_B.y_j * 250.0;

  /* DiscreteIntegrator: '<S10>/Discrete-Time Integrator' */
  if ((rtb_Compare && (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRe_g <=
                       0)) || ((!rtb_Compare) &&
       (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRe_g == 1))) {
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n = 0.0;
  }

  if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n >= 0.3) {
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n = 0.3;
  } else {
    if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n <= -0.3) {
      AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n = -0.3;
    }
  }

  /* MATLAB Function: '<S5>/deadzone4' incorporates:
   *  DataTypeConversion: '<S1>/Conversion10'
   */
  AttitudeSystemCodeGen_deadzone2((real_T)AttitudeSystemCodeGen_B.input_rc_o4,
    &AttitudeSystemCodeGen_B.sf_deadzone4);

  /* Saturate: '<S5>/Saturation7' */
  if (AttitudeSystemCodeGen_B.sf_deadzone4.y > 1.0) {
    u0 = 1.0;
  } else if (AttitudeSystemCodeGen_B.sf_deadzone4.y < -1.0) {
    u0 = -1.0;
  } else {
    u0 = AttitudeSystemCodeGen_B.sf_deadzone4.y;
  }

  /* End of Saturate: '<S5>/Saturation7' */

  /* Sum: '<S4>/Sum17' incorporates:
   *  DataTypeConversion: '<S1>/Conversion6'
   *  Gain: '<S5>/Gain2'
   *  Gain: '<S5>/deg2rad3'
   */
  AttitudeSystemCodeGen_B.Sum_hv = 200.0 * u0 * 0.0174533 -
    AttitudeSystemCodeGen_B.sensor_combined_o3;

  /* SampleTimeMath: '<S16>/TSamp' incorporates:
   *  Gain: '<S11>/Derivative Gain'
   *
   * About '<S16>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  AttitudeSystemCodeGen_B.TSamp_h = 0.0 * AttitudeSystemCodeGen_B.Sum_hv * 250.0;

  /* DiscreteIntegrator: '<S11>/Discrete-Time Integrator' */
  if ((rtb_Compare && (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRe_i <=
                       0)) || ((!rtb_Compare) &&
       (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRe_i == 1))) {
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c = 0.0;
  }

  if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c >= 0.2) {
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c = 0.2;
  } else {
    if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c <= -0.2) {
      AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c = -0.2;
    }
  }

  /* Sum: '<S10>/Sum' incorporates:
   *  DiscreteIntegrator: '<S10>/Discrete-Time Integrator'
   *  Gain: '<S10>/Gain'
   *  Sum: '<S15>/Diff'
   *  UnitDelay: '<S15>/UD'
   *
   * Block description for '<S15>/Diff':
   *
   *  Add in CPU
   *
   * Block description for '<S15>/UD':
   *
   *  Store in Global RAM
   */
  AttitudeSystemCodeGen_B.Saturation = (0.1 * AttitudeSystemCodeGen_B.y_j +
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n) +
    (AttitudeSystemCodeGen_B.TSamp_j - AttitudeSystemCodeGen_DW.UD_DSTATE_e);

  /* Saturate: '<S4>/Saturation' */
  if (AttitudeSystemCodeGen_B.Saturation > 1.0) {
    AttitudeSystemCodeGen_B.Saturation = 1.0;
  } else {
    if (AttitudeSystemCodeGen_B.Saturation < -1.0) {
      AttitudeSystemCodeGen_B.Saturation = -1.0;
    }
  }

  /* End of Saturate: '<S4>/Saturation' */

  /* Sum: '<S9>/Sum' incorporates:
   *  DiscreteIntegrator: '<S9>/Discrete-Time Integrator'
   *  Gain: '<S9>/Gain'
   *  Sum: '<S14>/Diff'
   *  UnitDelay: '<S14>/UD'
   *
   * Block description for '<S14>/Diff':
   *
   *  Add in CPU
   *
   * Block description for '<S14>/UD':
   *
   *  Store in Global RAM
   */
  rtb_Saturation1 = (0.1 * AttitudeSystemCodeGen_B.Sum_f +
                     AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE) +
    (AttitudeSystemCodeGen_B.TSamp - AttitudeSystemCodeGen_DW.UD_DSTATE);

  /* Saturate: '<S4>/Saturation1' */
  if (rtb_Saturation1 > 1.0) {
    rtb_Saturation1 = 1.0;
  } else {
    if (rtb_Saturation1 < -1.0) {
      rtb_Saturation1 = -1.0;
    }
  }

  /* End of Saturate: '<S4>/Saturation1' */

  /* Sum: '<S11>/Sum' incorporates:
   *  DiscreteIntegrator: '<S11>/Discrete-Time Integrator'
   *  Gain: '<S11>/Gain'
   *  Sum: '<S16>/Diff'
   *  UnitDelay: '<S16>/UD'
   *
   * Block description for '<S16>/Diff':
   *
   *  Add in CPU
   *
   * Block description for '<S16>/UD':
   *
   *  Store in Global RAM
   */
  rtb_Saturation2 = (0.5 * AttitudeSystemCodeGen_B.Sum_hv +
                     AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c) +
    (AttitudeSystemCodeGen_B.TSamp_h - AttitudeSystemCodeGen_DW.UD_DSTATE_b);

  /* Saturate: '<S4>/Saturation2' */
  if (rtb_Saturation2 > 0.5) {
    rtb_Saturation2 = 0.5;
  } else {
    if (rtb_Saturation2 < -0.5) {
      rtb_Saturation2 = -0.5;
    }
  }

  /* End of Saturate: '<S4>/Saturation2' */

  /* Switch: '<S1>/Switch' */
  /* Function description: */
  /*   Control allocation. The quadrotor type is X-configuration, */
  /*   and the airframe is as follows: */
  /* 3∣   1∥ */
  /*   \ / */
  /*   / \ */
  /* 2∥   4∣ */
  /* Inputㄩ */
  /*   Roll, Pitch, Yaw: attitude controller output. */
  /*   Thrust */
  /* MATLAB Function 'Control System/pwm_out2': '<S7>:1' */
  /* '<S7>:1:13' idle_PWM = 1000; */
  /* '<S7>:1:14' scale = 1000; */
  /* '<S7>:1:16' M1 = (Thrust - Roll + Pitch + Yaw) * scale + idle_PWM; */
  /* '<S7>:1:17' M2 = (Thrust + Roll - Pitch + Yaw) * scale + idle_PWM; */
  /* '<S7>:1:18' M3 = (Thrust + Roll + Pitch - Yaw) * scale + idle_PWM; */
  /* '<S7>:1:19' M4 = (Thrust - Roll - Pitch - Yaw) * scale + idle_PWM; */
  if (rtb_Compare_c) {
    /* MATLAB Function: '<S1>/pwm_out2' */
    u0_tmp = AttitudeSystemCodeGen_B.Gain - AttitudeSystemCodeGen_B.Saturation;
    u0 = ((u0_tmp + rtb_Saturation1) + rtb_Saturation2) * 1000.0 + 1000.0;

    /* Saturate: '<S1>/Output_Limits1' */
    if (u0 > 2000.0) {
      AttitudeSystemCodeGen_B.Switch[0] = 2000.0;
    } else if (u0 < 1000.0) {
      AttitudeSystemCodeGen_B.Switch[0] = 1000.0;
    } else {
      AttitudeSystemCodeGen_B.Switch[0] = u0;
    }

    /* MATLAB Function: '<S1>/pwm_out2' */
    AttitudeSystemCodeGen_B.Gain += AttitudeSystemCodeGen_B.Saturation;
    u0 = ((AttitudeSystemCodeGen_B.Gain - rtb_Saturation1) + rtb_Saturation2) *
      1000.0 + 1000.0;

    /* Saturate: '<S1>/Output_Limits1' */
    if (u0 > 2000.0) {
      AttitudeSystemCodeGen_B.Switch[1] = 2000.0;
    } else if (u0 < 1000.0) {
      AttitudeSystemCodeGen_B.Switch[1] = 1000.0;
    } else {
      AttitudeSystemCodeGen_B.Switch[1] = u0;
    }

    /* MATLAB Function: '<S1>/pwm_out2' */
    u0 = ((AttitudeSystemCodeGen_B.Gain + rtb_Saturation1) - rtb_Saturation2) *
      1000.0 + 1000.0;

    /* Saturate: '<S1>/Output_Limits1' */
    if (u0 > 2000.0) {
      AttitudeSystemCodeGen_B.Switch[2] = 2000.0;
    } else if (u0 < 1000.0) {
      AttitudeSystemCodeGen_B.Switch[2] = 1000.0;
    } else {
      AttitudeSystemCodeGen_B.Switch[2] = u0;
    }

    /* MATLAB Function: '<S1>/pwm_out2' */
    u0 = ((u0_tmp - rtb_Saturation1) - rtb_Saturation2) * 1000.0 + 1000.0;

    /* Saturate: '<S1>/Output_Limits1' */
    if (u0 > 2000.0) {
      AttitudeSystemCodeGen_B.Switch[3] = 2000.0;
    } else if (u0 < 1000.0) {
      AttitudeSystemCodeGen_B.Switch[3] = 1000.0;
    } else {
      AttitudeSystemCodeGen_B.Switch[3] = u0;
    }
  } else {
    AttitudeSystemCodeGen_B.Switch[0] = 0.0;
    AttitudeSystemCodeGen_B.Switch[1] = 0.0;
    AttitudeSystemCodeGen_B.Switch[2] = 0.0;
    AttitudeSystemCodeGen_B.Switch[3] = 0.0;
  }

  /* End of Switch: '<S1>/Switch' */

  /* DigitalClock: '<Root>/Digital Clock' */
  AttitudeSystemCodeGen_B.DigitalClock =
    ((AttitudeSystemCodeGen_M->Timing.clockTick0) * 0.004);

  /* Update for UnitDelay: '<S14>/UD'
   *
   * Block description for '<S14>/UD':
   *
   *  Store in Global RAM
   */
  AttitudeSystemCodeGen_DW.UD_DSTATE = AttitudeSystemCodeGen_B.TSamp;

  /* Update for DiscreteIntegrator: '<S9>/Discrete-Time Integrator' incorporates:
   *  Gain: '<S9>/Integral Gain'
   */
  AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE += 0.08 *
    AttitudeSystemCodeGen_B.Sum_f * 0.004;
  if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE >= 0.3) {
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE = 0.3;
  } else {
    if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE <= -0.3) {
      AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE = -0.3;
    }
  }

  AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRese = (int8_T)rtb_Compare;

  /* End of Update for DiscreteIntegrator: '<S9>/Discrete-Time Integrator' */

  /* Update for UnitDelay: '<S15>/UD'
   *
   * Block description for '<S15>/UD':
   *
   *  Store in Global RAM
   */
  AttitudeSystemCodeGen_DW.UD_DSTATE_e = AttitudeSystemCodeGen_B.TSamp_j;

  /* Update for DiscreteIntegrator: '<S10>/Discrete-Time Integrator' incorporates:
   *  Gain: '<S10>/Integral Gain'
   */
  AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n += 0.1 *
    AttitudeSystemCodeGen_B.y_j * 0.004;
  if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n >= 0.3) {
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n = 0.3;
  } else {
    if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n <= -0.3) {
      AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_n = -0.3;
    }
  }

  AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRe_g = (int8_T)rtb_Compare;

  /* End of Update for DiscreteIntegrator: '<S10>/Discrete-Time Integrator' */

  /* Update for UnitDelay: '<S16>/UD'
   *
   * Block description for '<S16>/UD':
   *
   *  Store in Global RAM
   */
  AttitudeSystemCodeGen_DW.UD_DSTATE_b = AttitudeSystemCodeGen_B.TSamp_h;

  /* Update for DiscreteIntegrator: '<S11>/Discrete-Time Integrator' incorporates:
   *  Gain: '<S11>/Integral Gain'
   */
  AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c += 0.01 *
    AttitudeSystemCodeGen_B.Sum_hv * 0.004;
  if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c >= 0.2) {
    AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c = 0.2;
  } else {
    if (AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c <= -0.2) {
      AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_DSTATE_c = -0.2;
    }
  }

  AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRe_i = (int8_T)rtb_Compare;

  /* End of Update for DiscreteIntegrator: '<S11>/Discrete-Time Integrator' */

  /* Update absolute time for base rate */
  /* The "clockTick0" counts the number of times the code of this task has
   * been executed. The resolution of this integer timer is 0.004, which is the step size
   * of the task. Size of "clockTick0" ensures timer will not overflow during the
   * application lifespan selected.
   */
  AttitudeSystemCodeGen_M->Timing.clockTick0++;
  rate_scheduler();
}

/* Model initialize function */
void AttitudeSystemCodeGen_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)AttitudeSystemCodeGen_M, 0,
                sizeof(RT_MODEL_AttitudeSystemCodeGe_T));

  /* block I/O */
  (void) memset(((void *) &AttitudeSystemCodeGen_B), 0,
                sizeof(B_AttitudeSystemCodeGen_T));

  {
    AttitudeSystemCodeGen_B.Switch_i = SL_MODE_OFF;
    AttitudeSystemCodeGen_B.Switch1 = SL_COLOR_OFF;
  }

  /* states (dwork) */
  (void) memset((void *)&AttitudeSystemCodeGen_DW, 0,
                sizeof(DW_AttitudeSystemCodeGen_T));

  /* Start for S-Function (sfun_px4_input_rc): '<Root>/input_rc'
   *
   * Block description for '<Root>/input_rc':
   *  RC Input Block
   *
   *  This block provides user input control to the model.
   *  It uses the input_rc uORB topic.
   *
   *  The user has the ability to choose which channels are available as outputs from this block and also some optional outputs. These include
   *  Channels 1 through 18
   *  double data type indicating the PWM value from the controller
   *  measured pulse widths for each of the supported channels
   *  Channel Count
   *  uint32 data type of the number of channels which are detector by the PX4
   *  RC Failsafe
   *  boolean data types indicating that the RC Tx is sending the FailSafe signal (if equipped and properly setup)
   *  explicit failsafe flag: true on TX failure or TX out of range , false otherwise.
   *  Only the true state is reliable, as there are some (PPM) receivers on the market going into failsafe without telling us explicitly.
   *  RC Input Source
   *  Enumeration data type indicating which source the RC input is from.
   *  Valid values are found in the ENUM file: RC_INPUT_SOURCE_ENUM.m
   *            Enumeration members for class 'RC_INPUT_SOURCE_ENUM':
   *            RCINPUT_SOURCE_UNKNOWN         (0)
   *            RCINPUT_SOURCE_PX4FMU_PPM      (1)
   *            RCINPUT_SOURCE_PX4IO_PPM       (2)
   *            RCINPUT_SOURCE_PX4IO_SPEKTRUM  (3)
   *            RCINPUT_SOURCE_PX4IO_SBUS      (4)
   *            RCINPUT_SOURCE_PX4IO_ST24      (5)
   *            RCINPUT_SOURCE_MAVLINK         (6)
   *            RCINPUT_SOURCE_QURT            (7)
   *            RCINPUT_SOURCE_PX4FMU_SPEKTRUM (8)
   *            RCINPUT_SOURCE_PX4FMU_SBUS     (9)
   *            RCINPUT_SOURCE_PX4FMU_ST24     (10)
   *            RCINPUT_SOURCE_PX4FMU_SUMD     (11)
   *            RCINPUT_SOURCE_PX4FMU_DSM      (12)
   *            RCINPUT_SOURCE_PX4IO_SUMD      (13)
   *
   *  RSSI - Receive signal strength index
   *  receive signal strength indicator (RSSI): < 0: Undefined, 0: no signal, 255: full reception
   *  RC Lost Connection
   *  boolean data type indicating RC receiver connection status
   *  True, if no frame has arrived in the expected time, false otherwise.
   *  True usally means that the receiver has been disconnected, but can also indicate a radio link loss on "stupid" systems.
   *  Will remain false, if a RX with failsafe option continues to transmit frames after a link loss.
   *
   *  Sample Model: px4demo_input_rc.slx
   */
  {
    /* S-Function Block: <Root>/input_rc */
    /* subscribe to PWM RC input topic */
    int fd = orb_subscribe(ORB_ID(input_rc));
    AttitudeSystemCodeGen_DW.input_rc_input_rc_fd.fd = fd;
    AttitudeSystemCodeGen_DW.input_rc_input_rc_fd.events = POLLIN;
    orb_set_interval(fd, 1);
    PX4_INFO("* Subscribed to input_rc topic (fd = %d)*\n", fd);
  }

  /* Start for S-Function (sfun_px4_rgbled): '<Root>/RGB_LED' */
  {
    // enable RGBLED, set intitial mode and color
    // more devices will be 1, 2, etc
    AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.led_mask = 0xff;
    AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.mode = SL_MODE_OFF;
    AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.priority = 0;
    AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.timestamp =
      hrt_absolute_time();
    AttitudeSystemCodeGen_DW.RGB_LED_orb_advert_t = orb_advertise_queue(ORB_ID
      (led_control), &AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s,
      LED_CONTROL_ORB_QUEUE_LENGTH);
  }

  /* Start for S-Function (sfun_px4_uorb_write): '<Root>/uORB Write' incorporates:
   *  Constant: '<Root>/Constant'
   */
  {
    /* S-Function Block: <Root>/uORB Write */
    /* Initializing topic: actuator_outputs */
    struct actuator_outputs_s initialize_topic;
    memset( &initialize_topic, 0, sizeof(initialize_topic));
    AttitudeSystemCodeGen_DW.uORBWrite_uorb_advert = orb_advertise(ORB_ID
      (actuator_outputs), &initialize_topic);
    if (AttitudeSystemCodeGen_DW.uORBWrite_uorb_advert != 0) {
      PX4_INFO("Started advertising actuator_outputs");
    }
  }

  /* Start for S-Function (sfun_px4_sensor_combined): '<Root>/sensor_combined'
   *
   * Block description for '<Root>/sensor_combined':
   *  Sensor Combined Block
   *
   *  This block enables access to the various sensors available on the px4fmu-v2 hardware.
   *  The user can use these signals in the Simulink control model.
   *  The sample time needs to be provided in the mask dialog.
   *  Optional output ports can also be selected.
   *  Refer to the sample model: px4demo_attitude_control.slx
   *
   *  Signal definitions:
   *  Magnetometer (x,y,z) - single values 每 Magnetic field in NED body frame, in Gauss
   *  Accelerometer (x,y,z) - single values 每 Acceleration in NED body frame, in m/s^2
   *  Gyroscope (p,q,r) - single values 每 Angular velocity in radians per second
   *  Barometer (Altitude) - single value 每 Barometric pressure, already temperature compensated (millibars)
   *  RunTime (timestamp) - double value 每 Timestamp in microseconds since boot, from gyro
   *
   *  The sensor_combined block needs to have the px4io service running on the PX4 hardware in order to get valid signal values.

   */
  {
    /* S-Function Block: <Root>/sensor_combined */
    /* subscribe to sensor_combined topic */
    int fd = orb_subscribe(ORB_ID(sensor_combined));
    AttitudeSystemCodeGen_DW.sensor_combined_sensor_fd.fd = fd;
    AttitudeSystemCodeGen_DW.sensor_combined_sensor_fd.events = POLLIN;
    orb_set_interval(fd, 1);
    PX4_INFO("* Subscribed to sensor_combined topic (fd = %d)*\n", fd);
  }

  {
    /* S-Function Block: <Root>/sensor_combined */
    /* subscribe to vehicle_magnetometer topic */
    int fd1 = orb_subscribe(ORB_ID(vehicle_magnetometer));
    AttitudeSystemCodeGen_DW.sensor_combined_mag_fd.fd = fd1;
    AttitudeSystemCodeGen_DW.sensor_combined_mag_fd.events = POLLIN;
    orb_set_interval(fd1, 1);
    PX4_INFO("* Subscribed to vehicle_magnetometer topic (fd = %d)*\n", fd1);
  }

  {
    /* S-Function Block: <Root>/sensor_combined */
    /* subscribe to vehicle_air_data topic */
    int fd2 = orb_subscribe(ORB_ID(vehicle_air_data));
    AttitudeSystemCodeGen_DW.sensor_combined_baro_fd.fd = fd2;
    AttitudeSystemCodeGen_DW.sensor_combined_baro_fd.events = POLLIN;
    orb_set_interval(fd2, 1);
    PX4_INFO("* Subscribed to vehicle_air_data topic (fd = %d)*\n", fd2);
  }

  /* Start for S-Function (sfun_px4_vehicle_attitude): '<Root>/vehicle_attitude'
   *
   * Block description for '<Root>/vehicle_attitude':
   *  This block gives access to the running service that calculates the vehicle＊s attitude.  A uORB topic (vehicle_attitude (attitude measurements)) publisher MUST be running in order for this block to provide valid signal values.  The available ones as of v1.3 are:
   *  attitude_estimator_ekf 每 EKF-Extended Kalman Filter for attitude estimation
   *  attitude_estimator_so3 每 SO(3)-attitude estimation by using accelerometer, gyroscopes and magnetometer
   *  One of these MUST be running on the px4fmu in order for this block to return valid values.  Refer to the sample model: px4demo_attitude_control.slx. Attitude in NED (North-East-Down) body frame in SI units.
   *  Signal definitions:
   *  Roll 每 single value, Roll angle (rad, Tait-Bryan, NED)
   *  Pitch 每 single value, Pitch angle (rad, Tait-Bryan, NED)
   *  Yaw 每 single value, Yaw angle (rad, Tait-Bryan, NED)
   *  Quaternion (NED) 每 single(4) values (optional based on the uORB publisher)
   *
   */
  {
    /* S-Function Block: <Root>/vehicle_attitude */
    /* subscribe to PWM RC input topic */
    int fd = orb_subscribe(ORB_ID(vehicle_attitude));
    AttitudeSystemCodeGen_DW.vehicle_attitude_angeuler_fd.fd = fd;
    AttitudeSystemCodeGen_DW.vehicle_attitude_angeuler_fd.events = POLLIN;
    orb_set_interval(fd, 1);
    PX4_INFO("* Subscribed to vehicle_attitude topic (fd = %d)*\n", fd);
  }

  {
    /* S-Function Block: <Root>/vehicle_attitude */
    /* subscribe to vehicle_angular_velocity topic */
    int fd1 = orb_subscribe(ORB_ID(vehicle_angular_velocity));
    AttitudeSystemCodeGen_DW.vehicle_attitude_angrad_fd.fd = fd1;
    AttitudeSystemCodeGen_DW.vehicle_attitude_angrad_fd.events = POLLIN;
    orb_set_interval(fd1, 1);
    PX4_INFO("* Subscribed to vehicle_angular_velocity topic (fd = %d)*\n", fd1);
  }

  /* InitializeConditions for DiscreteIntegrator: '<S9>/Discrete-Time Integrator' */
  AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRese = 2;

  /* InitializeConditions for DiscreteIntegrator: '<S10>/Discrete-Time Integrator' */
  AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRe_g = 2;

  /* InitializeConditions for DiscreteIntegrator: '<S11>/Discrete-Time Integrator' */
  AttitudeSystemCodeGen_DW.DiscreteTimeIntegrator_PrevRe_i = 2;
}

/* Model terminate function */
void AttitudeSystemCodeGen_terminate(void)
{
  /* Terminate for S-Function (sfun_px4_input_rc): '<Root>/input_rc'
   *
   * Block description for '<Root>/input_rc':
   *  RC Input Block
   *
   *  This block provides user input control to the model.
   *  It uses the input_rc uORB topic.
   *
   *  The user has the ability to choose which channels are available as outputs from this block and also some optional outputs. These include
   *  Channels 1 through 18
   *  double data type indicating the PWM value from the controller
   *  measured pulse widths for each of the supported channels
   *  Channel Count
   *  uint32 data type of the number of channels which are detector by the PX4
   *  RC Failsafe
   *  boolean data types indicating that the RC Tx is sending the FailSafe signal (if equipped and properly setup)
   *  explicit failsafe flag: true on TX failure or TX out of range , false otherwise.
   *  Only the true state is reliable, as there are some (PPM) receivers on the market going into failsafe without telling us explicitly.
   *  RC Input Source
   *  Enumeration data type indicating which source the RC input is from.
   *  Valid values are found in the ENUM file: RC_INPUT_SOURCE_ENUM.m
   *            Enumeration members for class 'RC_INPUT_SOURCE_ENUM':
   *            RCINPUT_SOURCE_UNKNOWN         (0)
   *            RCINPUT_SOURCE_PX4FMU_PPM      (1)
   *            RCINPUT_SOURCE_PX4IO_PPM       (2)
   *            RCINPUT_SOURCE_PX4IO_SPEKTRUM  (3)
   *            RCINPUT_SOURCE_PX4IO_SBUS      (4)
   *            RCINPUT_SOURCE_PX4IO_ST24      (5)
   *            RCINPUT_SOURCE_MAVLINK         (6)
   *            RCINPUT_SOURCE_QURT            (7)
   *            RCINPUT_SOURCE_PX4FMU_SPEKTRUM (8)
   *            RCINPUT_SOURCE_PX4FMU_SBUS     (9)
   *            RCINPUT_SOURCE_PX4FMU_ST24     (10)
   *            RCINPUT_SOURCE_PX4FMU_SUMD     (11)
   *            RCINPUT_SOURCE_PX4FMU_DSM      (12)
   *            RCINPUT_SOURCE_PX4IO_SUMD      (13)
   *
   *  RSSI - Receive signal strength index
   *  receive signal strength indicator (RSSI): < 0: Undefined, 0: no signal, 255: full reception
   *  RC Lost Connection
   *  boolean data type indicating RC receiver connection status
   *  True, if no frame has arrived in the expected time, false otherwise.
   *  True usally means that the receiver has been disconnected, but can also indicate a radio link loss on "stupid" systems.
   *  Will remain false, if a RX with failsafe option continues to transmit frames after a link loss.
   *
   *  Sample Model: px4demo_input_rc.slx
   */

  /* Close uORB service used in the S-Function Block: <Root>/input_rc */
  close(AttitudeSystemCodeGen_DW.input_rc_input_rc_fd.fd);

  /* Terminate for S-Function (sfun_px4_rgbled): '<Root>/RGB_LED' */

  /* Turn off LED */
  AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.led_mask = 0xff;
  AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.mode = SL_MODE_OFF;
  AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.priority = 0;
  AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s.timestamp =
    hrt_absolute_time();
  AttitudeSystemCodeGen_DW.RGB_LED_orb_advert_t = orb_advertise_queue(ORB_ID
    (led_control), &AttitudeSystemCodeGen_DW.RGB_LED_sl_led_control_s,
    LED_CONTROL_ORB_QUEUE_LENGTH);

  /* Close uORB service used in the S-Function Block: <Root>/RGB_LED */
  orb_unadvertise(AttitudeSystemCodeGen_DW.RGB_LED_orb_advert_t);

  /* Terminate for S-Function (sfun_px4_uorb_write): '<Root>/uORB Write' incorporates:
   *  Constant: '<Root>/Constant'
   */

  /* Close uORB service used in the S-Function Block: <Root>/uORB Write */
  orb_unadvertise(AttitudeSystemCodeGen_DW.uORBWrite_uorb_advert);

  /* Terminate for S-Function (sfun_px4_sensor_combined): '<Root>/sensor_combined'
   *
   * Block description for '<Root>/sensor_combined':
   *  Sensor Combined Block
   *
   *  This block enables access to the various sensors available on the px4fmu-v2 hardware.
   *  The user can use these signals in the Simulink control model.
   *  The sample time needs to be provided in the mask dialog.
   *  Optional output ports can also be selected.
   *  Refer to the sample model: px4demo_attitude_control.slx
   *
   *  Signal definitions:
   *  Magnetometer (x,y,z) - single values 每 Magnetic field in NED body frame, in Gauss
   *  Accelerometer (x,y,z) - single values 每 Acceleration in NED body frame, in m/s^2
   *  Gyroscope (p,q,r) - single values 每 Angular velocity in radians per second
   *  Barometer (Altitude) - single value 每 Barometric pressure, already temperature compensated (millibars)
   *  RunTime (timestamp) - double value 每 Timestamp in microseconds since boot, from gyro
   *
   *  The sensor_combined block needs to have the px4io service running on the PX4 hardware in order to get valid signal values.

   */

  /* Close uORB service used in the S-Function Block: <Root>/sensor_combined */
  close(AttitudeSystemCodeGen_DW.sensor_combined_sensor_fd.fd);

  /* Close uORB service used in the S-Function Block: <Root>/sensor_combined */
  close(AttitudeSystemCodeGen_DW.sensor_combined_mag_fd.fd);

  /* Close uORB service used in the S-Function Block: <Root>/sensor_combined */
  close(AttitudeSystemCodeGen_DW.sensor_combined_baro_fd.fd);

  /* Terminate for S-Function (sfun_px4_vehicle_attitude): '<Root>/vehicle_attitude'
   *
   * Block description for '<Root>/vehicle_attitude':
   *  This block gives access to the running service that calculates the vehicle＊s attitude.  A uORB topic (vehicle_attitude (attitude measurements)) publisher MUST be running in order for this block to provide valid signal values.  The available ones as of v1.3 are:
   *  attitude_estimator_ekf 每 EKF-Extended Kalman Filter for attitude estimation
   *  attitude_estimator_so3 每 SO(3)-attitude estimation by using accelerometer, gyroscopes and magnetometer
   *  One of these MUST be running on the px4fmu in order for this block to return valid values.  Refer to the sample model: px4demo_attitude_control.slx. Attitude in NED (North-East-Down) body frame in SI units.
   *  Signal definitions:
   *  Roll 每 single value, Roll angle (rad, Tait-Bryan, NED)
   *  Pitch 每 single value, Pitch angle (rad, Tait-Bryan, NED)
   *  Yaw 每 single value, Yaw angle (rad, Tait-Bryan, NED)
   *  Quaternion (NED) 每 single(4) values (optional based on the uORB publisher)
   *
   */

  /* Close uORB service used in the S-Function Block: <Root>/vehicle_attitude */
  close(AttitudeSystemCodeGen_DW.vehicle_attitude_angeuler_fd.fd);

  /* Close uORB service used in the S-Function Block: <Root>/vehicle_attitude */
  close(AttitudeSystemCodeGen_DW.vehicle_attitude_angrad_fd.fd);
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
