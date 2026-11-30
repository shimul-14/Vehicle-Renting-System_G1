#include "system.h"

int loginSystem()
{
    char username[30];
    char password[30];
    int attempts = 0;

    while (attempts < 3)
    {
        printf("\n");
        printLine(50);
        printf("      VEHICLE RENTING SYSTEM - ADMIN LOGIN\n");
        printLine(50);
        printf("Username: ");
        scanf("%29s", username);
        printf("Password: ");
        scanf("%29s", password);
        clearInputBuffer();

        if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0)
        {
            printf("\nLogin successful! Welcome, Admin.\n");
            return 1;
        }
        else if (strcmp(username, "staff") == 0 && strcmp(password, "staff123") == 0)
        {
            printf("\nLogin successful! Welcome, Staff.\n");
            return 1;
        }
        else
        {
            attempts++;
            printf("\nInvalid credentials! Attempts remaining: %d\n", 3 - attempts);
        }
    }
    printf("\nToo many failed attempts. System locked.\n");
    return 0;
}

void displaySystemInfo()
{
    printf("\n");
    printLine(60);
    printf("              SYSTEM INFORMATION & HELP\n");
    printLine(60);
    printf("Project Name : Vehicle Renting System\n");
    printf("Version      : 1.0 (Capstone Edition)\n");
    printf("Language     : C (Modular Multi-File Architecture)\n");
    printf("Modules      :\n");
    printf("  1. Vehicle Management (Member 1)\n");
    printf("  2. Customer, Rental & Maintenance (Member 2)\n");
    printf("  3. Billing, Expenses & Reports (Member 3)\n");
    printf("\nDefault Login:\n");
    printf("  Admin -> admin / 1234\n");
    printf("  Staff -> staff / staff123\n");
    printLine(60);
    pauseScreen();
}

int main()
{
    int choice;

    if (!loginSystem())
    {
        return 0;
    }

    while (1)
    {
        printf("\n");
        printLine(60);
        printf("              VEHICLE RENTING SYSTEM\n");
        printLine(60);
        printf("  1. Vehicle Management\n");
        printf("  2. Customer Management\n");
        printf("  3. Rental & Return Operations\n");
        printf("  4. Maintenance Management\n");
        printf("  5. Billing & Invoices\n");
        printf("  6. Expense Tracking\n");
        printf("  7. Financial & Management Reports\n");
        printf("  8. System Info & Help\n");
        printf("  0. Exit System\n");
        printLine(60);
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            printf("\nInvalid input! Please enter a number.\n");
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
            displaySystemInfo();
            break;
        case 0:
            printf("\nThank you for using Vehicle Renting System. Goodbye!\n");
            return 0;
        default:
            printf("\nInvalid choice! Please select between 0 and 8.\n");
        }
    }
    return 0;
}