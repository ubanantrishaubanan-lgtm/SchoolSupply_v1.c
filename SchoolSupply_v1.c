
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX 50
#define LEN 100

// School supplies data using parallel arrays
char names[MAX][LEN] = {
    "Ballpen", "Notebook", "Pencil",
    "Eraser", "Ruler"
};

char brands[MAX][LEN] = {
    "Pilot", "M&G", "Mongol",
    "Faber-Castell", "Maped"
};

float prices[MAX] = {
    15.00, 35.00, 12.00, 10.00, 20.00
};

int stocks[MAX] = {
    50, 40, 60, 30, 25
};

int n = 5;

// Function declarations
void addSupply(char names[][LEN], char brands[][LEN],
               float prices[], int stocks[], int *n);

void displaySupplies(char names[][LEN], char brands[][LEN],
                     float prices[], int stocks[], int n);

void updateSupply(char names[][LEN], char brands[][LEN],
                  float prices[], int stocks[], int n);

void deleteSupply(char names[][LEN], char brands[][LEN],
                  float prices[], int stocks[], int *n);

void searchSupply(char names[][LEN], char brands[][LEN],
                  float prices[], int stocks[], int n);

void sortSupplies(char names[][LEN], char brands[][LEN],
                  float prices[], int stocks[], int n);

void purchaseSupply(char names[][LEN], char brands[][LEN],
                    float prices[], int stocks[], int n);

void removeNewline(char text[]);
int getInteger(char message[]);
float getFloat(char message[]);
void clearInput(void);

// Remove newline from fgets input
void removeNewline(char text[]) {
    text[strcspn(text, "\n")] = '\0';
}

// Read an integer safely
int getInteger(char message[]) {
    char input[LEN];
    int value;
    char extra;

    while (1) {
        printf("%s", message);
        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        if (sscanf(input, " %d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input! Please enter a whole number.\n");
    }
}

// Read a decimal number safely
float getFloat(char message[]) {
    char input[LEN];
    float value;
    char extra;

    while (1) {
        printf("%s", message);
        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        if (sscanf(input, " %f %c", &value, &extra) == 1 &&
            value >= 0)
            return value;

        printf("Invalid input! Enter a valid non-negative number.\n");
    }
}

// Add a new school supply
void addSupply(char names[][LEN], char brands[][LEN],
               float prices[], int stocks[], int *n) {

    if (*n >= MAX) {
        printf("\nInventory is full!\n");
        return;
    }

    printf("\n===== ADD SCHOOL SUPPLY =====\n");

    printf("Enter item name: ");
    fgets(names[*n], LEN, stdin);
    removeNewline(names[*n]);

    if (strlen(names[*n]) == 0) {
        printf("Item name cannot be empty!\n");
        return;
    }

    printf("Enter brand: ");
    fgets(brands[*n], LEN, stdin);
    removeNewline(brands[*n]);

    if (strlen(brands[*n]) == 0) {
        printf("Brand cannot be empty!\n");
        return;
    }

    prices[*n] = getFloat("Enter price: ");
    stocks[*n] = getInteger("Enter stock quantity: ");

    if (stocks[*n] < 0) {
        printf("Invalid stock quantity!\n");
        return;
    }

    (*n)++;

    printf("\nSupply added successfully!\n");
}

// Display all supplies
void displaySupplies(char names[][LEN], char brands[][LEN],
                     float prices[], int stocks[], int n) {

    int i;

    printf("\n================ SCHOOL SUPPLIES INVENTORY ================\n");

    if (n == 0) {
        printf("No supplies available.\n");
        return;
    }

    printf("%-5s %-20s %-20s %-12s %-10s\n",
           "No.", "Item Name", "Brand", "Price", "Stock");

    printf("-----------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-5d %-20s %-20s P%-11.2f %-10d\n",
               i + 1, names[i], brands[i], prices[i], stocks[i]);
    }

    printf("===========================================================\n");
}

// Update an existing supply
void updateSupply(char names[][LEN], char brands[][LEN],
                  float prices[], int stocks[], int n) {

    int choice, index;

    if (n == 0) {
        printf("\nNo supplies to update.\n");
        return;
    }

    displaySupplies(names, brands, prices, stocks, n);

    choice = getInteger("Enter supply number to update: ");
    index = choice - 1;

    if (index < 0 || index >= n) {
        printf("Invalid supply number!\n");
        return;
    }

    printf("\n===== UPDATE SUPPLY =====\n");

    printf("1. Update Item Name\n");
    printf("2. Update Brand\n");
    printf("3. Update Price\n");
    printf("4. Update Stock\n");

    choice = getInteger("Choose field: ");

    switch (choice) {
        case 1:
            printf("Enter new item name: ");
            fgets(names[index], LEN, stdin);
            removeNewline(names[index]);
            break;

        case 2:
            printf("Enter new brand: ");
            fgets(brands[index], LEN, stdin);
            removeNewline(brands[index]);
            break;

        case 3:
            prices[index] = getFloat("Enter new price: ");
            break;

        case 4:
            stocks[index] = getInteger("Enter new stock: ");
            if (stocks[index] < 0) {
                printf("Invalid stock!\n");
                return;
            }
            break;

        default:
            printf("Invalid choice!\n");
            return;
    }

    printf("\nSupply updated successfully!\n");
}

// Delete a supply and shift remaining records
void deleteSupply(char names[][LEN], char brands[][LEN],
                  float prices[], int stocks[], int *n) {

    int choice, i;

    if (*n == 0) {
        printf("\nNo supplies to delete.\n");
        return;
    }

    displaySupplies(names, brands, prices, stocks, *n);

    choice = getInteger("Enter supply number to delete: ");

    if (choice < 1 || choice > *n) {
        printf("Invalid supply number!\n");
        return;
    }

    for (i = choice - 1; i < *n - 1; i++) {
        strcpy(names[i], names[i + 1]);
        strcpy(brands[i], brands[i + 1]);
        prices[i] = prices[i + 1];
        stocks[i] = stocks[i + 1];
    }

    (*n)--;

    printf("\nSupply deleted successfully!\n");
}

// Search supplies by partial name, ignoring case
void searchSupply(char names[][LEN], char brands[][LEN],
                  float prices[], int stocks[], int n) {

    char keyword[LEN];
    char itemCopy[LEN];
    int i, found = 0, j;

    printf("\nEnter item name to search: ");
    fgets(keyword, LEN, stdin);
    removeNewline(keyword);

    for (i = 0; keyword[i] != '\0'; i++)
        keyword[i] = (char)tolower((unsigned char)keyword[i]);

    printf("\n===== SEARCH RESULTS =====\n");

    for (i = 0; i < n; i++) {
        strcpy(itemCopy, names[i]);

        for (j = 0; itemCopy[j] != '\0'; j++)
            itemCopy[j] = (char)tolower((unsigned char)itemCopy[j]);

        if (strstr(itemCopy, keyword) != NULL) {
            printf("\nItem: %s\n", names[i]);
            printf("Brand: %s\n", brands[i]);
            printf("Price: P%.2f\n", prices[i]);
            printf("Stock: %d\n", stocks[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No matching supply found.\n");
}

// Sort supplies alphabetically or by price
void sortSupplies(char names[][LEN], char brands[][LEN],
                  float prices[], int stocks[], int n) {

    int choice, i, j, swapStock;
    float swapPrice;
    char temp[LEN];

    if (n == 0) {
        printf("\nNo supplies to sort.\n");
        return;
    }

    printf("\n===== SORT SUPPLIES =====\n");
    printf("1. Sort by Item Name (A-Z)\n");
    printf("2. Sort by Price (Lowest to Highest)\n");

    choice = getInteger("Enter choice: ");

    if (choice != 1 && choice != 2) {
        printf("Invalid choice!\n");
        return;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {

            int shouldSwap = 0;

            if (choice == 1 && strcmp(names[j], names[j + 1]) > 0)
                shouldSwap = 1;

            if (choice == 2 && prices[j] > prices[j + 1])
                shouldSwap = 1;

            if (shouldSwap) {
                strcpy(temp, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], temp);

                strcpy(temp, brands[j]);
                strcpy(brands[j], brands[j + 1]);
                strcpy(brands[j + 1], temp);

                swapPrice = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = swapPrice;

                swapStock = stocks[j];
                stocks[j] = stocks[j + 1];
                stocks[j + 1] = swapStock;
            }
        }
    }

    printf("\nSupplies sorted successfully!\n");
    displaySupplies(names, brands, prices, stocks, n);
}

// Purchase a supply and print receipt
void purchaseSupply(char names[][LEN], char brands[][LEN],
                    float prices[], int stocks[], int n) {

    int choice, quantity;
    float total, cash, change;

    if (n == 0) {
        printf("\nNo supplies available for purchase.\n");
        return;
    }

    displaySupplies(names, brands, prices, stocks, n);

    choice = getInteger("\nEnter supply number to purchase: ");

    if (choice < 1 || choice > n) {
        printf("Invalid supply number!\n");
        return;
    }

    int index = choice - 1;

    quantity = getInteger("Enter quantity: ");

    if (quantity <= 0) {
        printf("Quantity must be greater than zero!\n");
        return;
    }

    if (quantity > stocks[index]) {
        printf("Not enough stock available!\n");
        return;
    }

    total = prices[index] * quantity;

    printf("\nTotal Amount: P%.2f\n", total);

    cash = getFloat("Enter customer cash: ");

    if (cash < total) {
        printf("Insufficient cash! Purchase cancelled.\n");
        return;
    }

    change = cash - total;

    stocks[index] -= quantity;

    printf("\n");
    printf("============================================\n");
    printf("              SALES RECEIPT                 \n");
    printf("============================================\n");
    printf("%-20s: %s\n", "Item", names[index]);
    printf("%-20s: %s\n", "Brand", brands[index]);
    printf("%-20s: %d\n", "Quantity", quantity);
    printf("%-20s: P%.2f\n", "Unit Price", prices[index]);
    printf("--------------------------------------------\n");
    printf("%-20s: P%.2f\n", "TOTAL", total);
    printf("%-20s: P%.2f\n", "CASH", cash);
    printf("%-20s: P%.2f\n", "CHANGE", change);
    printf("============================================\n");
    printf("       THANK YOU FOR SHOPPING!\n");
    printf("============================================\n");

    printf("\nRemaining stock: %d\n", stocks[index]);
}

// Main program
int main() {

    int choice;

    do {
        printf("\n");
        printf("============================================\n");
        printf("         SCHOOL SUPPLIES STORE POS          \n");
        printf("============================================\n");
        printf("1. Add School Supply\n");
        printf("2. Display All Supplies\n");
        printf("3. Update Supply\n");
        printf("4. Delete Supply\n");
        printf("5. Search Supply\n");
        printf("6. Sort Supplies\n");
        printf("7. Purchase Supplies\n");
        printf("8. Exit\n");
        printf("============================================\n");

        choice = getInteger("Enter your choice: ");

        switch (choice) {

            case 1:
                addSupply(names, brands, prices, stocks, &n);
                break;

            case 2:
                displaySupplies(names, brands, prices, stocks, n);
                break;

            case 3:
                updateSupply(names, brands, prices, stocks, n);
                break;

            case 4:
                deleteSupply(names, brands, prices, stocks, &n);
                break;

            case 5:
                searchSupply(names, brands, prices, stocks, n);
                break;

            case 6:
                sortSupplies(names, brands, prices, stocks, n);
                break;

            case 7:
                purchaseSupply(names, brands, prices, stocks, n);
                break;

            case 8:
                printf("\nThank you for using School Supplies Store POS!\n");
                printf("Program terminated successfully.\n");
                break;

            default:
                printf("\nInvalid choice! Please select 1-8.\n");
        }

    } while (choice != 8);

    return 0;
}
