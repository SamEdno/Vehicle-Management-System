#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char brand[30];
    char model[30];
    int year;
} Vehicle;

Vehicle *vehicles = NULL;
int count = 0;

// Add vehicle
void addVehicle() {
    vehicles = realloc(vehicles, (count + 1) * sizeof(Vehicle));

    printf("ID: ");
    scanf("%d", &vehicles[count].id);

    printf("Brand: ");
    scanf("%s", vehicles[count].brand);

    printf("Model: ");
    scanf("%s", vehicles[count].model);

    printf("Year: ");
    scanf("%d", &vehicles[count].year);

    count++;

    printf("Vehicle added successfully.\n");
}

// Display vehicles
void displayVehicles() {
    if (count == 0) {
        printf("No vehicles available.\n");
        return;
    }

    printf("\n--- Vehicle List ---\n");

    for (int i = 0; i < count; i++) {
        printf("ID: %d | Brand: %s | Model: %s | Year: %d\n",
               vehicles[i].id,
               vehicles[i].brand,
               vehicles[i].model,
               vehicles[i].year);
    }
}

// Search vehicle
void searchVehicle() {
    int id;
    printf("Enter vehicle ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (vehicles[i].id == id) {
            printf("Found:\n");
            printf("Brand: %s\n", vehicles[i].brand);
            printf("Model: %s\n", vehicles[i].model);
            printf("Year: %d\n", vehicles[i].year);
            return;
        }
    }

    printf("Vehicle not found.\n");
}

// Edit vehicle
void editVehicle() {
    int id;

    printf("Enter vehicle ID to edit: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (vehicles[i].id == id) {

            printf("New Brand: ");
            scanf("%s", vehicles[i].brand);

            printf("New Model: ");
            scanf("%s", vehicles[i].model);

            printf("New Year: ");
            scanf("%d", &vehicles[i].year);

            printf("Vehicle updated.\n");
            return;
        }
    }

    printf("Vehicle not found.\n");
}

// Delete vehicle
void deleteVehicle() {
    int id;

    printf("Enter vehicle ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {

        if (vehicles[i].id == id) {

            for (int j = i; j < count - 1; j++) {
                vehicles[j] = vehicles[j + 1];
            }

            count--;

            vehicles = realloc(vehicles, count * sizeof(Vehicle));

            printf("Vehicle deleted.\n");
            return;
        }
    }

    printf("Vehicle not found.\n");
}

// Save to file
void saveToFile() {
    FILE *file = fopen("vehicles.dat", "wb");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, file);
    fwrite(vehicles, sizeof(Vehicle), count, file);

    fclose(file);

    printf("Data saved.\n");
}

// Load from file
void loadFromFile() {
    FILE *file = fopen("vehicles.dat", "rb");

    if (file == NULL)
        return;

    fread(&count, sizeof(int), 1, file);

    vehicles = malloc(count * sizeof(Vehicle));

    fread(vehicles, sizeof(Vehicle), count, file);

    fclose(file);
}

// Menu
void menu() {
    int choice;

    do {
        printf("\n===== Vehicle Management System =====\n");
        printf("1. Add Vehicle\n");
        printf("2. Display Vehicles\n");
        printf("3. Search Vehicle\n");
        printf("4. Edit Vehicle\n");
        printf("5. Delete Vehicle\n");
        printf("6. Save Data\n");
        printf("0. Exit\n");
        printf("Choice: ");

        scanf("%d", &choice);

        switch(choice) {
            case 1: addVehicle(); break;
            case 2: displayVehicles(); break;
            case 3: searchVehicle(); break;
            case 4: editVehicle(); break;
            case 5: deleteVehicle(); break;
            case 6: saveToFile(); break;
            case 0: saveToFile(); break;
            default: printf("Invalid choice.\n");
        }

    } while(choice != 0);
}

int main() {
    loadFromFile();
    menu();

    free(vehicles);

    return 0;
}