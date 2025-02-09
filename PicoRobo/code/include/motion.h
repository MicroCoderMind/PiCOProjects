#ifndef __MOTION__
#define __MOTION__

<<<<<<< Updated upstream
extern void updateMotorSpeed(int level);
=======
extern void updateMotorSpeed(int, int);
>>>>>>> Stashed changes
extern void startMotors(void);
extern void stopMotors(void);
extern void turnRight(void);
extern void turnLeft(void);
extern void reverseMotors(void);
extern void emergencyBrakes(void);

#endif