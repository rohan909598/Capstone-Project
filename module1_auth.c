/*
 * MODULE 1: USER AUTHENTICATION & MANAGEMENT
 * Registration, Gmail validation, login, forgot password, password encryption, user management
 */

#include "common.h"
#include "module1_auth.h"
#include "module2_inventory.h"
#include "module3_purchase.h"
#include "module4_sales.h"
#include "module5_reports.h"
#include "module6_common.h"
#include "module6_main.h"

void encryptPassword(const char plain[], char encrypted[]) {
    const unsigned char key = 0x5A;
    int i;

    for (i = 0; plain[i] != '\0'; i++) {
        unsigned char value = ((unsigned char)plain[i]) ^ key;
        sprintf(encrypted + i * 2, "%02X", value);
    }

    encrypted[i * 2] = '\0';
}

int hexValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

int decryptPassword(const char encrypted[], char plain[], int size) {
    int len = (int)strlen(encrypted);
    int i;

    if (len % 2 != 0 || len / 2 >= size) {
        plain[0] = '\0';
        return 0;
    }

    for (i = 0; i < len; i += 2) {
        int high = hexValue(encrypted[i]);
        int low = hexValue(encrypted[i + 1]);

        if (high < 0 || low < 0) return 0;

        plain[i / 2] = (char)(((high * 16 + low) ^ 0x5A));
    }

    plain[len / 2] = '\0';
    return 1;
}

int strongPassword(char password[]) {
    int upper = 0, lower = 0, digit = 0, special = 0;
    int i;

    if (strlen(password) < 8) return 0;

    for (i = 0; password[i] != '\0'; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z')
            upper = 1;
        else if (password[i] >= 'a' && password[i] <= 'z')
            lower = 1;
        else if (password[i] >= '0' && password[i] <= '9')
            digit = 1;
        else
            special = 1;
    }

    return upper && lower && digit && special;
}

void readNewPassword(char result[]) {
    char password[PASSWORD_SIZE];
    char confirm[PASSWORD_SIZE];

    while (1) {
        printf("Enter Password: ");
        inputPassword(password, PASSWORD_SIZE);

        if (!strongPassword(password)) {
            printf("%s\n", PASSWORD_RULE);
            continue;
        }

        printf("Confirm Password: ");
        inputPassword(confirm, PASSWORD_SIZE);

        if (strcmp(password, confirm) != 0) {
            printf("Password Does Not Match!\n");
            continue;
        }

        strcpy(result, password);
        return;
    }
}

int isValidGmail(const char email[]) {
    size_t len = strlen(email);
    const char domain[] = "@gmail.com";
    size_t domainLen = strlen(domain);

    /* Email must have a non-empty name before @gmail.com. */
    if (len <= domainLen) return 0;

    return strcmp(email + len - domainLen, domain) == 0;
}

void registration(int role) {
    int i;
    char password[PASSWORD_SIZE];

    /* The first account must be Admin; later Admin self-registration is blocked. */
    if (count == 0 && role != 1) {
        printf("Please Create The Admin Account First!\n");
        return;
    }

    if (role == 1 && count > 0) {
        printf("Admin Registration Is Disabled After Initial Setup!\n");
        return;
    }

    if (count >= MAX_USERS) {
        printf("User Limit Reached!\n");
        return;
    }

    printf("\n===== REGISTRATION =====\n");

    printf("Enter Username: ");
    scanf("%29s", users[count].username);

    while (1) {
        printf("Enter Email (must end with @gmail.com): ");
        scanf("%49s", users[count].email);

        if (isValidGmail(users[count].email)) {
            break;
        }

        printf("Invalid Email! Please use an email ending with @gmail.com.\n");
    }

    for (i = 0; i < count; i++) {
        if (strcmp(users[i].username, users[count].username) == 0 ||
            strcmp(users[i].email, users[count].email) == 0) {
            printf("Username or Email Already Exists!\n");
            return;
        }
    }

    printf("%s\n", PASSWORD_RULE);
    readNewPassword(password);

    encryptPassword(password, users[count].password);

    printf("Set Security Code: ");
    scanf("%29s", users[count].security_code);

    if (!getRoleName(role, users[count].role)) return;

    count++;
    saveUsers();

    printf("\nRegistration Successful!\n");
}

int forgotPassword(int found) {
    char code[30];
    char password[PASSWORD_SIZE];

    printf("Enter Security Code: ");
    scanf("%29s", code);

    if (strcmp(code, users[found].security_code) != 0) {
        printf("Wrong Security Code!\n");
        return 0;
    }

    printf("%s\n", PASSWORD_RULE);
    readNewPassword(password);

    encryptPassword(password, users[found].password);
    saveUsers();

    printf("Password Changed Successfully!\n");
    return 1;
}

void viewUsers() {
    int i;

    printf("\n===== REGISTERED USERS =====\n");

    if (count == 0) {
        printf("No Registered Users!\n");
        return;
    }

    printf("%-20s %-30s %-15s\n",
           "Username", "Email", "Role");

    for (i = 0; i < count; i++) {
        printf("%-20s %-30s %-15s\n",
               users[i].username,
               users[i].email,
               users[i].role);
    }
}

void deleteUser() {
    char username[30];
    int i, found = -1;

    printf("Enter Username to Delete: ");
    scanf("%29s", username);

    for (i = 0; i < count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("User Not Found!\n");
        return;
    }

    if (strcmp(users[found].role, "Admin") == 0) {
        printf("Admin Account Cannot Be Deleted Here!\n");
        return;
    }

    for (i = found; i < count - 1; i++) {
        users[i] = users[i + 1];
    }

    count--;
    saveUsers();

    printf("User Deleted Successfully!\n");
}

void userManagement() {
    int choice;

    while (1) {
        printf("\n===== USER MANAGEMENT =====\n");
        printf("1. View All Users\n");
        printf("2. Delete User\n");
        printf("0. Back\n");

        printf("Enter Choice: ");
        choice = getNumber();

        if (choice == 1) viewUsers();
        else if (choice == 2) deleteUser();
        else if (choice == 0) return;
        else printf("Invalid Choice!\n");
    }
}

void login(int role) {
    char username[50];
    char password[PASSWORD_SIZE];
    char decrypted[PASSWORD_SIZE];
    char selectedRole[20];

    int found = -1;
    int attempts = 3;
    int choice, i;

    getRoleName(role, selectedRole);

    printf("\n===== LOGIN =====\n");

    printf("Enter Username or Email: ");
    scanf("%49s", username);

    for (i = 0; i < count; i++) {
        if ((strcmp(users[i].username, username) == 0 ||
             strcmp(users[i].email, username) == 0) &&
            strcmp(users[i].role, selectedRole) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Account Not Found!\n");
        return;
    }

    while (attempts > 0) {
        printf("Enter Password: ");
        inputPassword(password, PASSWORD_SIZE);

        if (decryptPassword(users[found].password,
                            decrypted, PASSWORD_SIZE) &&
            strcmp(decrypted, password) == 0) {

            printf("\nLogin Successful!\n");

            dashboard(selectedRole, users[found].username);
            return;
        }

        attempts--;
        printf("Wrong Password! Remaining Attempts: %d\n",
               attempts);
    }

    printf("\n1. Forgot Password\n");
    printf("0. Back\n");
    printf("Enter Choice: ");

    choice = getNumber();

    if (choice == 1) {
        if (forgotPassword(found)) {
            printf("Please Login Again With Your New Password.\n");
        }
    }
}
