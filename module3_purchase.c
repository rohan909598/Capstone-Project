/*
 * MODULE 3: PURCHASE & SUPPLIER MANAGEMENT
 * Record purchase, supplier information, purchase file handling
 */

#include "common.h"
#include "module1_auth.h"
#include "module2_inventory.h"
#include "module3_purchase.h"
#include "module4_sales.h"
#include "module5_reports.h"
#include "module6_common.h"
#include "module6_main.h"

void recordPurchase() {
    char id[20];
    int found, qty;
    float cost;

    if (purchaseCount >= MAX_RECORDS) {
        printf("Purchase Record Full!\n");
        return;
    }

    printf("\n===== PURCHASE MANAGEMENT =====\n");

    printf("Enter Medicine ID: ");
    scanf("%19s", id);

    found = findMedicine(id);

    if (found == -1) {
        printf("Medicine Not Found! Add Medicine First.\n");
        return;
    }

    printf("Supplier Name: ");
    scanf(" %29[^\n]", purchases[purchaseCount].supplier);

    printf("Purchase Quantity: ");
    if (scanf("%d", &qty) != 1 || qty <= 0 ||
        medicines[found].quantity > 1000000 - qty) {
        clearInput();
        printf("Invalid Quantity!\n");
        return;
    }

    printf("Purchase Unit Cost: ");
    if (scanf("%f", &cost) != 1 || cost < 0) {
        clearInput();
        printf("Invalid Cost!\n");
        return;
    }

    strcpy(purchases[purchaseCount].medicineID, id);
    purchases[purchaseCount].quantity = qty;
    purchases[purchaseCount].unitCost = cost;

    printf("Purchase Date (DD-MM-YYYY): ");
    scanf("%14s", purchases[purchaseCount].date);

    medicines[found].quantity += qty;

    purchaseCount++;

    savePurchases();
    saveMedicines();

    printf("\nPurchase Recorded Successfully!\n");
    printf("Stock Updated: %d\n", medicines[found].quantity);
}

void savePurchases() {
    FILE *fp = fopen("purchases.csv", "w");
    int i;

    if (fp == NULL) return;

    for (i = 0; i < purchaseCount; i++) {
        fprintf(fp, "%s,%s,%d,%.2f,%s\n",
                purchases[i].medicineID,
                purchases[i].supplier,
                purchases[i].quantity,
                purchases[i].unitCost,
                purchases[i].date);
    }

    fclose(fp);
}

void loadPurchases() {
    FILE *fp = fopen("purchases.csv", "r");
    char line[256];

    if (fp == NULL) return;

    purchaseCount = 0;

    while (purchaseCount < MAX_RECORDS &&
           fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%19[^,],%29[^,],%d,%f,%14[^\r\n]",
                   purchases[purchaseCount].medicineID,
                   purchases[purchaseCount].supplier,
                   &purchases[purchaseCount].quantity,
                   &purchases[purchaseCount].unitCost,
                   purchases[purchaseCount].date) == 5) {
            purchaseCount++;
        }
    }

    fclose(fp);
}
