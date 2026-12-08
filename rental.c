#include "system.h"

int loadCustomers(Customer list[])
{
    FILE *fp = fopen(CUSTOMER_FILE, "rb");
    int count = 0;
    if (fp == NULL)
    {
        return 0;
    }
    while (count < MAX_CUSTOMERS && fread(&list[count], sizeof(Customer), 1, fp) == 1)
    {
        count++;
    }
    fclose(fp);
    return count;
}

void saveCustomers(Customer list[], int count)
{
    FILE *fp = fopen(CUSTOMER_FILE, "wb");
    if (fp == NULL)
    {
        printf("\nError saving customer data.\n");
        return;
    }
    if (count > 0)
    {
        fwrite(list, sizeof(Customer), count, fp);
    }
    fclose(fp);
}

int findCustomerIndexById(Customer list[], int count, int id)
{
    int i;
    for (i = 0; i < count; i++)
    {
        if (list[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

int registerNewCustomerInteractive()
{
    Customer list[MAX_CUSTOMERS];
    int count = loadCustomers(list);
    Customer c;

    if (count >= MAX_CUSTOMERS)
    {
        printf("\nRegistration temporarily full. Please contact support.\n");
        pauseScreen();
        return -1;
    }

    printf("\n");
    printLine(55);
    printf("             NEW CUSTOMER REGISTRATION\n");
    printLine(55);

    c.id = (count == 0) ? 201 : list[count - 1].id + 1;
    printf("Your Auto-Generated Customer ID: %d\n", c.id);

    printf("Enter Your Full Name: ");
    fgets(c.name, sizeof(c.name), stdin);
    c.name[strcspn(c.name, "\n")] = '\0';

    printf("Enter Phone Number: ");
    fgets(c.phone, sizeof(c.phone), stdin);
    c.phone[strcspn(c.phone, "\n")] = '\0';

    printf("Enter Email Address: ");
    fgets(c.email, sizeof(c.email), stdin);
    c.email[strcspn(c.email, "\n")] = '\0';

    printf("Enter Driving License Number: ");
    fgets(c.licenseNo, sizeof(c.licenseNo), stdin);
    c.licenseNo[strcspn(c.licenseNo, "\n")] = '\0';

    printf("Enter Home / City Address: ");
    fgets(c.address, sizeof(c.address), stdin);
    c.address[strcspn(c.address, "\n")] = '\0';

    printf("Create Account Password: ");
    scanf("%29s", c.password);
    clearInputBuffer();

    c.totalRentals = 0;
    c.isVIP = 0;

    list[count++] = c;
    saveCustomers(list, count);

    printf("\nAccount created successfully! Welcome, %s.\n", c.name);
    printf("Your Login Customer ID is: %d (Remember this for login!)\n", c.id);
    pauseScreen();
    return c.id;
}

void printCustomerHeader()
{
    printf("\n%-5s %-20s %-15s %-18s %-7s %-5s\n",
           "ID", "Name", "Phone", "License No", "Rents", "VIP");
    printLine(75);
}

void printCustomerRow(Customer c)
{
    printf("%-5d %-20s %-15s %-18s %-7d %-5s\n",
           c.id, c.name, c.phone, c.licenseNo, c.totalRentals, c.isVIP ? "Yes" : "No");
}

void customerMenu()
{
    int choice;
    while (1)
    {
        printf("\n");
        printLine(55);
        printf("             CUSTOMER DIRECTORY MENU\n");
        printLine(55);
        printf("  1. Manually Add New Customer\n");
        printf("  2. View All Customers\n");
        printf("  3. Search Customer by Name/Phone\n");
        printf("  4. Update Customer Contact Info\n");
        printf("  5. Remove Customer Account\n");
        printf("  6. View VIP Customers\n");
        printf("  0. Back to Admin Workspace\n");
        printLine(55);
        printf("Enter selection: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
            registerNewCustomerInteractive();
            break;
        case 2:
            viewAllCustomers();
            break;
        case 3:
            searchCustomer();
            break;
        case 4:
            updateCustomer();
            break;
        case 5:
            deleteCustomer();
            break;
        case 6:
            viewVIPCustomers();
            break;
        case 0:
            return;
        default:
            printf("\nInvalid option!\n");
        }
    }
}

void viewAllCustomers()
{
    Customer list[MAX_CUSTOMERS];
    int count = loadCustomers(list);
    int i;

    if (count == 0)
    {
        printf("\nNo customer accounts registered yet.\n");
        pauseScreen();
        return;
    }

    printCustomerHeader();
    for (i = 0; i < count; i++)
    {
        printCustomerRow(list[i]);
    }
    printLine(75);
    printf("Total Accounts: %d\n", count);
    pauseScreen();
}

void searchCustomer()
{
    Customer list[MAX_CUSTOMERS];
    int count = loadCustomers(list);
    char query[50];
    int i, found = 0;

    printf("\nEnter Customer Name or Phone Number: ");
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = '\0';

    printCustomerHeader();
    for (i = 0; i < count; i++)
    {
        if (strstr(list[i].name, query) != NULL || strstr(list[i].phone, query) != NULL)
        {
            printCustomerRow(list[i]);
            found++;
        }
    }
    printLine(75);
    if (found == 0)
    {
        printf("No matching customer found.\n");
    }
    pauseScreen();
}

void updateCustomer()
{
    Customer list[MAX_CUSTOMERS];
    int count = loadCustomers(list);
    int id, idx;

    printf("\nEnter Customer ID: ");
    scanf("%d", &id);
    clearInputBuffer();

    idx = findCustomerIndexById(list, count, id);
    if (idx == -1)
    {
        printf("Customer account not found!\n");
        pauseScreen();
        return;
    }

    printf("New Contact Phone: ");
    fgets(list[idx].phone, sizeof(list[idx].phone), stdin);
    list[idx].phone[strcspn(list[idx].phone, "\n")] = '\0';

    printf("New Address: ");
    fgets(list[idx].address, sizeof(list[idx].address), stdin);
    list[idx].address[strcspn(list[idx].address, "\n")] = '\0';

    printf("Set VIP Status (1=VIP, 0=Regular): ");
    scanf("%d", &list[idx].isVIP);
    clearInputBuffer();

    saveCustomers(list, count);
    printf("\nProfile updated successfully!\n");
    pauseScreen();
}

void deleteCustomer()
{
    Customer list[MAX_CUSTOMERS];
    int count = loadCustomers(list);
    int id, idx, i;

    printf("\nEnter Customer ID to delete: ");
    scanf("%d", &id);
    clearInputBuffer();

    idx = findCustomerIndexById(list, count, id);
    if (idx == -1)
    {
        printf("Customer not found!\n");
        pauseScreen();
        return;
    }

    for (i = idx; i < count - 1; i++)
    {
        list[i] = list[i + 1];
    }
    count--;
    saveCustomers(list, count);
    printf("\nCustomer account removed.\n");
    pauseScreen();
}

void viewVIPCustomers()
{
    Customer list[MAX_CUSTOMERS];
    int count = loadCustomers(list);
    int i, found = 0;

    printCustomerHeader();
    for (i = 0; i < count; i++)
    {
        if (list[i].isVIP || list[i].totalRentals >= 3)
        {
            printCustomerRow(list[i]);
            found++;
        }
    }
    printLine(75);
    if (found == 0)
    {
        printf("No VIP tier members yet.\n");
    }
    pauseScreen();
}

int loadRentals(Rental list[])
{
    FILE *fp = fopen(RENTAL_FILE, "rb");
    int count = 0;
    if (fp == NULL)
    {
        return 0;
    }
    while (count < MAX_RENTALS && fread(&list[count], sizeof(Rental), 1, fp) == 1)
    {
        count++;
    }
    fclose(fp);
    return count;
}

void saveRentals(Rental list[], int count)
{
    FILE *fp = fopen(RENTAL_FILE, "wb");
    if (fp == NULL)
    {
        printf("\nError saving rentals database.\n");
        return;
    }
    if (count > 0)
    {
        fwrite(list, sizeof(Rental), count, fp);
    }
    fclose(fp);
}

void printRentalHeader()
{
    printf("\n%-6s %-8s %-8s %-12s %-6s %-6s %-8s %-10s\n",
           "RentID", "CustID", "VehID", "Start Date", "Days", "Driver", "Insur.", "Status");
    printLine(75);
}

void printRentalRow(Rental r)
{
    printf("%-6d %-8d %-8d %-12s %-6d %-6s %-8s %-10s\n",
           r.rentalId, r.customerId, r.vehicleId, r.startDate, r.plannedDays,
           r.withDriver ? "Yes" : "No", r.withInsurance ? "Yes" : "No",
           r.isReturned ? "Returned" : "Active");
}

void rentalMenu()
{
    int choice;
    while (1)
    {
        printf("\n");
        printLine(55);
        printf("            RENTAL BOOKING OPERATIONS\n");
        printLine(55);
        printf("  1. Process New Rental Booking\n");
        printf("  2. Process Vehicle Return\n");
        printf("  3. View Currently Active Rentals\n");
        printf("  4. View Past Completed Rentals\n");
        printf("  5. Search Booking History\n");
        printf("  6. Extend Active Rental Duration\n");
        printf("  7. Cancel Active Rental\n");
        printf("  0. Back to Admin Workspace\n");
        printLine(55);
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
            rentVehicle();
            break;
        case 2:
            returnVehicle();
            break;
        case 3:
            viewActiveRentals();
            break;
        case 4:
            viewCompletedRentals();
            break;
        case 5:
            searchRental();
            break;
        case 6:
            extendRental();
            break;
        case 7:
            cancelRental();
            break;
        case 0:
            return;
        default:
            printf("\nInvalid option!\n");
        }
    }
}

void rentVehicle()
{
    Vehicle vList[MAX_VEHICLES];
    Customer cList[MAX_CUSTOMERS];
    Rental rList[MAX_RENTALS];
    int vCount = loadVehicles(vList);
    int cCount = loadCustomers(cList);
    int rCount = loadRentals(rList);
    int vId, cId, vIdx, cIdx;
    Rental r;

    if (vCount == 0 || cCount == 0)
    {
        printf("\nPlease add at least one vehicle and customer before booking!\n");
        pauseScreen();
        return;
    }

    printf("\n--- Book a Vehicle ---\n");
    printf("Enter Customer ID: ");
    scanf("%d", &cId);
    clearInputBuffer();

    cIdx = findCustomerIndexById(cList, cCount, cId);
    if (cIdx == -1)
    {
        printf("Customer ID %d not found!\n", cId);
        pauseScreen();
        return;
    }

    printf("Enter Vehicle ID: ");
    scanf("%d", &vId);
    clearInputBuffer();

    vIdx = findVehicleIndexById(vList, vCount, vId);
    if (vIdx == -1)
    {
        printf("Vehicle ID %d not found!\n", vId);
        pauseScreen();
        return;
    }

    if (vList[vIdx].status != 1)
    {
        printf("Sorry, vehicle is currently unavailable (Rented or in Workshop)!\n");
        pauseScreen();
        return;
    }

    r.rentalId = (rCount == 0) ? 1001 : rList[rCount - 1].rentalId + 1;
    r.customerId = cId;
    r.vehicleId = vId;

    printf("Start Date (DD-MM-YYYY): ");
    fgets(r.startDate, sizeof(r.startDate), stdin);
    r.startDate[strcspn(r.startDate, "\n")] = '\0';

    printf("Rental Days Planned: ");
    scanf("%d", &r.plannedDays);
    printf("Need a Professional Driver? (1=Yes, 0=No) [500/day]: ");
    scanf("%d", &r.withDriver);
    printf("Include Comprehensive Insurance? (1=Yes, 0=No) [300/day]: ");
    scanf("%d", &r.withInsurance);
    clearInputBuffer();

    if (r.plannedDays <= 0)
    {
        printf("Duration must be at least 1 day!\n");
        pauseScreen();
        return;
    }

    strcpy(r.returnDate, "Pending");
    r.actualDays = 0;
    r.isReturned = 0;
    r.damageFee = 0.0;

    rList[rCount++] = r;
    saveRentals(rList, rCount);

    updateVehicleStatus(vId, 0, 1);

    cList[cIdx].totalRentals++;
    if (cList[cIdx].totalRentals >= 3)
    {
        cList[cIdx].isVIP = 1;
    }
    saveCustomers(cList, cCount);

    printf("\nBooking Created! Rental Reference ID: %d\n", r.rentalId);
    pauseScreen();
}

void returnVehicle()
{
    Rental rList[MAX_RENTALS];
    int rCount = loadRentals(rList);
    int rId, i, idx = -1;

    printf("\n--- Vehicle Return Settlement ---\n");
    printf("Enter Rental Reference ID: ");
    scanf("%d", &rId);
    clearInputBuffer();

    for (i = 0; i < rCount; i++)
    {
        if (rList[i].rentalId == rId)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("Rental ID not found!\n");
        pauseScreen();
        return;
    }

    if (rList[idx].isReturned)
    {
        printf("This booking was already returned and settled!\n");
        pauseScreen();
        return;
    }

    printf("Planned Duration: %d days\n", rList[idx].plannedDays);
    printf("Actual Return Date (DD-MM-YYYY): ");
    fgets(rList[idx].returnDate, sizeof(rList[idx].returnDate), stdin);
    rList[idx].returnDate[strcspn(rList[idx].returnDate, "\n")] = '\0';

    printf("Total Days Vehicle Was Kept: ");
    scanf("%d", &rList[idx].actualDays);
    printf("Any Repair / Damage Fee (0 if clean): ");
    scanf("%f", &rList[idx].damageFee);
    clearInputBuffer();

    if (rList[idx].actualDays < 1)
    {
        rList[idx].actualDays = 1;
    }

    rList[idx].isReturned = 1;
    saveRentals(rList, rCount);

    updateVehicleStatus(rList[idx].vehicleId, 1, 0);

    printf("\nVehicle returned to fleet! Calculating billing invoice...\n");
    generateInvoice(rList[idx]);
}

void viewActiveRentals()
{
    Rental rList[MAX_RENTALS];
    int count = loadRentals(rList);
    int i, found = 0;

    printRentalHeader();
    for (i = 0; i < count; i++)
    {
        if (!rList[i].isReturned)
        {
            printRentalRow(rList[i]);
            found++;
        }
    }
    printLine(75);
    if (found == 0)
    {
        printf("No active rentals currently.\n");
    }
    pauseScreen();
}

void viewCompletedRentals()
{
    Rental rList[MAX_RENTALS];
    int count = loadRentals(rList);
    int i, found = 0;

    printRentalHeader();
    for (i = 0; i < count; i++)
    {
        if (rList[i].isReturned)
        {
            printRentalRow(rList[i]);
            found++;
        }
    }
    printLine(75);
    if (found == 0)
    {
        printf("No settled rental records yet.\n");
    }
    pauseScreen();
}

void searchRental()
{
    Rental rList[MAX_RENTALS];
    int count = loadRentals(rList);
    int id, i, found = 0;

    printf("\nEnter Rental ID or Customer ID: ");
    scanf("%d", &id);
    clearInputBuffer();

    printRentalHeader();
    for (i = 0; i < count; i++)
    {
        if (rList[i].rentalId == id || rList[i].customerId == id)
        {
            printRentalRow(rList[i]);
            found++;
        }
    }
    printLine(75);
    if (found == 0)
    {
        printf("No matching rental logs found.\n");
    }
    pauseScreen();
}

void extendRental()
{
    Rental rList[MAX_RENTALS];
    int count = loadRentals(rList);
    int rId, extraDays, i, idx = -1;

    printf("\nEnter Active Rental ID: ");
    scanf("%d", &rId);
    clearInputBuffer();

    for (i = 0; i < count; i++)
    {
        if (rList[i].rentalId == rId && !rList[i].isReturned)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("Active rental with that ID not found!\n");
        pauseScreen();
        return;
    }

    printf("Current Days Booked: %d\n", rList[idx].plannedDays);
    printf("Add Extra Days: ");
    scanf("%d", &extraDays);
    clearInputBuffer();

    if (extraDays > 0)
    {
        rList[idx].plannedDays += extraDays;
        saveRentals(rList, count);
        printf("Booking extended! Total duration now: %d days.\n", rList[idx].plannedDays);
    }
    pauseScreen();
}

void cancelRental()
{
    Rental rList[MAX_RENTALS];
    int count = loadRentals(rList);
    int rId, i, idx = -1;

    printf("\nEnter Active Rental ID to cancel: ");
    scanf("%d", &rId);
    clearInputBuffer();

    for (i = 0; i < count; i++)
    {
        if (rList[i].rentalId == rId && !rList[i].isReturned)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("Active rental not found!\n");
        pauseScreen();
        return;
    }

    updateVehicleStatus(rList[idx].vehicleId, 1, 0);

    for (i = idx; i < count - 1; i++)
    {
        rList[i] = rList[i + 1];
    }
    count--;
    saveRentals(rList, count);
    printf("Booking canceled and vehicle released back to inventory.\n");
    pauseScreen();
}

void customerRentVehicle(int custId)
{
    Vehicle vList[MAX_VEHICLES];
    Customer cList[MAX_CUSTOMERS];
    Rental rList[MAX_RENTALS];
    int vCount = loadVehicles(vList);
    int cCount = loadCustomers(cList);
    int rCount = loadRentals(rList);
    int vId, vIdx, cIdx;
    Rental r;

    cIdx = findCustomerIndexById(cList, cCount, custId);
    if (vCount == 0 || cIdx == -1)
    {
        printf("\nFleet has no vehicles right now!\n");
        pauseScreen();
        return;
    }

    viewVehiclesByStatus(1);

    printf("\n--- Start Rental Booking ---\n");
    printf("Enter the Vehicle ID you want to rent: ");
    scanf("%d", &vId);
    clearInputBuffer();

    vIdx = findVehicleIndexById(vList, vCount, vId);
    if (vIdx == -1 || vList[vIdx].status != 1)
    {
        printf("Vehicle %d is not available for rental!\n", vId);
        pauseScreen();
        return;
    }

    r.rentalId = (rCount == 0) ? 1001 : rList[rCount - 1].rentalId + 1;
    r.customerId = custId;
    r.vehicleId = vId;

    printf("Pickup / Start Date (DD-MM-YYYY): ");
    fgets(r.startDate, sizeof(r.startDate), stdin);
    r.startDate[strcspn(r.startDate, "\n")] = '\0';

    printf("Planned Days of Use: ");
    scanf("%d", &r.plannedDays);
    printf("Add Driver Service? (1=Yes, 0=No) [500/day]: ");
    scanf("%d", &r.withDriver);
    printf("Add Road Insurance? (1=Yes, 0=No) [300/day]: ");
    scanf("%d", &r.withInsurance);
    clearInputBuffer();

    if (r.plannedDays <= 0)
    {
        printf("Invalid duration!\n");
        pauseScreen();
        return;
    }

    strcpy(r.returnDate, "Pending");
    r.actualDays = 0;
    r.isReturned = 0;
    r.damageFee = 0.0;

    rList[rCount++] = r;
    saveRentals(rList, rCount);
    updateVehicleStatus(vId, 0, 1);

    cList[cIdx].totalRentals++;
    if (cList[cIdx].totalRentals >= 3)
    {
        cList[cIdx].isVIP = 1;
    }
    saveCustomers(cList, cCount);

    printf("\nCongratulations! Booking confirmed.\n");
    printf("Your Rental Reference ID is: %d (Keep this to return the vehicle)\n", r.rentalId);
    pauseScreen();
}

void customerReturnVehicle(int custId)
{
    Rental rList[MAX_RENTALS];
    int rCount = loadRentals(rList);
    int rId, i, idx = -1;

    printf("\n--- Return Vehicle & Settle Bill ---\n");
    printf("Enter your Rental Reference ID: ");
    scanf("%d", &rId);
    clearInputBuffer();

    for (i = 0; i < rCount; i++)
    {
        if (rList[i].rentalId == rId && rList[i].customerId == custId)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("No active booking under your account matched ID %d!\n", rId);
        pauseScreen();
        return;
    }

    if (rList[idx].isReturned)
    {
        printf("This vehicle is already returned!\n");
        pauseScreen();
        return;
    }

    printf("Booking Duration: %d planned days\n", rList[idx].plannedDays);
    printf("Enter Today's Date (DD-MM-YYYY): ");
    fgets(rList[idx].returnDate, sizeof(rList[idx].returnDate), stdin);
    rList[idx].returnDate[strcspn(rList[idx].returnDate, "\n")] = '\0';

    printf("Total Days Vehicle Was Driven: ");
    scanf("%d", &rList[idx].actualDays);
    clearInputBuffer();

    if (rList[idx].actualDays < 1)
    {
        rList[idx].actualDays = 1;
    }
    rList[idx].damageFee = 0.0;
    rList[idx].isReturned = 1;
    saveRentals(rList, rCount);

    updateVehicleStatus(rList[idx].vehicleId, 1, 0);

    printf("\nVehicle checked in. Here is your bill summary:\n");
    generateInvoice(rList[idx]);
}

void customerViewMyRentals(int custId)
{
    Rental rList[MAX_RENTALS];
    int count = loadRentals(rList);
    int i, found = 0;

    printRentalHeader();
    for (i = 0; i < count; i++)
    {
        if (rList[i].customerId == custId)
        {
            printRentalRow(rList[i]);
            found++;
        }
    }
    printLine(75);
    if (found == 0)
    {
        printf("You have not booked any rentals yet.\n");
    }
    pauseScreen();
}

int loadMaintenance(Maintenance list[])
{
    FILE *fp = fopen(MAINT_FILE, "rb");
    int count = 0;
    if (fp == NULL)
    {
        return 0;
    }
    while (count < MAX_MAINT && fread(&list[count], sizeof(Maintenance), 1, fp) == 1)
    {
        count++;
    }
    fclose(fp);
    return count;
}

void saveMaintenance(Maintenance list[], int count)
{
    FILE *fp = fopen(MAINT_FILE, "wb");
    if (fp == NULL)
    {
        printf("\nError saving workshop records.\n");
        return;
    }
    if (count > 0)
    {
        fwrite(list, sizeof(Maintenance), count, fp);
    }
    fclose(fp);
}

void maintenanceMenu()
{
    int choice;
    while (1)
    {
        printf("\n");
        printLine(55);
        printf("            WORKSHOP & MAINTENANCE\n");
        printLine(55);
        printf("  1. Schedule Vehicle for Maintenance\n");
        printf("  2. Mark Maintenance Completed\n");
        printf("  3. View Full Service History\n");
        printf("  0. Back to Admin Workspace\n");
        printLine(55);
        printf("Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
            scheduleMaintenance();
            break;
        case 2:
            completeMaintenance();
            break;
        case 3:
            viewMaintenanceHistory();
            break;
        case 0:
            return;
        default:
            printf("\nInvalid option!\n");
        }
    }
}

void scheduleMaintenance()
{
    Vehicle vList[MAX_VEHICLES];
    Maintenance mList[MAX_MAINT];
    int vCount = loadVehicles(vList);
    int mCount = loadMaintenance(mList);
    int vId, vIdx;
    Maintenance m;

    printf("\nEnter Vehicle ID: ");
    scanf("%d", &vId);
    clearInputBuffer();

    vIdx = findVehicleIndexById(vList, vCount, vId);
    if (vIdx == -1)
    {
        printf("Vehicle not found!\n");
        pauseScreen();
        return;
    }

    if (vList[vIdx].status == 0)
    {
        printf("Vehicle is currently rented to a customer! Cannot send to workshop.\n");
        pauseScreen();
        return;
    }

    m.maintId = (mCount == 0) ? 501 : mList[mCount - 1].maintId + 1;
    m.vehicleId = vId;

    printf("Issue Description (e.g. Brake Pad, Engine Oil): ");
    fgets(m.description, sizeof(m.description), stdin);
    m.description[strcspn(m.description, "\n")] = '\0';

    printf("Date Scheduled (DD-MM-YYYY): ");
    fgets(m.date, sizeof(m.date), stdin);
    m.date[strcspn(m.date, "\n")] = '\0';

    printf("Estimated Servicing Cost: ");
    scanf("%f", &m.cost);
    clearInputBuffer();

    m.isCompleted = 0;

    mList[mCount++] = m;
    saveMaintenance(mList, mCount);
    updateVehicleStatus(vId, 2, 0);

    printf("\nService ticket #%d created. Vehicle marked as 'Maintenance'.\n", m.maintId);
    pauseScreen();
}

void completeMaintenance()
{
    Maintenance mList[MAX_MAINT];
    int count = loadMaintenance(mList);
    int mId, i, idx = -1;

    printf("\nEnter Service Ticket ID to finalize: ");
    scanf("%d", &mId);
    clearInputBuffer();

    for (i = 0; i < count; i++)
    {
        if (mList[i].maintId == mId && !mList[i].isCompleted)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("Open service ticket not found!\n");
        pauseScreen();
        return;
    }

    mList[idx].isCompleted = 1;
    saveMaintenance(mList, count);
    updateVehicleStatus(mList[idx].vehicleId, 1, 0);

    printf("\nVehicle #%d repaired and returned to Available Fleet!\n", mList[idx].vehicleId);
    pauseScreen();
}

void viewMaintenanceHistory()
{
    Maintenance mList[MAX_MAINT];
    int count = loadMaintenance(mList);
    int i;

    if (count == 0)
    {
        printf("\nNo maintenance logs on file.\n");
        pauseScreen();
        return;
    }

    printf("\n%-6s %-8s %-12s %-10s %-12s %-25s\n",
           "M-ID", "VehID", "Date", "Cost", "Status", "Description");
    printLine(80);
    for (i = 0; i < count; i++)
    {
        printf("%-6d %-8d %-12s %-10.2f %-12s %-25s\n",
               mList[i].maintId, mList[i].vehicleId, mList[i].date,
               mList[i].cost, mList[i].isCompleted ? "Completed" : "In Progress",
               mList[i].description);
    }
    printLine(80);
    pauseScreen();
}
