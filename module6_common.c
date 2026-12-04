/*
 * MODULE 6: COMMON INPUT FUNCTIONS & DATA MANAGEMENT (CSV)
 * Common input functions, CSV load/save for users and medicines
 */

#include "common.h"
#include "module1_auth.h"
#include "module2_inventory.h"
#include "module3_purchase.h"
#include "module4_sales.h"
#include "module5_reports.h"
#include "module6_common.h"
#include "module6_main.h"

/* ================= GLOBAL VARIABLES ================= */

struct User users[MAX_USERS];
struct Medicine medicines[MAX_MEDICINES];
struct Purchase purchases[MAX_RECORDS];
struct Sale sales[MAX_RECORDS];

int count = 0;
int medicineCount = 0;
int purchaseCount = 0;
int saleCount = 0;

void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

int getNumber() {
    int n;
    if (scanf("%d", &n) != 1) {
        clearInput();
        return -1;
    }
    return n;
}

int getRoleName(int role, char name[]) {
    switch (role) {
        case 1: strcpy(name, "Admin"); return 1;
        case 2: strcpy(name, "Pharmacist"); return 1;
        case 3: strcpy(name, "Supplier"); return 1;
        case 4: strcpy(name, "Customer"); return 1;
        case 5: strcpy(name, "Cashier"); return 1;
        default: return 0;
    }
}

void inputPassword(char password[], int size) {
    int ch, i = 0;

    while (1) {
        ch = getch();

        if (ch == 13) break;

        else if (ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        }

        else if (ch == 0 || ch == 224) {
            getch();
        }

        else if (i < size - 1 && ch >= 32 && ch <= 126) {
            password[i++] = (char)ch;
            printf("*");
        }
    }

    password[i] = '\0';
    printf("\n");
}

void saveUsers() {
    FILE *fp = fopen("users.csv", "w");
    int i;

    if (fp == NULL) return;

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%s,%s,%s\n",
                users[i].username,
                users[i].email,
                users[i].password,
                users[i].security_code,
                users[i].role);
    }

    fclose(fp);
}

void loadUsers() {
    FILE *fp = fopen("users.csv", "r");
    char line[256];

    if (fp == NULL) return;

    count = 0;

    while (count < MAX_USERS && fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%29[^,],%49[^,],%60[^,],%29[^,],%19[^\r\n]",
                   users[count].username,
                   users[count].email,
                   users[count].password,
                   users[count].security_code,
                   users[count].role) == 5) {
            count++;
        }
    }

    fclose(fp);
}

void saveMedicines() {
    FILE *fp = fopen("medicines.csv", "w");
    int i;

    if (fp == NULL) return;

    for (i = 0; i < medicineCount; i++) {
        fprintf(fp, "%s,%s,%s,%d,%.2f,%s\n",
                medicines[i].id,
                medicines[i].name,
                medicines[i].category,
                medicines[i].quantity,
                medicines[i].price,
                medicines[i].expiryDate);
    }

    fclose(fp);
}

void loadMedicines() {
    FILE *fp = fopen("medicines.csv", "r");
    char line[256];

    if (fp == NULL) return;

    medicineCount = 0;

    while (medicineCount < MAX_MEDICINES &&
           fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%19[^,],%49[^,],%29[^,],%d,%f,%14[^\r\n]",
                   medicines[medicineCount].id,
                   medicines[medicineCount].name,
                   medicines[medicineCount].category,
                   &medicines[medicineCount].quantity,
                   &medicines[medicineCount].price,
                   medicines[medicineCount].expiryDate) == 6) {
            medicineCount++;
        }
    }

    fclose(fp);
}
