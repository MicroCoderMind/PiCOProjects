#ifndef __TRANSFERS__
#define __TRANSFERS__

extern void sendDataOverUART(const char *);
extern void sendDataOverBT(const char *);
extern void sendDataOverBTwithINTConversion(int datatosend);
extern void sendDataOverBTwithFLOATConversion(float datatosend);
#endif