#include "system.h"

int loadInvoices(Invoice list[]) {
    FILE *fp = fopen(INVOICE_FILE, "rb");
    int count = 0;
    if (fp == NULL) {
        return 0;
    }
    while (count < MAX_INVOICES && fread(&list[count], sizeof(Invoice), 1, fp) == 1) {
        count++;
    }
    fclose(fp);
    return count;
}

void saveInvoices(Invoice list[], int count) {
    FILE *fp = fopen(INVOICE_FILE, "wb");
    if (fp == NULL) {
        printf("\nError saving invoice register.\n");
        return;
    }
    if (count > 0) {
        fwrite(list, sizeof(Invoice), count, fp);
    }
    fclose(fp);
}

int loadExpenses(Expense list[]) {
    FILE *fp = fopen(EXPENSE_FILE, "rb");
    int count = 0;
    if (fp == NULL) {
        return 0;
    }
    while (count < MAX_EXPENSES && fread(&list[count], sizeof(Expense), 1, fp) == 1) {
        count++;
    }
    fclose(fp);
    return count;
}

void saveExpenses(Expense list[], int count) {
    FILE *fp = fopen(EXPENSE_FILE, "wb");
    if (fp == NULL) {
        printf("\nError saving expenses database.\n");
        return;
    }
    if (count > 0) {
        fwrite(list, sizeof(Expense), count, fp);
    }
    fclose(fp);
}

void generateInvoice(Rental r) {
    Vehicle vList[MAX_VEHICLES];
    Customer cList[MAX_CUSTOMERS];
    Invoice iList[MAX_INVOICES];
    int vCount = loadVehicles(vList);
    int cCount = loadCustomers(cList);
    int iCount = loadInvoices(iList);
    int vIdx = findVehicleIndexById(vList, vCount, r.vehicleId);
    int cIdx = findCustomerIndexById(cList, cCount, r.customerId);
    Invoice inv;
    int lateDays = 0;
    float subtotal = 0.0;
    char exportChoice;

    if (vIdx == -1 || cIdx == -1) {
        printf("Data link missing for invoice.\n");
        return;
    }

    inv.invoiceId = (iCount == 0) ? 5001 : iList[iCount - 1].invoiceId + 1;
    inv.rentalId = r.rentalId;
    inv.customerId = r.customerId;
    inv.vehicleId = r.vehicleId;
    strcpy(inv.customerName, cList[cIdx].name);
    snprintf(inv.vehicleName, sizeof(inv.vehicleName), "%s %s", vList[vIdx].brand, vList[vIdx].model);
    strcpy(inv.date, r.returnDate);

    inv.plannedDays = r.plannedDays;
    inv.actualDays = r.actualDays;
    inv.baseRent = vList[vIdx].rentPerDay * r.actualDays;
    inv.driverCharge = r.withDriver ? (500.0f * r.actualDays) : 0.0f;
    inv.insuranceCharge = r.withInsurance ? (300.0f * r.actualDays) : 0.0f;
    inv.damageFee = r.damageFee;

    if (r.actualDays > r.plannedDays) {
        lateDays = r.actualDays - r.plannedDays;
        if (lateDays <= 3) {
            inv.lateFine = lateDays * 300.0f;
        } else if (lateDays <= 7) {
            inv.lateFine = (3 * 300.0f) + ((lateDays - 3) * 500.0f);
        } else {
            inv.lateFine = (3 * 300.0f) + (4 * 500.0f) + ((lateDays - 7) * 800.0f);
        }
    } else {
        inv.lateFine = 0.0f;
    }

    inv.discount = 0.0f;
    if (cList[cIdx].isVIP) {
        inv.discount += inv.baseRent * 0.10f;
    }
    if (r.actualDays >= 7) {
        inv.discount += inv.baseRent * 0.05f;
    }

    subtotal = inv.baseRent + inv.driverCharge + inv.insuranceCharge + inv.lateFine + inv.damageFee - inv.discount;
    inv.vat = subtotal * 0.05f;
    inv.totalAmount = subtotal + inv.vat;

    printf("\nInvoice Total: %.2f\n", inv.totalAmount);
    printf("Enter Payment Amount Received Now: ");
    scanf("%f", &inv.paidAmount);
    clearInputBuffer();

    if (inv.paidAmount >= inv.totalAmount) {
        inv.paidAmount = inv.totalAmount;
        inv.paymentStatus = 1;
    } else if (inv.paidAmount > 0) {
        inv.paymentStatus = 2;
    } else {
        inv.paidAmount = 0.0f;
        inv.paymentStatus = 0;
    }

    iList[iCount++] = inv;
    saveInvoices(iList, iCount);

    printReceipt(inv);

    printf("Print/Export receipt to a text file? (y/n): ");
    scanf("%c", &exportChoice);
    clearInputBuffer();
    if (exportChoice == 'y' || exportChoice == 'Y') {
        exportReceiptToFile(inv);
    }
    pauseScreen();
}

void printReceipt(Invoice inv) {
    char payStatus[15];
    if (inv.paymentStatus == 1) strcpy(payStatus, "PAID");
    else if (inv.paymentStatus == 2) strcpy(payStatus, "PARTIAL");
    else strcpy(payStatus, "UNPAID");

    printf("\n");
    printLine(56);
    printf("           VEHICLE RENTING SYSTEM - OFFICIAL RECEIPT\n");
    printLine(56);
    printf("Invoice ID   : %-10d   Date      : %s\n", inv.invoiceId, inv.date);
    printf("Rental ID    : %-10d   Status    : %s\n", inv.rentalId, payStatus);
    printf("Customer     : %s (ID: %d)\n", inv.customerName, inv.customerId);
    printf("Vehicle      : %s (ID: %d)\n", inv.vehicleName, inv.vehicleId);
    printf("Duration     : Planned %d days | Used %d days\n", inv.plannedDays, inv.actualDays);
    printLine(56);
    printf("Base Rental Cost          : %12.2f\n", inv.baseRent);
    printf("Driver Service Fee        : %12.2f\n", inv.driverCharge);
    printf("Insurance Protection      : %12.2f\n", inv.insuranceCharge);
    printf("Late Overstay Fine        : %12.2f\n", inv.lateFine);
    printf("Damage / Clean Fee        : %12.2f\n", inv.damageFee);
    printf("Discount Applied          : -%11.2f\n", inv.discount);
    printf("Govt VAT (5%%)             : %12.2f\n", inv.vat);
    printLine(56);
    printf("TOTAL AMOUNT PAYABLE      : %12.2f\n", inv.totalAmount);
    printf("AMOUNT PAID               : %12.2f\n", inv.paidAmount);
    printf("OUTSTANDING BALANCE       : %12.2f\n", inv.totalAmount - inv.paidAmount);
    printLine(56);
}

void exportReceiptToFile(Invoice inv) {
    char filename[40];
    FILE *fp;

    snprintf(filename, sizeof(filename), "receipt_%d.txt", inv.invoiceId);
    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Failed to generate receipt file!\n");
        return;
    }

    fprintf(fp, "========================================================\n");
    fprintf(fp, "           VEHICLE RENTING SYSTEM - OFFICIAL RECEIPT\n");
    fprintf(fp, "========================================================\n");
    fprintf(fp, "Invoice ID   : %d\n", inv.invoiceId);
    fprintf(fp, "Rental ID    : %d\n", inv.rentalId);
    fprintf(fp, "Date         : %s\n", inv.date);
    fprintf(fp, "Customer     : %s (ID: %d)\n", inv.customerName, inv.customerId);
    fprintf(fp, "Vehicle      : %s (ID: %d)\n", inv.vehicleName, inv.vehicleId);
    fprintf(fp, "Duration     : Planned %d days | Used %d days\n", inv.plannedDays, inv.actualDays);
    fprintf(fp, "--------------------------------------------------------\n");
    fprintf(fp, "Base Rental Cost          : %12.2f\n", inv.baseRent);
    fprintf(fp, "Driver Service Fee        : %12.2f\n", inv.driverCharge);
    fprintf(fp, "Insurance Protection      : %12.2f\n", inv.insuranceCharge);
    fprintf(fp, "Late Overstay Fine        : %12.2f\n", inv.lateFine);
    fprintf(fp, "Damage / Clean Fee        : %12.2f\n", inv.damageFee);
    fprintf(fp, "Discount Applied          : -%11.2f\n", inv.discount);
    fprintf(fp, "Govt VAT (5%%)             : %12.2f\n", inv.vat);
    fprintf(fp, "--------------------------------------------------------\n");
    fprintf(fp, "TOTAL AMOUNT PAYABLE      : %12.2f\n", inv.totalAmount);
    fprintf(fp, "AMOUNT PAID               : %12.2f\n", inv.paidAmount);
    fprintf(fp, "OUTSTANDING BALANCE       : %12.2f\n", inv.totalAmount - inv.paidAmount);
    fprintf(fp, "========================================================\n");

    fclose(fp);
    printf("Saved receipt text document as '%s'!\n", filename);
}

void billingMenu() {
    int choice;
    while (1) {
        printf("\n");
        printLine(55);
        printf("             BILLING & PAYMENTS WORKSPACE\n");
        printLine(55);
        printf("  1. View All Invoices\n");
        printf("  2. Search & Re-print Invoice by ID\n");
        printf("  3. Record Due Balance Settlement\n");
        printf("  4. View All Unpaid / Due Invoices\n");
        printf("  0. Back to Admin Workspace\n");
        printLine(55);
        printf("Enter selection: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: viewAllInvoices(); break;
            case 2: searchInvoice(); break;
            case 3: recordPayment(); break;
            case 4: viewPendingInvoices(); break;
            case 0: return;
            default: printf("\nInvalid option!\n");
        }
    }
}

void viewAllInvoices() {
    Invoice list[MAX_INVOICES];
    int count = loadInvoices(list);
    int i;

    if (count == 0) {
        printf("\nNo invoices generated yet.\n");
        pauseScreen();
        return;
    }

    printf("\n%-7s %-7s %-18s %-12s %-10s %-10s %-8s\n",
           "InvID", "RentID", "Customer", "Date", "Total", "Paid", "Status");
    printLine(80);
    for (i = 0; i < count; i++) {
        char st[10];
        if (list[i].paymentStatus == 1) strcpy(st, "PAID");
        else if (list[i].paymentStatus == 2) strcpy(st, "PARTIAL");
        else strcpy(st, "UNPAID");

        printf("%-7d %-7d %-18s %-12s %-10.2f %-10.2f %-8s\n",
               list[i].invoiceId, list[i].rentalId, list[i].customerName,
               list[i].date, list[i].totalAmount, list[i].paidAmount, st);
    }
    printLine(80);
    pauseScreen();
}

void searchInvoice() {
    Invoice list[MAX_INVOICES];
    int count = loadInvoices(list);
    int id, i, found = 0;

    printf("\nEnter Invoice ID: ");
    scanf("%d", &id);
    clearInputBuffer();

    for (i = 0; i < count; i++) {
        if (list[i].invoiceId == id) {
            printReceipt(list[i]);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Invoice #%d does not exist.\n", id);
    }
    pauseScreen();
}

void recordPayment() {
    Invoice list[MAX_INVOICES];
    int count = loadInvoices(list);
    int id, i, idx = -1;
    float amt;

    printf("\nEnter Invoice ID for due payment: ");
    scanf("%d", &id);
    clearInputBuffer();

    for (i = 0; i < count; i++) {
        if (list[i].invoiceId == id) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Invoice not found!\n");
        pauseScreen();
        return;
    }

    if (list[idx].paymentStatus == 1) {
        printf("This invoice is completely settled!\n");
        pauseScreen();
        return;
    }

    printf("Due Remaining: %.2f\n", list[idx].totalAmount - list[idx].paidAmount);
    printf("Enter Payment Collected: ");
    scanf("%f", &amt);
    clearInputBuffer();

    if (amt <= 0) {
        printf("Amount must be positive!\n");
        pauseScreen();
        return;
    }

    list[idx].paidAmount += amt;
    if (list[idx].paidAmount >= list[idx].totalAmount) {
        list[idx].paidAmount = list[idx].totalAmount;
        list[idx].paymentStatus = 1;
    } else {
        list[idx].paymentStatus = 2;
    }

    saveInvoices(list, count);
    printf("Payment updated. Remaining due: %.2f\n", list[idx].totalAmount - list[idx].paidAmount);
    pauseScreen();
}

void viewPendingInvoices() {
    Invoice list[MAX_INVOICES];
    int count = loadInvoices(list);
    int i, found = 0;
    float totalDue = 0;

    printf("\n%-7s %-18s %-12s %-10s %-10s %-10s\n",
           "InvID", "Customer", "Date", "Total", "Paid", "Due");
    printLine(75);
    for (i = 0; i < count; i++) {
        if (list[i].paymentStatus != 1) {
            float due = list[i].totalAmount - list[i].paidAmount;
            totalDue += due;
            printf("%-7d %-18s %-12s %-10.2f %-10.2f %-10.2f\n",
                   list[i].invoiceId, list[i].customerName, list[i].date,
                   list[i].totalAmount, list[i].paidAmount, due);
            found++;
        }
    }
    printLine(75);
    if (found == 0) {
        printf("Clear! No unpaid balances.\n");
    } else {
        printf("Total Outstanding Receivables: %.2f\n", totalDue);
    }
    pauseScreen();
}

void customerViewMyInvoices(int custId) {
    Invoice list[MAX_INVOICES];
    int count = loadInvoices(list);
    int i, found = 0;

    printf("\n%-7s %-7s %-12s %-10s %-10s %-8s\n",
           "InvID", "RentID", "Date", "Total", "Paid", "Status");
    printLine(65);
    for (i = 0; i < count; i++) {
        if (list[i].customerId == custId) {
            char st[10];
            if (list[i].paymentStatus == 1) strcpy(st, "PAID");
            else if (list[i].paymentStatus == 2) strcpy(st, "PARTIAL");
            else strcpy(st, "UNPAID");

            printf("%-7d %-7d %-12s %-10.2f %-10.2f %-8s\n",
                   list[i].invoiceId, list[i].rentalId, list[i].date,
                   list[i].totalAmount, list[i].paidAmount, st);
            found++;
        }
    }
    printLine(65);
    if (found == 0) {
        printf("No invoices on record for your account.\n");
    }
    pauseScreen();
}

void expenseMenu() {
    int choice;
    while (1) {
        printf("\n");
        printLine(55);
        printf("              COMPANY EXPENSES LOG\n");
        printLine(55);
        printf("  1. Record an Expense\n");
        printf("  2. View Full Expense History\n");
        printf("  0. Back to Admin Workspace\n");
        printLine(55);
        printf("Option: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addExpense(); break;
            case 2: viewAllExpenses(); break;
            case 0: return;
            default: printf("\nInvalid option!\n");
        }
    }
}

void addExpense() {
    Expense list[MAX_EXPENSES];
    int count = loadExpenses(list);
    Expense e;

    if (count >= MAX_EXPENSES) {
        printf("Expense register full!\n");
        pauseScreen();
        return;
    }

    e.expenseId = (count == 0) ? 9001 : list[count - 1].expenseId + 1;

    printf("\nCategory (Fuel / Workshop / Salaries / Office / Tax): ");
    fgets(e.category, sizeof(e.category), stdin);
    e.category[strcspn(e.category, "\n")] = '\0';

    printf("Description of Cost: ");
    fgets(e.description, sizeof(e.description), stdin);
    e.description[strcspn(e.description, "\n")] = '\0';

    printf("Date (DD-MM-YYYY): ");
    fgets(e.date, sizeof(e.date), stdin);
    e.date[strcspn(e.date, "\n")] = '\0';

    printf("Amount: ");
    scanf("%f", &e.amount);
    clearInputBuffer();

    list[count++] = e;
    saveExpenses(list, count);
    printf("Expense logged under record #%d.\n", e.expenseId);
    pauseScreen();
}

void viewAllExpenses() {
    Expense list[MAX_EXPENSES];
    int count = loadExpenses(list);
    int i;
    float total = 0;

    if (count == 0) {
        printf("\nNo business expenses logged.\n");
        pauseScreen();
        return;
    }

    printf("\n%-7s %-12s %-12s %-10s %-30s\n",
           "ExpID", "Category", "Date", "Amount", "Description");
    printLine(78);
    for (i = 0; i < count; i++) {
        printf("%-7d %-12s %-12s %-10.2f %-30s\n",
               list[i].expenseId, list[i].category, list[i].date,
               list[i].amount, list[i].description);
        total += list[i].amount;
    }
    printLine(78);
    printf("Total Expenditure Recorded: %.2f\n", total);
    pauseScreen();
}

void reportsMenu() {
    int choice;
    while (1) {
        printf("\n");
        printLine(55);
        printf("          EXECUTIVE REPORTS & ANALYTICS\n");
        printLine(55);
        printf("  1. Profit & Loss Statement\n");
        printf("  2. Vehicle Category Revenue Share\n");
        printf("  3. Top Performing Rented Vehicles\n");
        printf("  4. Overstay Fines & Damage Recovery Log\n");
        printf("  5. Export Full System Summary File\n");
        printf("  0. Back to Admin Workspace\n");
        printLine(55);
        printf("Enter selection: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: financialSummaryReport(); break;
            case 2: categoryRevenueReport(); break;
            case 3: topVehiclesReport(); break;
            case 4: lateFineReport(); break;
            case 5: exportFullReport(); break;
            case 0: return;
            default: printf("\nInvalid option!\n");
        }
    }
}

void financialSummaryReport() {
    Invoice iList[MAX_INVOICES];
    Expense eList[MAX_EXPENSES];
    Maintenance mList[MAX_MAINT];
    int iCount = loadInvoices(iList);
    int eCount = loadExpenses(eList);
    int mCount = loadMaintenance(mList);
    int i;
    float totalBilled = 0, totalCollected = 0, totalPending = 0;
    float totalExp = 0, totalMaint = 0, netProfit = 0;

    for (i = 0; i < iCount; i++) {
        totalBilled += iList[i].totalAmount;
        totalCollected += iList[i].paidAmount;
        totalPending += (iList[i].totalAmount - iList[i].paidAmount);
    }
    for (i = 0; i < eCount; i++) totalExp += eList[i].amount;
    for (i = 0; i < mCount; i++) totalMaint += mList[i].cost;

    netProfit = totalCollected - (totalExp + totalMaint);

    printf("\n");
    printLine(55);
    printf("           COMPANY FINANCIAL PERFORMANCE\n");
    printLine(55);
    printf("Total Invoices Issued    : %d\n", iCount);
    printf("Total Revenue Invoiced   : %12.2f\n", totalBilled);
    printf("Cash Collected In Hand   : %12.2f\n", totalCollected);
    printf("Uncollected Receivables  : %12.2f\n", totalPending);
    printLine(55);
    printf("General Operating Costs  : %12.2f\n", totalExp);
    printf("Workshop Servicing Costs : %12.2f\n", totalMaint);
    printf("Total Expenses           : %12.2f\n", totalExp + totalMaint);
    printLine(55);
    printf("NET PROFIT / LOSS        : %12.2f\n", netProfit);
    printLine(55);
    pauseScreen();
}

void categoryRevenueReport() {
    Vehicle vList[MAX_VEHICLES];
    Invoice iList[MAX_INVOICES];
    int vCount = loadVehicles(vList);
    int iCount = loadInvoices(iList);
    int i, vIdx;
    float carRev = 0, suvRev = 0, bikeRev = 0, vanRev = 0, truckRev = 0, otherRev = 0;

    for (i = 0; i < iCount; i++) {
        vIdx = findVehicleIndexById(vList, vCount, iList[i].vehicleId);
        if (vIdx != -1) {
            if (strcmp(vList[vIdx].category, "Car") == 0) carRev += iList[i].totalAmount;
            else if (strcmp(vList[vIdx].category, "SUV") == 0) suvRev += iList[i].totalAmount;
            else if (strcmp(vList[vIdx].category, "Bike") == 0) bikeRev += iList[i].totalAmount;
            else if (strcmp(vList[vIdx].category, "Van") == 0) vanRev += iList[i].totalAmount;
            else if (strcmp(vList[vIdx].category, "Truck") == 0) truckRev += iList[i].totalAmount;
            else otherRev += iList[i].totalAmount;
        }
    }

    printf("\n");
    printLine(50);
    printf("        REVENUE BY VEHICLE CATEGORY\n");
    printLine(50);
    printf("Sedan / Hatchback Car : %12.2f\n", carRev);
    printf("SUV / Crossover       : %12.2f\n", suvRev);
    printf("Motorcycles           : %12.2f\n", bikeRev);
    printf("Passenger Vans        : %12.2f\n", vanRev);
    printf("Commercial Trucks     : %12.2f\n", truckRev);
    printf("Other Categories      : %12.2f\n", otherRev);
    printLine(50);
    pauseScreen();
}

void topVehiclesReport() {
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    int i, j;
    Vehicle temp;

    if (count == 0) {
        printf("\nFleet is empty.\n");
        pauseScreen();
        return;
    }

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (list[j].totalRents < list[j + 1].totalRents) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printf("\n--- Most Rented Popular Vehicles ---\n");
    printf("%-6s %-15s %-15s %-10s %-12s\n", "ID", "Brand", "Model", "Category", "Times Rented");
    printLine(65);
    for (i = 0; i < count && i < 10; i++) {
        printf("%-6d %-15s %-15s %-10s %-12d\n",
               list[i].id, list[i].brand, list[i].model, list[i].category, list[i].totalRents);
    }
    printLine(65);
    pauseScreen();
}

void lateFineReport() {
    Invoice list[MAX_INVOICES];
    int count = loadInvoices(list);
    int i, lateCount = 0;
    float totalFines = 0, totalDamage = 0;

    printf("\n--- Overstay Penalty & Damage Incident Log ---\n");
    printf("%-7s %-18s %-10s %-10s %-10s\n", "InvID", "Customer", "Late Fine", "Damage", "Total");
    printLine(62);
    for (i = 0; i < count; i++) {
        if (list[i].lateFine > 0 || list[i].damageFee > 0) {
            printf("%-7d %-18s %-10.2f %-10.2f %-10.2f\n",
                   list[i].invoiceId, list[i].customerName,
                   list[i].lateFine, list[i].damageFee,
                   list[i].lateFine + list[i].damageFee);
            totalFines += list[i].lateFine;
            totalDamage += list[i].damageFee;
            lateCount++;
        }
    }
    printLine(62);
    printf("Total Incident Cases : %d\n", lateCount);
    printf("Late Fees Collected  : %.2f\n", totalFines);
    printf("Damages Recovered    : %.2f\n", totalDamage);
    pauseScreen();
}

void exportFullReport() {
    Invoice iList[MAX_INVOICES];
    Expense eList[MAX_EXPENSES];
    Vehicle vList[MAX_VEHICLES];
    int iCount = loadInvoices(iList);
    int eCount = loadExpenses(eList);
    int vCount = loadVehicles(vList);
    int i;
    float rev = 0, exp = 0;
    FILE *fp = fopen("system_report.txt", "w");

    if (fp == NULL) {
        printf("Failed to generate file!\n");
        pauseScreen();
        return;
    }

    for (i = 0; i < iCount; i++) rev += iList[i].paidAmount;
    for (i = 0; i < eCount; i++) exp += eList[i].amount;

    fprintf(fp, "=================================================\n");
    fprintf(fp, "      VEHICLE RENTING SYSTEM - AUDIT REPORT\n");
    fprintf(fp, "=================================================\n");
    fprintf(fp, "Fleet Size               : %d\n", vCount);
    fprintf(fp, "Total Invoices Issued    : %d\n", iCount);
    fprintf(fp, "Total Revenue Collected  : %.2f\n", rev);
    fprintf(fp, "Total Operational Cost   : %.2f\n", exp);
    fprintf(fp, "Net Business Balance     : %.2f\n", rev - exp);
    fprintf(fp, "=================================================\n");

    fclose(fp);
    printf("\nFull business audit exported to 'system_report.txt'.\n");
    pauseScreen();
}

void submitFeedback(int custId) {
    Customer cList[MAX_CUSTOMERS];
    Feedback fList[MAX_FEEDBACK];
    int cCount = loadCustomers(cList);
    int cIdx = findCustomerIndexById(cList, cCount, custId);
    FILE *fp = fopen(FEEDBACK_FILE, "rb");
    int fCount = 0;
    Feedback f;

    if (fp != NULL) {
        while (fCount < MAX_FEEDBACK && fread(&fList[fCount], sizeof(Feedback), 1, fp) == 1) {
            fCount++;
        }
        fclose(fp);
    }

    if (fCount >= MAX_FEEDBACK) {
        printf("Feedback storage full!\n");
        pauseScreen();
        return;
    }

    f.feedbackId = (fCount == 0) ? 701 : fList[fCount - 1].feedbackId + 1;
    f.customerId = custId;
    strcpy(f.customerName, (cIdx != -1) ? cList[cIdx].name : "Customer");

    printf("\n--- How was your experience? ---\n");
    printf("Rating from 1 (Poor) to 5 (Excellent): ");
    scanf("%d", &f.rating);
    clearInputBuffer();
    if (f.rating < 1) f.rating = 1;
    if (f.rating > 5) f.rating = 5;

    printf("Describe your review or report an issue: ");
    fgets(f.message, sizeof(f.message), stdin);
    f.message[strcspn(f.message, "\n")] = '\0';

    fList[fCount++] = f;

    fp = fopen(FEEDBACK_FILE, "wb");
    if (fp != NULL) {
        fwrite(fList, sizeof(Feedback), fCount, fp);
        fclose(fp);
    }

    printf("\nThank you for your valuable feedback! Ticket ID: %d\n", f.feedbackId);
    pauseScreen();
}

void viewAllFeedbacks() {
    Feedback fList[MAX_FEEDBACK];
    FILE *fp = fopen(FEEDBACK_FILE, "rb");
    int count = 0, i;

    if (fp != NULL) {
        while (count < MAX_FEEDBACK && fread(&fList[count], sizeof(Feedback), 1, fp) == 1) {
            count++;
        }
        fclose(fp);
    }

    if (count == 0) {
        printf("\nNo customer reviews or issue tickets logged.\n");
        pauseScreen();
        return;
    }

    printf("\n%-5s %-18s %-6s %-45s\n", "ID", "Customer", "Rate", "Comments / Issues");
    printLine(78);
    for (i = 0; i < count; i++) {
        printf("%-5d %-18s %-6d %-45s\n",
               fList[i].feedbackId, fList[i].customerName, fList[i].rating, fList[i].message);
    }
    printLine(78);
    pauseScreen();
}

void customerSummaryReport() {
    Customer cList[MAX_CUSTOMERS];
    int count = loadCustomers(cList);
    int i, vipCount = 0, totalRents = 0;

    for (i = 0; i < count; i++) {
        if (cList[i].isVIP) vipCount++;
        totalRents += cList[i].totalRentals;
    }

    printf("\n");
    printLine(50);
    printf("            CUSTOMER BASE OVERVIEW\n");
    printLine(50);
    printf("Total Registered Profiles : %d\n", count);
    printf("VIP Privilege Members     : %d\n", vipCount);
    printf("Standard Tier Customers   : %d\n", count - vipCount);
    printf("Total Rides Completed     : %d\n", totalRents);
    printLine(50);
    pauseScreen();
}
