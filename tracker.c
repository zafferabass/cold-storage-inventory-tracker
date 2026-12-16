#include <stdio.h>
#include <string.h>

#define MAX_BATCHES 100
#define FILE_NAME "inventory.txt"

struct Batch {
    int batchId;
    char variety[30];
    char clientName[40];
    int cratesAvailable;
};

void loadFromFile(struct Batch inv[], int *count);
void saveToFile(struct Batch inv[], int count);
void addBatch(struct Batch inv[], int *count);
void viewInventory(struct Batch inv[], int count);
void dispatchOrder(struct Batch inv[], int count);

int main() {
    struct Batch inventory[MAX_BATCHES];
    int count = 0;
    int choice = 0;

    loadFromFile(inventory, &count);

    do {
        printf("\n=== FRUITMONT COLD STORAGE TRACKER ===\n");
        printf("1. Add Incoming Crate Batch\n");
        printf("2. View Current Inventory\n");
        printf("3. Dispatch Crates (Client Order)\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 0;
        }

        switch (choice) {
            case 1:
                addBatch(inventory, &count);
                break;
            case 2:
                viewInventory(inventory, count);
                break;
            case 3:
                dispatchOrder(inventory, count);
                break;
            case 4:
                saveToFile(inventory, count);
                printf("All records saved to %s. Exiting tracker.\n", FILE_NAME);
                break;
            default:
                printf("Invalid choice. Please enter 1 to 4.\n");
        }
    } while (choice != 4);

    return 0;
}

void loadFromFile(struct Batch inv[], int *count) {
    FILE *fp = fopen(FILE_NAME, "r");
    int i = 0;

    if (fp == NULL) {
        return;
    }

    while (i < MAX_BATCHES &&
           fscanf(fp, " %d|%29[^|]|%39[^|]|%d",
                  &inv[i].batchId,
                  inv[i].variety,
                  inv[i].clientName,
                  &inv[i].cratesAvailable) == 4) {
        i++;
    }

    *count = i;
    fclose(fp);
    printf("Loaded %d saved batch(es) from %s.\n", *count, FILE_NAME);
}

void saveToFile(struct Batch inv[], int count) {
    FILE *fp = fopen(FILE_NAME, "w");
    int i;

    if (fp == NULL) {
        printf("Error: Unable to open %s for saving.\n", FILE_NAME);
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%d\n",
                inv[i].batchId,
                inv[i].variety,
                inv[i].clientName,
                inv[i].cratesAvailable);
    }

    fclose(fp);
}

void addBatch(struct Batch inv[], int *count) {
    if (*count >= MAX_BATCHES) {
        printf("Storage limit reached!\n");
        return;
    }

    printf("Enter Batch ID (number): ");
    scanf("%d", &inv[*count].batchId);

    printf("Enter Apple Variety (e.g., Red Delicious): ");
    scanf(" %29[^\n]", inv[*count].variety);

    printf("Enter Client / Grower Name: ");
    scanf(" %39[^\n]", inv[*count].clientName);

    printf("Enter Number of Crates: ");
    scanf("%d", &inv[*count].cratesAvailable);

    (*count)++;
    saveToFile(inv, *count);
    printf("Batch added and saved to %s.\n", FILE_NAME);
}

void viewInventory(struct Batch inv[], int count) {
    int i;
    int totalCrates = 0;

    if (count == 0) {
        printf("Inventory is currently empty.\n");
        return;
    }

    printf("\n%-10s %-18s %-22s %-10s\n", "Batch ID", "Variety", "Client", "Crates");
    printf("--------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-10d %-18s %-22s %-10d\n",
               inv[i].batchId,
               inv[i].variety,
               inv[i].clientName,
               inv[i].cratesAvailable);
        totalCrates += inv[i].cratesAvailable;
    }
    printf("--------------------------------------------------------------\n");
    printf("Total Crates in Cold Storage: %d\n", totalCrates);
}

void dispatchOrder(struct Batch inv[], int count) {
    int i, id, qty;
    int found = 0;

    if (count == 0) {
        printf("No stock available to dispatch.\n");
        return;
    }

    printf("Enter Batch ID to dispatch from: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (inv[i].batchId == id) {
            found = 1;
            printf("Available crates in Batch %d: %d\n", id, inv[i].cratesAvailable);
            printf("Enter crates to dispatch: ");
            scanf("%d", &qty);

            if (qty <= 0) {
                printf("Quantity must be greater than zero.\n");
            } else if (qty > inv[i].cratesAvailable) {
                printf("Insufficient stock! Dispatch cancelled.\n");
            } else {
                inv[i].cratesAvailable -= qty;
                saveToFile(inv, count);
                printf("Dispatched %d crates. Remaining stock: %d (saved).\n",
                       qty, inv[i].cratesAvailable);
            }
            break;
        }
    }

    if (!found) {
        printf("Batch ID %d not found.\n", id);
    }
}
