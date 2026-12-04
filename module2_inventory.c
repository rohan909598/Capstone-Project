/*
 * MODULE 2: MEDICINE & INVENTORY MANAGEMENT
 * Add / view / search / update / delete medicine, stock in/out, low stock alert
 */

#include "common.h"
#include "module1_auth.h"
#include "module2_inventory.h"
#include "module3_purchase.h"
#include "module4_sales.h"
#include "module5_reports.h"
#include "module6_common.h"
#include "module6_main.h"

int findMedicine(char key[]) {
    int i;

    for (i = 0; i < medicineCount; i++) {
        if (strcmp(medicines[i].id, key) == 0 ||
            strcmp(medicines[i].name, key) == 0) {
            return i;
        }
    }

    return -1;
}

void addMedicine() {
    int i, q;
    float price;

    if (medicineCount >= MAX_MEDICINES) {
        printf("Medicine Storage Full!\n");
        return;
    }

    printf("\n===== ADD MEDICINE =====\n");

    printf("Medicine ID: ");
    scanf("%19s", medicines[medicineCount].id);

    for (i = 0; i < medicineCount; i++) {
        if (strcmp(medicines[i].id,
                   medicines[medicineCount].id) == 0) {
            printf("Duplicate Medicine ID!\n");
            return;
        }
    }

    printf("Medicine Name: ");
    scanf(" %49[^\n]", medicines[medicineCount].name);

    printf("Category: ");
    scanf(" %29[^\n]", medicines[medicineCount].category);

    printf("Initial Quantity: ");
    if (scanf("%d", &q) != 1 || q < 0) {
        clearInput();
        printf("Invalid Quantity!\n");
        return;
    }

    printf("Unit Selling Price: ");
    if (scanf("%f", &price) != 1 || price < 0) {
        clearInput();
        printf("Invalid Price!\n");
        return;
    }

    medicines[medicineCount].quantity = q;
    medicines[medicineCount].price = price;

    printf("Expiry Date (DD-MM-YYYY): ");
    scanf("%14s", medicines[medicineCount].expiryDate);

    medicineCount++;
    saveMedicines();

    printf("Medicine Added Successfully!\n");
}

void viewMedicines() {
    int i;

    printf("\n================ MEDICINE LIST ================\n");

    if (medicineCount == 0) {
        printf("No Medicine Available!\n");
        return;
    }

    printf("%-12s %-20s %-15s %-10s %-10s %-15s\n",
           "ID", "Name", "Category", "Quantity", "Price", "Expiry");

    for (i = 0; i < medicineCount; i++) {
        printf("%-12s %-20.20s %-15.15s %-10d %-10.2f %-15s\n",
               medicines[i].id,
               medicines[i].name,
               medicines[i].category,
               medicines[i].quantity,
               medicines[i].price,
               medicines[i].expiryDate);
    }
}

void searchMedicine() {
    char key[50];
    int found;

    if (medicineCount == 0) {
        printf("No Medicine Available!\n");
        return;
    }

    printf("Enter Medicine ID or Name: ");
    scanf(" %49[^\n]", key);

    found = findMedicine(key);

    if (found == -1) {
        printf("Medicine Not Found!\n");
        return;
    }

    printf("\nMedicine Found!\n");
    printf("ID       : %s\n", medicines[found].id);
    printf("Name     : %s\n", medicines[found].name);
    printf("Category : %s\n", medicines[found].category);
    printf("Quantity : %d\n", medicines[found].quantity);
    printf("Price    : %.2f\n", medicines[found].price);
    printf("Expiry   : %s\n", medicines[found].expiryDate);
}

void updateMedicine() {
    char id[20];
    int found, q;
    float price;

    printf("Enter Medicine ID: ");
    scanf("%19s", id);

    found = findMedicine(id);

    if (found == -1) {
        printf("Medicine Not Found!\n");
        return;
    }

    printf("New Medicine Name: ");
    scanf(" %49[^\n]", medicines[found].name);

    printf("New Category: ");
    scanf(" %29[^\n]", medicines[found].category);

    printf("New Quantity: ");
    if (scanf("%d", &q) != 1 || q < 0) {
        clearInput();
        printf("Invalid Quantity!\n");
        return;
    }

    printf("New Price: ");
    if (scanf("%f", &price) != 1 || price < 0) {
        clearInput();
        printf("Invalid Price!\n");
        return;
    }

    medicines[found].quantity = q;
    medicines[found].price = price;

    printf("New Expiry Date: ");
    scanf("%14s", medicines[found].expiryDate);

    saveMedicines();

    printf("Medicine Updated Successfully!\n");
}

void deleteMedicine() {
    char id[20];
    int found, i;

    printf("Enter Medicine ID: ");
    scanf("%19s", id);

    found = findMedicine(id);

    if (found == -1) {
        printf("Medicine Not Found!\n");
        return;
    }

    for (i = found; i < medicineCount - 1; i++) {
        medicines[i] = medicines[i + 1];
    }

    medicineCount--;
    saveMedicines();

    printf("Medicine Deleted Successfully!\n");
}

void stockIn() {
    char id[20];
    int found, qty;

    printf("\n===== STOCK IN =====\n");

    printf("Enter Medicine ID: ");
    scanf("%19s", id);

    found = findMedicine(id);

    if (found == -1) {
        printf("Medicine Not Found!\n");
        return;
    }

    printf("Current Stock: %d\n", medicines[found].quantity);
    printf("Enter Stock Quantity: ");

    if (scanf("%d", &qty) != 1 || qty <= 0 ||
        qty > 1000000 || medicines[found].quantity > 1000000 - qty) {
        clearInput();
        printf("Invalid Quantity! Maximum stock limit is 1000000.\n");
        return;
    }

    medicines[found].quantity += qty;
    saveMedicines();

    printf("Stock Added Successfully!\n");
    printf("New Stock: %d\n", medicines[found].quantity);
}

void stockOut() {
    char id[20];
    int found, qty;

    printf("\n===== STOCK OUT =====\n");

    printf("Enter Medicine ID: ");
    scanf("%19s", id);

    found = findMedicine(id);

    if (found == -1) {
        printf("Medicine Not Found!\n");
        return;
    }

    printf("Available Stock: %d\n", medicines[found].quantity);
    printf("Enter Quantity to Remove: ");

    if (scanf("%d", &qty) != 1 || qty <= 0) {
        clearInput();
        printf("Invalid Quantity!\n");
        return;
    }

    if (qty > medicines[found].quantity) {
        printf("Insufficient Stock!\n");
        return;
    }

    medicines[found].quantity -= qty;
    saveMedicines();

    printf("Stock Updated Successfully!\n");
    printf("Remaining Stock: %d\n", medicines[found].quantity);
}

void lowStockAlert() {
    int i, found = 0;

    printf("\n===== LOW STOCK ALERT =====\n");

    for (i = 0; i < medicineCount; i++) {
        if (medicines[i].quantity <= 10) {
            printf("%s - %s - Stock: %d\n",
                   medicines[i].id,
                   medicines[i].name,
                   medicines[i].quantity);
            found = 1;
        }
    }

    if (!found) printf("No Low Stock Medicine!\n");
}
