/*
 * MODULE 4: SALES & BILLING MANAGEMENT
 * Process sale, customer/cashier info, discount, bill generation, sales file handling
 */

#include "common.h"
#include "module1_auth.h"
#include "module2_inventory.h"
#include "module3_purchase.h"
#include "module4_sales.h"
#include "module5_reports.h"
#include "module6_common.h"
#include "module6_main.h"

void processSale(char username[], int customerMode) {
    char id[20];
    char customer[30];
    int found, qty;
    float discount, subtotal, total;

    if (saleCount >= MAX_RECORDS) {
        printf("Sales Record Full!\n");
        return;
    }

    printf("\n===== SALES & BILLING =====\n");

    printf("Enter Medicine ID: ");
    scanf("%19s", id);

    found = findMedicine(id);

    if (found == -1) {
        printf("Medicine Not Found!\n");
        return;
    }

    printf("Medicine: %s\n", medicines[found].name);
    printf("Available Stock: %d\n", medicines[found].quantity);
    printf("Unit Price: %.2f\n", medicines[found].price);

    printf("Enter Quantity: ");
    if (scanf("%d", &qty) != 1 || qty <= 0) {
        clearInput();
        printf("Invalid Quantity!\n");
        return;
    }

    if (qty > medicines[found].quantity) {
        printf("Insufficient Stock!\n");
        return;
    }

    if (customerMode) {
        strcpy(customer, username);
    } else {
        printf("Customer Name: ");
        scanf(" %29[^\n]", customer);
    }

    subtotal = medicines[found].price * qty;

    printf("Subtotal: %.2f\n", subtotal);
    printf("Discount (percentage, 0-100): ");

    if (scanf("%f", &discount) != 1 ||
        discount < 0 || discount > 100) {
        clearInput();
        printf("Invalid Discount!\n");
        return;
    }

    total = subtotal - (subtotal * discount / 100.0f);

    sprintf(sales[saleCount].billID, "B%04d", saleCount + 1);

    strcpy(sales[saleCount].customer, customer);
    strcpy(sales[saleCount].cashier, username);
    strcpy(sales[saleCount].medicineID, id);

    sales[saleCount].quantity = qty;
    sales[saleCount].unitPrice = medicines[found].price;
    sales[saleCount].discount = discount;
    sales[saleCount].total = total;

    printf("Sale Date (DD-MM-YYYY): ");
    scanf("%14s", sales[saleCount].date);

    medicines[found].quantity -= qty;

    saleCount++;

    saveSales();
    saveMedicines();

    /* BILL GENERATION */

    printf("\n========================================\n");
    printf("          MEDICAL STORE BILL\n");
    printf("========================================\n");

    printf("Bill ID       : %s\n", sales[saleCount - 1].billID);
    printf("Customer      : %s\n", customer);
    printf("Cashier       : %s\n", username);
    printf("Medicine      : %s\n", medicines[found].name);
    printf("Quantity      : %d\n", qty);
    printf("Unit Price    : %.2f\n", medicines[found].price);
    printf("Subtotal      : %.2f\n", subtotal);
    printf("Discount      : %.2f%%\n", discount);
    printf("----------------------------------------\n");
    printf("Final Total   : %.2f\n", total);
    printf("Date          : %s\n", sales[saleCount - 1].date);
    printf("========================================\n");
    printf("       THANK YOU FOR SHOPPING!\n");
    printf("========================================\n");

    printf("Remaining Stock: %d\n", medicines[found].quantity);
}

void saveSales() {
    FILE *fp = fopen("sales.csv", "w");
    int i;

    if (fp == NULL) return;

    for (i = 0; i < saleCount; i++) {
        fprintf(fp, "%s,%s,%s,%s,%d,%.2f,%.2f,%.2f,%s\n",
                sales[i].billID,
                sales[i].customer,
                sales[i].cashier,
                sales[i].medicineID,
                sales[i].quantity,
                sales[i].unitPrice,
                sales[i].discount,
                sales[i].total,
                sales[i].date);
    }

    fclose(fp);
}

void loadSales() {
    FILE *fp = fopen("sales.csv", "r");
    char line[256];

    if (fp == NULL) return;

    saleCount = 0;

    while (saleCount < MAX_RECORDS &&
           fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%19[^,],%29[^,],%29[^,],%19[^,],%d,%f,%f,%f,%14[^\r\n]",
                   sales[saleCount].billID,
                   sales[saleCount].customer,
                   sales[saleCount].cashier,
                   sales[saleCount].medicineID,
                   &sales[saleCount].quantity,
                   &sales[saleCount].unitPrice,
                   &sales[saleCount].discount,
                   &sales[saleCount].total,
                   sales[saleCount].date) == 9) {
            saleCount++;
        }
    }

    fclose(fp);
}
