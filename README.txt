MEDICAL STORE MANAGEMENT SYSTEM - MODULAR VERSION
All function bodies are copied unchanged from medical_store_management_system_gmail_validation.c

FILES
common.h             includes, #defines, structures, extern globals (shared by all modules)
module1_auth         encryptPassword, hexValue, decryptPassword, strongPassword, readNewPassword,
                     isValidGmail, registration, forgotPassword, viewUsers, deleteUser,
                     userManagement, login
module2_inventory    findMedicine, addMedicine, viewMedicines, searchMedicine, updateMedicine,
                     deleteMedicine, stockIn, stockOut, lowStockAlert
module3_purchase     recordPurchase, savePurchases, loadPurchases
module4_sales        processSale, saveSales, loadSales
module5_reports      isLeapYear, dateToDays, expiryManagement, generateReport, salesReport,
                     purchaseReport, stockReport
module6_common       global variables, clearInput, getNumber, getRoleName, inputPassword,
                     saveUsers, loadUsers, saveMedicines, loadMedicines (CSV handling)
module6_main         inventoryMenu, medicineMenu, dashboard, main

BUILD (Windows, MinGW - needed for conio.h)
  gcc -o medical_store module1_auth.c module2_inventory.c module3_purchase.c module4_sales.c module5_reports.c module6_common.c module6_main.c
  or: mingw32-make
In Code::Blocks / Dev-C++: add all .c and .h files to one project and build.
CSV files (users, medicines, purchases, sales) are created in the folder you run the program from.
