#ifndef __MOTION__
#define __MOTION__

extern void updateMotorSpeed(int);
extern void startMotors(void);
extern void stopMotors(void);
extern void reverseMotors(void);
extern void turnRight(void);
extern void turnLeft(void);
extern void reverseMotors(void);
extern void emergencyBrakes(void);
extern void decreaseMotorSpeed(void);
extern void increaseMotorSpeed(void);

#endif