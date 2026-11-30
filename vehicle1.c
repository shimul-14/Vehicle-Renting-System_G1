#include "system.h"

void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void pauseScreen()
{
    printf("\nPress [Enter] to continue...");
    getchar();
}

void printLine(int length)
{
    int i;
    for (i = 0; i < length; i++)
    {
        putchar('=');
    }
    putchar('\n');
}

int loadVehicles(Vehicle list[])
{
    FILE *fp = fopen(VEHICLE_FILE, "rb");
    int count = 0;
    if (fp == NULL)
    {
        return 0;
    }
    while (count < MAX_VEHICLES && fread(&list[count], sizeof(Vehicle), 1, fp) == 1)
    {
        count++;
    }
    fclose(fp);
    return count;
}

void saveVehicles(Vehicle list[], int count)
{
    FILE *fp = fopen(VEHICLE_FILE, "wb");
    if (fp == NULL)
    {
        printf("\nError saving fleet changes to file.\n");
        return;
    }
    if (count > 0)
    {
        fwrite(list, sizeof(Vehicle), count, fp);
    }
    fclose(fp);
}

int findVehicleIndexById(Vehicle list[], int count, int id)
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

void updateVehicleStatus(int vehicleId, int newStatus, int incrementRent)
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    int idx = findVehicleIndexById(list, count, vehicleId);
    if (idx != -1)
    {
        list[idx].status = newStatus;
        if (incrementRent)
        {
            list[idx].totalRents++;
        }
        saveVehicles(list, count);
    }
}

void printVehicleHeader()
{
    printf("\n%-5s %-13s %-13s %-10s %-9s %-5s %-5s %-10s %-12s\n",
           "ID", "Brand", "Model", "Category", "Fuel", "Year", "Seat", "Rent/Day", "Status");
    printLine(90);
}

void printVehicleRow(Vehicle v)
{
    char statusStr[15];
    if (v.status == 1)
    {
        strcpy(statusStr, "Available");
    }
    else if (v.status == 0)
    {
        strcpy(statusStr, "Rented");
    }
    else
    {
        strcpy(statusStr, "Maintenance");
    }
    printf("%-5d %-13s %-13s %-10s %-9s %-5d %-5d %-10.2f %-12s\n",
           v.id, v.brand, v.model, v.category, v.fuelType,
           v.year, v.seats, v.rentPerDay, statusStr);
}

void vehicleMenu()
{
    int choice;
    while (1)
    {
        printf("\n");
        printLine(55);
        printf("              VEHICLE MANAGEMENT MENU\n");
        printLine(55);
        printf("  1. Add New Vehicle to Fleet\n");
        printf("  2. View Full Vehicle Inventory\n");
        printf("  3. View Available Vehicles\n");
        printf("  4. View Currently Rented Vehicles\n");
        printf("  5. Search Vehicles\n");
        printf("  6. Update Vehicle Information\n");
        printf("  7. Delete Vehicle from Fleet\n");
        printf("  8. Sort Vehicles\n");
        printf("  9. Vehicle Fleet Summary Statistics\n");
        printf(" 10. Load Sample Vehicles (Quick Setup)\n");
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
            addVehicle();
            break;
        case 2:
            viewAllVehicles();
            break;
        case 3:
            viewVehiclesByStatus(1);
            break;
        case 4:
            viewVehiclesByStatus(0);
            break;
        case 5:
            searchVehicleMenu();
            break;
        case 6:
            updateVehicle();
            break;
        case 7:
            deleteVehicle();
            break;
        case 8:
            sortVehiclesMenu();
            break;
        case 9:
            vehicleStatistics();
            break;
        case 10:
            seedSampleVehicles();
            break;
        case 0:
            return;
        default:
            printf("\nInvalid option!\n");
        }
    }
}

void addVehicle()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    Vehicle v;

    if (count >= MAX_VEHICLES)
    {
        printf("\nFleet capacity reached!\n");
        pauseScreen();
        return;
    }

    printf("\n--- Register New Vehicle ---\n");
    printf("Enter Unique Vehicle ID: ");
    if (scanf("%d", &v.id) != 1 || v.id <= 0)
    {
        clearInputBuffer();
        printf("Invalid ID!\n");
        pauseScreen();
        return;
    }
    clearInputBuffer();

    if (findVehicleIndexById(list, count, v.id) != -1)
    {
        printf("A vehicle with ID %d is already registered!\n", v.id);
        pauseScreen();
        return;
    }

    printf("Brand (e.g. Toyota, Honda): ");
    fgets(v.brand, sizeof(v.brand), stdin);
    v.brand[strcspn(v.brand, "\n")] = '\0';

    printf("Model (e.g. Corolla, Civic): ");
    fgets(v.model, sizeof(v.model), stdin);
    v.model[strcspn(v.model, "\n")] = '\0';

    printf("Category (Car / SUV / Bike / Van / Truck): ");
    fgets(v.category, sizeof(v.category), stdin);
    v.category[strcspn(v.category, "\n")] = '\0';

    printf("Fuel Type (Petrol / Diesel / Hybrid / EV): ");
    fgets(v.fuelType, sizeof(v.fuelType), stdin);
    v.fuelType[strcspn(v.fuelType, "\n")] = '\0';

    printf("Manufacturing Year: ");
    scanf("%d", &v.year);
    printf("Passenger Capacity (Seats): ");
    scanf("%d", &v.seats);
    printf("Daily Rent Fee: ");
    scanf("%f", &v.rentPerDay);
    clearInputBuffer();

    if (v.rentPerDay <= 0 || v.seats <= 0)
    {
        printf("Rent and seating must be greater than zero!\n");
        pauseScreen();
        return;
    }

    v.status = 1;
    v.totalRents = 0;

    list[count++] = v;
    saveVehicles(list, count);

    printf("\nVehicle '%s %s' added successfully!\n", v.brand, v.model);
    pauseScreen();
}

void viewAllVehicles()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    int i;

    if (count == 0)
    {
        printf("\nNo vehicles found in database. You can use 'Load Sample Vehicles' from the menu.\n");
        pauseScreen();
        return;
    }

    printVehicleHeader();
    for (i = 0; i < count; i++)
    {
        printVehicleRow(list[i]);
    }
    printLine(90);
    printf("Total Fleet Units: %d\n", count);
    pauseScreen();
}

void viewVehiclesByStatus(int status)
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    int i, found = 0;

    printVehicleHeader();
    for (i = 0; i < count; i++)
    {
        if (list[i].status == status)
        {
            printVehicleRow(list[i]);
            found++;
        }
    }
    printLine(90);
    if (found == 0)
    {
        printf("No vehicles currently matching this status.\n");
    }
    else
    {
        printf("Count: %d\n", found);
    }
    pauseScreen();
}

void searchVehicleMenu()
{
    int choice;
    printf("\n--- Search Vehicles Filter ---\n");
    printf("1. Search by Vehicle ID\n");
    printf("2. Search by Brand Name\n");
    printf("3. Search by Category\n");
    printf("4. Search by Max Daily Budget\n");
    printf("0. Back\n");
    printf("Select option: ");
    if (scanf("%d", &choice) != 1)
    {
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    switch (choice)
    {
    case 1:
        searchVehicleById();
        break;
    case 2:
        searchVehicleByBrand();
        break;
    case 3:
        searchVehicleByCategory();
        break;
    case 4:
        searchVehicleByPrice();
        break;
    default:
        break;
    }
}

void searchVehicleById()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    int id, idx;

    printf("Enter Vehicle ID: ");
    scanf("%d", &id);
    clearInputBuffer();

    idx = findVehicleIndexById(list, count, id);
    if (idx == -1)
    {
        printf("\nVehicle with ID %d not found.\n", id);
    }
    else
    {
        printVehicleHeader();
        printVehicleRow(list[idx]);
        printLine(90);
    }
    pauseScreen();
}

void searchVehicleByBrand()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    char query[40];
    int i, found = 0;

    printf("Enter Brand Keyword: ");
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = '\0';

    printVehicleHeader();
    for (i = 0; i < count; i++)
    {
        if (strstr(list[i].brand, query) != NULL)
        {
            printVehicleRow(list[i]);
            found++;
        }
    }
    printLine(90);
    if (found == 0)
    {
        printf("No vehicles matched brand query '%s'.\n", query);
    }
    pauseScreen();
}

void searchVehicleByCategory()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    char cat[20];
    int i, found = 0;

    printf("Enter Category (Car/SUV/Bike/Van/Truck): ");
    fgets(cat, sizeof(cat), stdin);
    cat[strcspn(cat, "\n")] = '\0';

    printVehicleHeader();
    for (i = 0; i < count; i++)
    {
        if (strcmp(list[i].category, cat) == 0)
        {
            printVehicleRow(list[i]);
            found++;
        }
    }
    printLine(90);
    if (found == 0)
    {
        printf("No vehicles in category '%s'.\n", cat);
    }
    pauseScreen();
}

void searchVehicleByPrice()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    float maxPrice;
    int i, found = 0;

    printf("Enter Maximum Budget Per Day: ");
    scanf("%f", &maxPrice);
    clearInputBuffer();

    printVehicleHeader();
    for (i = 0; i < count; i++)
    {
        if (list[i].rentPerDay <= maxPrice)
        {
            printVehicleRow(list[i]);
            found++;
        }
    }
    printLine(90);
    if (found == 0)
    {
        printf("No vehicles available within daily rent %.2f.\n", maxPrice);
    }
    pauseScreen();
}

void updateVehicle()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    int id, idx, opt;

    printf("\nEnter Vehicle ID to edit: ");
    scanf("%d", &id);
    clearInputBuffer();

    idx = findVehicleIndexById(list, count, id);
    if (idx == -1)
    {
        printf("Vehicle not found!\n");
        pauseScreen();
        return;
    }

    printVehicleHeader();
    printVehicleRow(list[idx]);
    printLine(90);

    printf("1. Update Daily Rent Fee\n");
    printf("2. Update Brand & Model\n");
    printf("3. Manually Update Status (1=Available, 0=Rented, 2=Maintenance)\n");
    printf("0. Cancel\n");
    printf("Select field: ");
    scanf("%d", &opt);
    clearInputBuffer();

    if (opt == 1)
    {
        printf("Enter New Daily Rent: ");
        scanf("%f", &list[idx].rentPerDay);
        clearInputBuffer();
    }
    else if (opt == 2)
    {
        printf("New Brand: ");
        fgets(list[idx].brand, sizeof(list[idx].brand), stdin);
        list[idx].brand[strcspn(list[idx].brand, "\n")] = '\0';
        printf("New Model: ");
        fgets(list[idx].model, sizeof(list[idx].model), stdin);
        list[idx].model[strcspn(list[idx].model, "\n")] = '\0';
    }
    else if (opt == 3)
    {
        printf("Enter Status Code (1=Available, 0=Rented, 2=Maintenance): ");
        scanf("%d", &list[idx].status);
        clearInputBuffer();
    }
    else
    {
        return;
    }

    saveVehicles(list, count);
    printf("\nVehicle details updated!\n");
    pauseScreen();
}

void deleteVehicle()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    int id, idx, i;
    char confirm;

    printf("\nEnter Vehicle ID to remove: ");
    scanf("%d", &id);
    clearInputBuffer();

    idx = findVehicleIndexById(list, count, id);
    if (idx == -1)
    {
        printf("Vehicle not found!\n");
        pauseScreen();
        return;
    }

    if (list[idx].status == 0)
    {
        printf("Cannot delete a vehicle that is currently rented!\n");
        pauseScreen();
        return;
    }

    printf("Confirm deleting %s %s? (y/n): ", list[idx].brand, list[idx].model);
    scanf("%c", &confirm);
    clearInputBuffer();

    if (confirm == 'y' || confirm == 'Y')
    {
        for (i = idx; i < count - 1; i++)
        {
            list[i] = list[i + 1];
        }
        count--;
        saveVehicles(list, count);
        printf("Vehicle successfully removed.\n");
    }
    pauseScreen();
}

void sortVehiclesMenu()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    int choice, i, j;
    Vehicle temp;

    if (count == 0)
    {
        printf("\nFleet is empty.\n");
        pauseScreen();
        return;
    }

    printf("\n1. Price: Low to High\n");
    printf("2. Price: High to Low\n");
    printf("3. Vehicle ID Order\n");
    printf("Sort choice: ");
    scanf("%d", &choice);
    clearInputBuffer();

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            int swap = 0;
            if (choice == 1 && list[j].rentPerDay > list[j + 1].rentPerDay)
                swap = 1;
            else if (choice == 2 && list[j].rentPerDay < list[j + 1].rentPerDay)
                swap = 1;
            else if (choice == 3 && list[j].id > list[j + 1].id)
                swap = 1;

            if (swap)
            {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printVehicleHeader();
    for (i = 0; i < count; i++)
    {
        printVehicleRow(list[i]);
    }
    printLine(90);
    pauseScreen();
}

void vehicleStatistics()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    int i, avail = 0, rented = 0, maint = 0;
    float totalRent = 0, maxRent = 0, minRent = 999999;

    if (count == 0)
    {
        printf("\nNo fleet data recorded.\n");
        pauseScreen();
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (list[i].status == 1)
            avail++;
        else if (list[i].status == 0)
            rented++;
        else
            maint++;

        totalRent += list[i].rentPerDay;
        if (list[i].rentPerDay > maxRent)
            maxRent = list[i].rentPerDay;
        if (list[i].rentPerDay < minRent)
            minRent = list[i].rentPerDay;
    }

    printf("\n");
    printLine(50);
    printf("            FLEET OVERVIEW STATISTICS\n");
    printLine(50);
    printf("Total Vehicles in Fleet  : %d\n", count);
    printf("Ready for Rent           : %d\n", avail);
    printf("Currently on the Road    : %d\n", rented);
    printf("In Workshop Service      : %d\n", maint);
    printf("Average Daily Rent Fee   : %.2f\n", totalRent / count);
    printf("Highest Daily Rent Rate  : %.2f\n", maxRent);
    printf("Lowest Daily Rent Rate   : %.2f\n", minRent);
    printLine(50);
    pauseScreen();
}

void seedSampleVehicles()
{
    Vehicle list[MAX_VEHICLES];
    int count = loadVehicles(list);
    Vehicle samples[5] = {
        {101, "Toyota", "Corolla", "Car", "Hybrid", 2022, 5, 3500.0, 1, 0},
        {102, "Honda", "CR-V", "SUV", "Petrol", 2023, 7, 5500.0, 1, 0},
        {103, "Yamaha", "R15", "Bike", "Petrol", 2024, 2, 1200.0, 1, 0},
        {104, "Toyota", "HiAce", "Van", "Diesel", 2021, 12, 6500.0, 1, 0},
        {105, "Mitsubishi", "L200", "Truck", "Diesel", 2020, 4, 7000.0, 1, 0}};
    int i, added = 0;

    for (i = 0; i < 5; i++)
    {
        if (findVehicleIndexById(list, count, samples[i].id) == -1 && count < MAX_VEHICLES)
        {
            list[count++] = samples[i];
            added++;
        }
    }
    saveVehicles(list, count);
    printf("\n%d starter vehicles loaded into fleet database!\n", added);
    pauseScreen();
}