#ifndef MODULE1_AUTH_H
#define MODULE1_AUTH_H

#include "common.h"

/* MODULE 1: USER AUTHENTICATION & MANAGEMENT */

void encryptPassword(const char plain[], char encrypted[]);
int hexValue(char c);
int decryptPassword(const char encrypted[], char plain[], int size);
int strongPassword(char password[]);
void readNewPassword(char result[]);
int isValidGmail(const char email[]);
void registration(int role);
int forgotPassword(int found);
void viewUsers();
void deleteUser();
void userManagement();
void login(int role);

#endif
