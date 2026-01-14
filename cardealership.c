/*SCS3/150921/2025
SCS3/150967/2025
SCS3/2498/2025
SCS3/150379/2025*/

//github link:https://github.com/Abdulwaheedka/C-Project


#include <stdio.h>
#include <stdlib.h>
struct Vehicle {
    char id[10];
    char model[30];
    int year;
    float price;
};

void addVehicle();
void viewInventory();
void clearInputBuffer();

int main() {
    int choice;

    do {
       printf("\n===== MKERNON MOTORS CAR INVENTORY SYSTEM =====\n");
        printf("1. Add new vehicle\n");
        printf("2. View inventory\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input. Try again.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                addVehicle();
                break;
            case 2:
                viewInventory();
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 3);
}
void clearInputBuffer() {
    while (getchar() != '\n');
}
void addVehicle() {
    struct Vehicle v;
    FILE *fp = fopen("inventory.txt", "a");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter Vehicle ID: ");
    scanf("%s", v.id);
    printf("Enter Model: ");
    scanf("%s", v.model);
    printf("Enter Year: ");
    scanf("%d", &v.year);
    printf("Enter Price: ");
    scanf("%f", &v.price);

    fprintf(fp, "%s %s %d %.2f\n",
            v.id, v.model, v.year, v.price);

    fclose(fp);
    printf("Vehicle added successfully.\n");
}

void viewInventory() {
    struct Vehicle v;
    FILE *fp = fopen("inventory.txt", "r");

    if (fp == NULL) {
        printf("No inventory records found.\n");
        return;
    }

    printf("\n--- VEHICLES IN INVENTORY ---\n");

    int count = 0;
    while (fscanf(fp, "%s %s %d %f",
                  v.id, v.model, &v.year, &v.price) == 4) {
        printf("ID: %s  Model: %s  Year: %d  Price: %.2f\n",
               v.id, v.model, v.year, v.price);
        count++;
    }

    if (count == 0) {
        printf("Inventory is empty.\n");
    }

    fclose(fp);
}


