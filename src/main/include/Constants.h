#define FREQUENCY 100
#define PERIOD 1 / FREQUENCY

#define WHEEL_RADIUS 0.045302854
#define WHEELBASE 20.75_in
#define TRACKWIDTH 20.75_in
#define STEER_GEAR_RATIO 18.75
#define DRIVE_GEAR_RATIO 1.0 / ((16.0 / 50.0) * (28.0 / 16.0) * (15.0 / 45.0))

#define BUS "swerve"

#define STEER_KP 1000
#define STEER_KI 0
#define STEER_KD 40
#define STEER_KS 0
#define STEER_KV 0

#define DRIVE_KP 0.9993214286
#define DRIVE_KI 0
#define DRIVE_KD 0
#define DRIVE_KS 0.4882
#define DRIVE_KV 0.6474107143
#define DRIVE_KA 0.0331076786

#define FL_OFFSET -0.248785583984375_tr
