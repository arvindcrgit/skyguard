/*
 * SkyGuard flight software: the C interface that Simulink calls.
 *
 * DRAFT until the team agrees it (due 27 December). See docs/interface.md.
 *
 * Units are SI and angles are radians. World frame: north, east, down (NED).
 * Body frame: forward, right, down (FRD). Altitude above ground is -position_ned_m[2].
 *
 * All fields are double or int32_t, so they map directly to Simulink signals.
 * The library holds one vehicle and is not thread safe.
 */
#ifndef SKYGUARD_SKYGUARD_H
#define SKYGUARD_SKYGUARD_H

#include <stdint.h>

#if defined(_WIN32)
#if defined(SKYGUARD_BUILDING_LIBRARY)
#define SG_API __declspec(dllexport)
#else
#define SG_API __declspec(dllimport)
#endif
#else
#define SG_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define SG_MOTOR_COUNT 8
#define SG_MAX_WAYPOINTS 16
#define SG_STEP_SECONDS 0.004 /* 250 Hz */

/* Return codes */
#define SG_OK 0
#define SG_ERROR_NULL_POINTER 1
#define SG_ERROR_BAD_ROUTE 2

/* Values of SgOutput.mode */
#define SG_MODE_IDLE 0
#define SG_MODE_TAKEOFF 1
#define SG_MODE_ROUTE 2
#define SG_MODE_LANDING 3
#define SG_MODE_EMERGENCY_LANDING 4
#define SG_MODE_LANDED 5

typedef struct {
  double position_ned_m[3];
} SgWaypoint;

/* Sensor readings, from Simulink to the library. A valid flag is 1 when the reading is usable. */
typedef struct {
  double accel_body_mps2[3];    /* accelerometer (specific force) */
  double gyro_body_radps[3];    /* roll, pitch and yaw rate */
  double attitude_quat_wxyz[4]; /* rotation from body to world */
  double position_ned_m[3];
  double velocity_ned_mps[3];
  double battery_fraction; /* 0 is empty, 1 is full */
  int32_t imu_valid;       /* covers accel, gyro and attitude */
  int32_t gps_valid;       /* covers position and velocity */
} SgInput;

/* Commands and status, from the library to Simulink. */
typedef struct {
  double motor_command[SG_MOTOR_COUNT]; /* 0 is off, 1 is full thrust */
  int32_t mode;                         /* one of SG_MODE_... */
  int32_t failed_motor;                 /* index 0 to 7, or -1 when none is detected */
} SgOutput;

/* Resets everything, including the route. Call once at the start of each simulation. */
SG_API void sg_init(void);

/* Sets a route of 1 to SG_MAX_WAYPOINTS finite waypoints. A rejected route changes nothing. */
SG_API int32_t sg_set_route(const SgWaypoint* waypoints, int32_t count);

/* Runs one 4 ms step. The output is left unchanged if either pointer is null. */
SG_API int32_t sg_step(const SgInput* input, SgOutput* output);

#ifdef __cplusplus
}
#endif

#endif /* SKYGUARD_SKYGUARD_H */
