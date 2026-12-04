/*
 * MODULE 5: EXPIRY & REPORT MANAGEMENT
 * Expiry checking, expired medicine management, sales/purchase/stock reports
 */

#include "common.h"
#include "module1_auth.h"
#include "module2_inventory.h"
#include "module3_purchase.h"
#include "module4_sales.h"
#include "module5_reports.h"
#include "module6_common.h"
#include "module6_main.h"

int isLeapYear(int year) {
    return (year % 400 == 0) ||
           (year % 4 == 0 && year % 100 != 0);
}

int dateToDays(const char date[], long *totalDays) {
    int day, month, year;
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};
    int i;
    long days = 0;

    if (sscanf(date, "%2d-%2d-%4d", &day, &month, &year) != 3) {
        return 0;
    }

    if (date[2] != '-' || date[5] != '-' ||
        strlen(date) != 10 || year < 1 ||
        month < 1 || month > 12) {
        return 0;
    }

    if (isLeapYear(year)) {
        daysInMonth[2] = 29;
    }

    if (day < 1 || day > daysInMonth[month]) {
        return 0;
    }

    for (i = 1; i < year; i++) {
        days += isLeapYear(i) ? 366 : 365;
    }

    for (i = 1; i < month; i++) {
        days += daysInMonth[i];
    }

    days += day;
    *totalDays = days;
    return 1;
}

void expiryManagement() {
    int i, found = 0;
    char today[15];
    long todayDays;

    printf("\n===== EXPIRY MANAGEMENT =====\n");
    printf("Enter Today's Date (DD-MM-YYYY): ");
    scanf("%14s", today);

    if (!dateToDays(today, &todayDays)) {
        printf("Invalid date! Use a valid DD-MM-YYYY date.\n");
        return;
    }

    for (i = 0; i < medicineCount; i++) {
        long expiryDays;

        if (!dateToDays(medicines[i].expiryDate, &expiryDays)) {
            printf("[INVALID EXPIRY DATE] %s - %s - %s\n",
                   medicines[i].id, medicines[i].name,
                   medicines[i].expiryDate);
            found = 1;
            continue;
        }

        if (expiryDays < todayDays) {
            printf("[EXPIRED] %s - %s - %s\n",
                   medicines[i].id, medicines[i].name,
                   medicines[i].expiryDate);
            found = 1;
        }
        else if (expiryDays <= todayDays + 30) {
            printf("[CHECK EXPIRY] %s - %s - %s\n",
                   medicines[i].id, medicines[i].name,
                   medicines[i].expiryDate);
            found = 1;
        }
    }

    if (!found) {
        printf("No Expired or Near Expiry Medicine Found.\n");
    }
}

void generateReport() {
    int choice;

    while (1) {
        printf("\n===== REPORT GENERATION =====\n");
        printf("1. Stock Report\n");
        printf("2. Sales Report\n");
        printf("3. Purchase Report\n");
        printf("0. Back\n");

        printf("Enter Choice: ");
        choice = getNumber();

        switch (choice) {
            case 1: stockReport(); break;
            case 2: salesReport(); break;
            case 3: purchaseReport(); break;
            case 0: return;
            default: printf("Invalid Choice!\n");
        }
    }
}

void salesReport() {
    int i;
    float totalSales = 0;

    printf("\n===== SALES REPORT =====\n");

    for (i = 0; i < saleCount; i++) {
        printf("Bill: %s | Customer: %s | Total: %.2f\n",
               sales[i].billID,
               sales[i].customer,
               sales[i].total);

        totalSales += sales[i].total;
    }

    printf("--------------------------------\n");
    printf("Total Sales Transactions: %d\n", saleCount);
    printf("Total Sales Amount: %.2f\n", totalSales);
}

void purchaseReport() {
    int i;
    float totalPurchase = 0;

    printf("\n===== PURCHASE REPORT =====\n");

    for (i = 0; i < purchaseCount; i++) {
        float amount = purchases[i].quantity *
                       purchases[i].unitCost;

        printf("Medicine: %s | Supplier: %s | Qty: %d | Amount: %.2f\n",
               purchases[i].medicineID,
               purchases[i].supplier,
               purchases[i].quantity,
               amount);

        totalPurchase += amount;
    }

    printf("--------------------------------\n");
    printf("Total Purchase Transactions: %d\n", purchaseCount);
    printf("Total Purchase Amount: %.2f\n", totalPurchase);
}

void stockReport() {
    int i;
    int totalStock = 0;

    printf("\n===== STOCK REPORT =====\n");

    for (i = 0; i < medicineCount; i++) {
        printf("%-12s %-20s Quantity: %d\n",
               medicines[i].id,
               medicines[i].name,
               medicines[i].quantity);

        totalStock += medicines[i].quantity;
    }

    printf("--------------------------------\n");
    printf("Total Medicine Types: %d\n", medicineCount);
    printf("Total Stock Units: %d\n", totalStock);
}
