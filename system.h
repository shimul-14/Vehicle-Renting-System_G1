#ifndef SYSTEM_H
#define SYSTEM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VEHICLES 200
#define MAX_CUSTOMERS 200
#define MAX_RENTALS 300
#define MAX_INVOICES 300
#define MAX_MAINT 100
#define MAX_EXPENSES 200

#define VEHICLE_FILE "vehicles.dat"
#define CUSTOMER_FILE "customers.dat"
#define RENTAL_FILE "rentals.dat"
#define INVOICE_FILE "invoices.dat"
#define MAINT_FILE "maintenance.dat"
#define EXPENSE_FILE "expenses.dat"

typedef struct
{
    int id;
    char brand[40];
    char model[40];
    char category[20];
    char fuelType[20];
    int year;
    int seats;
    float rentPerDay;
    int status;
    int totalRents;
} Vehicle;

typedef struct
{
    int id;
    char name[50];
    char phone[20];
    char email[50];
    char licenseNo[30];
    char address[80];
    int totalRentals;
    int isVIP;
} Customer;

typedef struct
{
    int rentalId;
    int vehicleId;
    int customerId;
    char startDate[15];
    char returnDate[15];
    int plannedDays;
    int actualDays;
    int withDriver;
    int withInsurance;
    int isReturned;
    float damageFee;
} Rental;

typedef struct
{
    int invoiceId;
    int rentalId;
    int customerId;
    int vehicleId;
    char customerName[50];
    char vehicleName[85];
    int plannedDays;
    int actualDays;
    float baseRent;
    float driverCharge;
    float insuranceCharge;
    float lateFine;
    float damageFee;
    float discount;
    float vat;
    float totalAmount;
    float paidAmount;
    int paymentStatus;
    char date[15];
} Invoice;

typedef struct
{
    int maintId;
    int vehicleId;
    char description[100];
    char date[15];
    float cost;
    int isCompleted;
} Maintenance;

typedef struct
{
    int expenseId;
    char category[30];
    char description[100];
    char date[15];
    float amount;
} Expense;

void clearInputBuffer();
void pauseScreen();
void printLine(int length);
int loadVehicles(Vehicle list[]);
void saveVehicles(Vehicle list[], int count);
int findVehicleIndexById(Vehicle list[], int count, int id);
void updateVehicleStatus(int vehicleId, int newStatus, int incrementRent);

void vehicleMenu();
void addVehicle();
void viewAllVehicles();
void viewVehiclesByStatus(int status);
void searchVehicleMenu();
void searchVehicleById();
void searchVehicleByBrand();
void searchVehicleByCategory();
void searchVehicleByPrice();
void updateVehicle();
void deleteVehicle();
void sortVehiclesMenu();
void vehicleStatistics();
void seedSampleVehicles();

int loadCustomers(Customer list[]);
void saveCustomers(Customer list[], int count);
int findCustomerIndexById(Customer list[], int count, int id);
int loadRentals(Rental list[]);
void saveRentals(Rental list[], int count);
int loadMaintenance(Maintenance list[]);
void saveMaintenance(Maintenance list[], int count);

void customerMenu();
void addCustomer();
void viewAllCustomers();
void searchCustomer();
void updateCustomer();
void deleteCustomer();
void viewVIPCustomers();

void rentalMenu();
void rentVehicle();
void returnVehicle();
void viewActiveRentals();
void viewCompletedRentals();
void searchRental();
void extendRental();
void cancelRental();

void maintenanceMenu();
void scheduleMaintenance();
void completeMaintenance();
void viewMaintenanceHistory();

int loadInvoices(Invoice list[]);
void saveInvoices(Invoice list[], int count);
int loadExpenses(Expense list[]);
void saveExpenses(Expense list[], int count);

void billingMenu();
void generateInvoice(Rental r);
void printReceipt(Invoice inv);
void exportReceiptToFile(Invoice inv);
void viewAllInvoices();
void searchInvoice();
void recordPayment();
void viewPendingInvoices();

void expenseMenu();
void addExpense();
void viewAllExpenses();

void reportsMenu();
void financialSummaryReport();
void categoryRevenueReport();
void topVehiclesReport();
void lateFineReport();
void exportFullReport();

#endif