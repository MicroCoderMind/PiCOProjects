#ifndef __TRANSFERS__
#define __TRANSFERS__

extern void sendDataOverUART(const char *);
extern void sendDataOverBT(const char *);
extern void sendDataOverBTwithConversion(int datatosend);
#endif