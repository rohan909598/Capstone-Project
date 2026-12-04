#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>
#include <conio.h>

#define MAX_USERS 50
#define MAX_MEDICINES 200
#define MAX_RECORDS 500
#define PASSWORD_SIZE 30
#define ENCRYPTED_SIZE 61

#define PASSWORD_RULE "Password must be 8+ characters with uppercase, lowercase, number and special character."

/* ================= STRUCTURES ================= */

struct User {
    char username[30];
    char email[50];
    char password[ENCRYPTED_SIZE];
    char security_code[30];
    char role[20];
};

struct Medicine {
    char id[20];
    char name[50];
    char category[30];
    int quantity;
    float price;
    char expiryDate[15];
};

struct Purchase {
    char medicineID[20];
    char supplier[30];
    int quantity;
    float unitCost;
    char date[15];
};

struct Sale {
    char billID[20];
    char customer[30];
    char cashier[30];
    char medicineID[20];
    int quantity;
    float unitPrice;
    float discount;
    float total;
    char date[15];
};

/* ================= GLOBAL VARIABLES ================= */
/* (defined once in module6_common.c) */

extern struct User users[MAX_USERS];
extern struct Medicine medicines[MAX_MEDICINES];
extern struct Purchase purchases[MAX_RECORDS];
extern struct Sale sales[MAX_RECORDS];

extern int count;
extern int medicineCount;
extern int purchaseCount;
extern int saleCount;

#endif
