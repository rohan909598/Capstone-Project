#ifndef MODULE6_COMMON_H
#define MODULE6_COMMON_H

#include "common.h"

/* MODULE 6: COMMON INPUT FUNCTIONS & DATA MANAGEMENT (CSV) */

void clearInput();
int getNumber();
int getRoleName(int role, char name[]);
void inputPassword(char password[], int size);
void saveUsers();
void loadUsers();
void saveMedicines();
void loadMedicines();

#endif
