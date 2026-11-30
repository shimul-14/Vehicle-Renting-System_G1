#include "system.h"

int checkAdminSetup()
{
    FILE *fp = fopen(AUTH_FILE, "rb");
    AdminAuth auth;
    if (fp == NULL)
    {
        return 0;
    }
    if (fread(&auth, sizeof(AdminAuth), 1, fp) == 1)
    {
        fclose(fp);
        return auth.isSetup;
    }
    fclose(fp);
    return 0;
}

void setupAdminAccount()
{
    AdminAuth auth;
    FILE *fp;

    printf("\n");
    printLine(60);
    printf("        FIRST TIME SYSTEM SETUP - CREATE ADMIN\n");
    printLine(60);
    printf("No administrator registered yet. Create your credentials:\n\n");

    printf("Choose Admin Username: ");
    scanf("%39s", auth.username);
    printf("Choose Admin Password: ");
    scanf("%39s", auth.password);
    clearInputBuffer();

    auth.isSetup = 1;

    fp = fopen(AUTH_FILE, "wb");
    if (fp != NULL)
    {
        fwrite(&auth, sizeof(AdminAuth), 1, fp);
        fclose(fp);
        printf("\nAdmin account created successfully! You can now log in.\n");
    }
    else
    {
        printf("\nError saving admin credentials!\n");
    }
    pauseScreen();
}

int adminLogin()
{
    AdminAuth auth;
    char user[40], pass[40];
    int attempts = 0;
    FILE *fp = fopen(AUTH_FILE, "rb");

    if (fp == NULL || fread(&auth, sizeof(AdminAuth), 1, fp) != 1)
    {
        if (fp != NULL)
            fclose(fp);
        setupAdminAccount();
        return 1;
    }
    fclose(fp);

    while (attempts < 3)
    {
        printf("\n");
        printLine(50);
        printf("               ADMINISTRATOR LOGIN\n");
        printLine(50);
        printf("Username: ");
        scanf("%39s", user);
        printf("Password: ");
        scanf("%39s", pass);
        clearInputBuffer();

        if (strcmp(user, auth.username) == 0 && strcmp(pass, auth.password) == 0)
        {
            printf("\nAccess Granted! Welcome to Administrator Workspace.\n");
            return 1;
        }
        else
        {
            attempts++;
            printf("\nIncorrect username or password! Attempts left: %d\n", 3 - attempts);
        }
    }
    printf("\nToo many failed attempts. Returning to Main Menu.\n");
    pauseScreen();
    return 0;
}

void adminPortal()
{
    int choice;

    if (!checkAdminSetup())
    {
        setupAdminAccount();
    }

    if (!adminLogin())
    {
        return;
    }

    while (1)
    {
        printf("\n");
        printLine(60);
        printf("              ADMINISTRATOR MANAGEMENT PANEL\n");
        printLine(60);
        printf("  1. Vehicle Fleet Management\n");
        printf("  2. Customer Accounts & Directory\n");
        printf("  3. Rental Booking & Returns\n");
        printf("  4. Vehicle Workshop & Maintenance\n");
        printf("  5. Invoices & Billing Operations\n");
        printf("  6. Company Expenses Tracker\n");
        printf("  7. Financial & Business Analytics\n");
        printf("  8. Customer Demographics Report\n");
        printf("  9. View Customer Feedback & Complaints\n");
        printf("  0. Sign Out to Main Menu\n");
        printLine(60);
        printf("Enter your option: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            printf("\nInvalid selection! Please enter a valid number.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
            vehicleMenu();
            break;
        case 2:
            customerMenu();
            break;
        case 3:
            rentalMenu();
            break;
        case 4:
            maintenanceMenu();
            break;
        case 5:
            billingMenu();
            break;
        case 6:
            expenseMenu();
            break;
        case 7:
            reportsMenu();
            break;
        case 8:
            customerSummaryReport();
            break;
        case 9:
            viewAllFeedbacks();
            break;
        case 0:
            return;
        default:
            printf("\nOption out of range!\n");
        }
    }
}

void customerDashboard(Customer *currentCustomer)
{
    int choice;
    while (1)
    {
        printf("\n");
        printLine(60);
        printf("       CUSTOMER DASHBOARD - WELCOME, %s (ID: %d)\n", currentCustomer->name, currentCustomer->id);
        printLine(60);
        printf("  1. Browse All Available Vehicles\n");
        printf("  2. Search Vehicles\n");
        printf("  3. Rent a Vehicle Now\n");
        printf("  4. Return Rented Vehicle & Pay Bill\n");
        printf("  5. View My Rental History\n");
        printf("  6. View My Invoices & Receipts\n");
        printf("  7. Submit Feedback / Report an Issue\n");
        printf("  0. Log Out to Customer Menu\n");
        printLine(60);
        printf("What would you like to do: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            printf("\nInvalid input!\n");
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
            viewVehiclesByStatus(1);
            break;
        case 2:
            searchVehicleMenu();
            break;
        case 3:
            customerRentVehicle(currentCustomer->id);
            break;
        case 4:
            customerReturnVehicle(currentCustomer->id);
            break;
        case 5:
            customerViewMyRentals(currentCustomer->id);
            break;
        case 6:
            customerViewMyInvoices(currentCustomer->id);
            break;
        case 7:
            submitFeedback(currentCustomer->id);
            break;
        case 0:
            return;
        default:
            printf("\nOption out of range!\n");
        }
    }
}

void customerPortal()
{
    int choice, custId, idx;
    char pass[30];
    Customer list[MAX_CUSTOMERS];
    int count;

    while (1)
    {
        printf("\n");
        printLine(55);
        printf("               CUSTOMER SERVICE PORTAL\n");
        printLine(55);
        printf("  1. Login to My Account\n");
        printf("  2. Register as a New Customer\n");
        printf("  3. Browse Available Vehicles (No Login Needed)\n");
        printf("  4. Search Vehicles by Budget & Category\n");
        printf("  0. Return to Main Menu\n");
        printLine(55);
        printf("Select an option: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (choice == 1)
        {
            count = loadCustomers(list);
            if (count == 0)
            {
                printf("\nNo customer accounts found. Please register first!\n");
                pauseScreen();
                continue;
            }
            printf("\nEnter Your Customer ID: ");
            scanf("%d", &custId);
            printf("Enter Your Password: ");
            scanf("%29s", pass);
            clearInputBuffer();

            idx = findCustomerIndexById(list, count, custId);
            if (idx == -1)
            {
                printf("\nCustomer ID not found in system!\n");
                pauseScreen();
            }
            else if (strcmp(list[idx].password, pass) != 0)
            {
                printf("\nIncorrect password! Please try again.\n");
                pauseScreen();
            }
            else
            {
                customerDashboard(&list[idx]);
            }
        }
        else if (choice == 2)
        {
            int newId = registerNewCustomerInteractive();
            if (newId != -1)
            {
                count = loadCustomers(list);
                idx = findCustomerIndexById(list, count, newId);
                if (idx != -1)
                {
                    customerDashboard(&list[idx]);
                }
            }
        }
        else if (choice == 3)
        {
            viewVehiclesByStatus(1);
        }
        else if (choice == 4)
        {
            searchVehicleMenu();
        }
        else if (choice == 0)
        {
            return;
        }
        else
        {
            printf("\nInvalid selection!\n");
        }
    }
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n");
        printLine(55);
        printf("       VEHICLE RENTING & RESERVATION SYSTEM\n");
        printLine(55);
        printf("Main Selection:\n");
        printf("  1. Admin Portal (Fleet, Accounts, Reports)\n");
        printf("  2. Customer Portal (Book, Return, Bills)\n");
        printf("  3. Exit Program\n");
        printLine(55);
        printf("Enter your choice (1-3): ");

        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            printf("\nPlease enter 1, 2, or 3.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
            adminPortal();
            break;
        case 2:
            customerPortal();
            break;
        case 3:
            printf("\nThank you for choosing our Vehicle Renting System. Goodbye!\n");
            return 0;
        default:
            printf("\nInvalid option! Please pick 1, 2, or 3.\n");
        }
    }
    return 0;
}