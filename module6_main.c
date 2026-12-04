/*
 * MODULE 6: MAIN SYSTEM, MENUS & NAVIGATION
 * Main menu, role-based dashboard, system navigation
 */

#include "common.h"
#include "module1_auth.h"
#include "module2_inventory.h"
#include "module3_purchase.h"
#include "module4_sales.h"
#include "module5_reports.h"
#include "module6_common.h"
#include "module6_main.h"

void inventoryMenu() {
    int choice;

    while (1) {
        printf("\n===== INVENTORY & STOCK MANAGEMENT =====\n");
        printf("1. Stock In\n");
        printf("2. Stock Out\n");
        printf("3. Low Stock Alert\n");
        printf("4. View Stock\n");
        printf("0. Back\n");

        printf("Enter Choice: ");
        choice = getNumber();

        switch (choice) {
            case 1: stockIn(); break;
            case 2: stockOut(); break;
            case 3: lowStockAlert(); break;
            case 4: viewMedicines(); break;
            case 0: return;
            default: printf("Invalid Choice!\n");
        }
    }
}

void medicineMenu() {
    int choice;

    while (1) {
        printf("\n===== MEDICINE MANAGEMENT =====\n");
        printf("1. Add Medicine\n");
        printf("2. View Medicine\n");
        printf("3. Search Medicine\n");
        printf("4. Update Medicine\n");
        printf("5. Delete Medicine\n");
        printf("0. Back\n");

        printf("Enter Choice: ");
        choice = getNumber();

        switch (choice) {
            case 1: addMedicine(); break;
            case 2: viewMedicines(); break;
            case 3: searchMedicine(); break;
            case 4: updateMedicine(); break;
            case 5: deleteMedicine(); break;
            case 0: return;
            default: printf("Invalid Choice!\n");
        }
    }
}

void dashboard(char role[], char username[]) {
    int choice;

    while (1) {
        printf("\n====================================\n");
        printf("          %s DASHBOARD\n", role);
        printf("====================================\n");

        if (strcmp(role, "Admin") == 0) {
            printf("1. Manage Users\n");
            printf("2. Generate Reports\n");
            printf("3. View Medicines\n");
            printf("4. View Stock\n");
        }

        else if (strcmp(role, "Pharmacist") == 0) {
            printf("1. Medicine Management\n");
            printf("2. Inventory & Stock Management\n");
            printf("3. Purchase Management\n");
            printf("4. Expiry Management\n");
            printf("5. Generate Reports\n");
        }

        else if (strcmp(role, "Supplier") == 0) {
            printf("1. Record Medicine Purchase\n");
            printf("2. View Medicines\n");
        }

        else if (strcmp(role, "Customer") == 0) {
            printf("1. Search Medicine\n");
            printf("2. Purchase Medicine\n");
        }

        else if (strcmp(role, "Cashier") == 0) {
            printf("1. Process Sales & Generate Bill\n");
            printf("2. View Medicines\n");
            printf("3. Generate Sales Report\n");
        }

        printf("0. Logout\n");
        printf("Enter Choice: ");

        choice = getNumber();

        if (choice == 0) {
            printf("Logged Out Successfully!\n");
            return;
        }

        /* ADMIN */

        if (strcmp(role, "Admin") == 0) {
            switch (choice) {
                case 1: userManagement(); break;
                case 2: generateReport(); break;
                case 3: viewMedicines(); break;
                case 4: stockReport(); break;
                default: printf("Invalid Choice!\n");
            }
        }

        /* PHARMACIST */

        else if (strcmp(role, "Pharmacist") == 0) {
            switch (choice) {
                case 1: medicineMenu(); break;
                case 2: inventoryMenu(); break;
                case 3: recordPurchase(); break;
                case 4: expiryManagement(); break;
                case 5: generateReport(); break;
                default: printf("Invalid Choice!\n");
            }
        }

        /* SUPPLIER */

        else if (strcmp(role, "Supplier") == 0) {
            switch (choice) {
                case 1: recordPurchase(); break;
                case 2: viewMedicines(); break;
                default: printf("Invalid Choice!\n");
            }
        }

        /* CUSTOMER */

        else if (strcmp(role, "Customer") == 0) {
            switch (choice) {
                case 1: searchMedicine(); break;
                case 2: processSale(username, 1); break;
                default: printf("Invalid Choice!\n");
            }
        }

        /* CASHIER */

        else if (strcmp(role, "Cashier") == 0) {
            switch (choice) {
                case 1: processSale(username, 0); break;
                case 2: viewMedicines(); break;
                case 3: salesReport(); break;
                default: printf("Invalid Choice!\n");
            }
        }
    }
}

int main() {
    int role, choice;

    loadUsers();
    loadMedicines();
    loadPurchases();
    loadSales();

    while (1) {
        printf("\n========================================\n");
        printf("      MEDICAL STORE MANAGEMENT SYSTEM\n");
        printf("========================================\n");

        printf("1. Admin\n");
        printf("2. Pharmacist\n");
        printf("3. Supplier\n");
        printf("4. Customer\n");
        printf("5. Cashier\n");
        printf("0. Exit\n");

        printf("\nSelect Your Role: ");
        role = getNumber();

        if (role == 0) {
            printf("\nThank You For Using Our System!\n");
            break;
        }

        if (role < 1 || role > 5) {
            printf("Invalid Role!\n");
            continue;
        }

        printf("\n===== ACCOUNT MENU =====\n");
        printf("1. Registration\n");
        printf("2. Login\n");
        printf("0. Back\n");

        printf("Enter Choice: ");
        choice = getNumber();

        if (choice == 1) {
            registration(role);
        }

        else if (choice == 2) {
            login(role);
        }

        else if (choice == 0) {
            continue;
        }

        else {
            printf("Invalid Choice!\n");
        }
    }

    return 0;
}
