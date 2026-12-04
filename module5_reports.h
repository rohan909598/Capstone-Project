#ifndef MODULE5_REPORTS_H
#define MODULE5_REPORTS_H

#include "common.h"

/* MODULE 5: EXPIRY & REPORT MANAGEMENT */

int isLeapYear(int year);
int dateToDays(const char date[], long *totalDays);
void expiryManagement();
void generateReport();
void salesReport();
void purchaseReport();
void stockReport();

#endif
