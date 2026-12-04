#ifndef MODULE2_INVENTORY_H
#define MODULE2_INVENTORY_H

#include "common.h"

/* MODULE 2: MEDICINE & INVENTORY MANAGEMENT */

int findMedicine(char key[]);
void addMedicine();
void viewMedicines();
void searchMedicine();
void updateMedicine();
void deleteMedicine();
void stockIn();
void stockOut();
void lowStockAlert();

#endif
