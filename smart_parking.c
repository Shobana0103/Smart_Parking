
#include <stdio.h>
#include <string.h>

#define MAX_SLOTS 10

// Shared parking settings
int parkingRate = 20;
extern int parkingRate;

// Union: Alternative vehicle identification
union VehicleID {
    char registrationNo[20];
    char parkingPassID[20];
};

// Structures
struct Vehicle {
    char ownerName[50];
    int vehicleType;
    int idType;
    union VehicleID id;
};

struct ParkingSlot {
    int slotNumber;
    int isOccupied;
    struct Vehicle vehicle;
};

struct ParkingRecord {
    char vehicleID[20];
    int slotNumber;
    int duration;
    int fee;
};

// Array of parking slots
struct ParkingSlot slots[MAX_SLOTS];

// Function declarations
void initializeSlots();
int allocateSlot();
void vehicleEntry();
void displaySlots();
void vehicleExit();
int calculateParkingFee(int hours);
void generateReport();
void saveRecord(struct ParkingRecord *record);
void displayVehicle(struct Vehicle *v);

// Initialize parking slots
void initializeSlots() {
    int i;
    for (i = 0; i < MAX_SLOTS; i++) {
        slots[i].slotNumber = i + 1;
        slots[i].isOccupied = 0;
    }
}

// Allocate an available slot
int allocateSlot() {
    register int i;

    for (i = 0; i < MAX_SLOTS; i++) {
        if (slots[i].isOccupied == 0) {
            return i;
        }
    }
    return -1;
}

// Display vehicle details using pointer
void displayVehicle(struct Vehicle *v) {
    printf("\nOwner Name: %s", v->ownerName);

    if (v->idType == 1)
        printf("\nRegistration Number: %s",
               v->id.registrationNo);
    else
        printf("\nParking Pass ID: %s",
               v->id.parkingPassID);

    if (v->vehicleType == 1)
        printf("\nVehicle Type: Two Wheeler\n");
    else
        printf("\nVehicle Type: Four Wheeler\n");
}

// Vehicle entry
void vehicleEntry() {
    static int totalVehicles = 0;
    int index;
    struct Vehicle *v;

    index = allocateSlot();

    if (index == -1) {
        printf("\nSorry! Parking is Full.\n");
        return;
    }

    v = &slots[index].vehicle;

    printf("\nEnter Owner Name: ");
    scanf(" %49[^\n]", v->ownerName);

    printf("\n1. Two Wheeler\n2. Four Wheeler");
    printf("\nEnter Vehicle Type: ");
    scanf("%d", &v->vehicleType);

    printf("\n1. Registration Number");
    printf("\n2. Parking Pass ID");
    printf("\nChoose ID Type: ");
    scanf("%d", &v->idType);

    if (v->idType == 1) {
        printf("Enter Registration Number: ");
        scanf("%19s", v->id.registrationNo);
    } else if (v->idType == 2) {
        printf("Enter Parking Pass ID: ");
        scanf("%19s", v->id.parkingPassID);
    } else {
        printf("Invalid ID type.\n");
        return;
    }

    if (v->vehicleType != 1 && v->vehicleType != 2) {
        printf("Invalid vehicle type.\n");
        return;
    }

    slots[index].isOccupied = 1;
    totalVehicles++;

    printf("\nVehicle Entry Successful!");
    printf("\nAllocated Slot: %d\n",
           slots[index].slotNumber);

    printf("Total Vehicles Entered: %d\n", totalVehicles);

    {
        struct ParkingRecord record;
        if (v->idType == 1)
            strcpy(record.vehicleID, v->id.registrationNo);
        else
            strcpy(record.vehicleID, v->id.parkingPassID);

        record.slotNumber = slots[index].slotNumber;
        record.duration = 0;
        record.fee = 0;

        saveRecord(&record);
    }
}

// Display available and occupied slots
void displaySlots() {
    int i;

    printf("\n------ PARKING SLOT STATUS ------\n");

    for (i = 0; i < MAX_SLOTS; i++) {
        printf("Slot %d : ",
               slots[i].slotNumber);

        if (slots[i].isOccupied == 1)
            printf("Occupied\n");
        else
            printf("Available\n");
    }
}

// Calculate parking fee
int calculateParkingFee(int hours) {
    auto int fee;

    fee = hours * parkingRate;
    return fee;
}

// Save records in file
void saveRecord(struct ParkingRecord *record) {
    FILE *fp;

    fp = fopen("parking_records.txt", "a");

    if (fp == NULL) {
        printf("File could not be opened.\n");
        return;
    }

    fprintf(fp,
        "Vehicle ID: %s | Slot: %d | Hours: %d | Fee: %d\n",
        record->vehicleID,
        record->slotNumber,
        record->duration,
        record->fee);

    fclose(fp);
}

// Vehicle exit
void vehicleExit() {
    int slotNo, hours, fee;
    int index;
    struct ParkingRecord record;

    printf("\nEnter Parking Slot Number: ");
    scanf("%d", &slotNo);

    if (slotNo < 1 || slotNo > MAX_SLOTS) {
        printf("Invalid Slot Number.\n");
        return;
    }

    index = slotNo - 1;

    if (slots[index].isOccupied == 0) {
        printf("This slot is already empty.\n");
        return;
    }

    printf("\nVehicle Details:");
    displayVehicle(&slots[index].vehicle);

    printf("\nEnter Parking Duration in Hours: ");
    scanf("%d", &hours);

    if (hours <= 0) {
        printf("Invalid duration.\n");
        return;
    }

    fee = calculateParkingFee(hours);

    if (slots[index].vehicle.idType == 1)
        strcpy(record.vehicleID,
               slots[index].vehicle.id.registrationNo);
    else
        strcpy(record.vehicleID,
               slots[index].vehicle.id.parkingPassID);

    record.slotNumber = slotNo;
    record.duration = hours;
    record.fee = fee;

    printf("\n------ PARKING BILL ------");
    printf("\nDuration: %d Hours", hours);
    printf("\nRate: Rs.%d per hour", parkingRate);
    printf("\nTotal Fee: Rs.%d\n", fee);

    saveRecord(&record);

    slots[index].isOccupied = 0;

    printf("\nVehicle Exit Successful!");
    printf("\nSlot %d is now Available.\n", slotNo);
}

// Display saved records
void generateReport() {
    FILE *fp;
    char line[200];

    fp = fopen("parking_records.txt", "r");

    if (fp == NULL) {
        printf("\nNo parking records found.\n");
        return;
    }

    printf("\n------ PARKING HISTORY REPORT ------\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }

    fclose(fp);
}

// Main function
int main() {
    int choice;

    initializeSlots();

    do {
        printf("\n\n================================");
        printf("\n     SMART PARKING SYSTEM");
        printf("\n================================");
        printf("\n1. Vehicle Entry");
        printf("\n2. Display Parking Slots");
        printf("\n3. Vehicle Exit & Fee");
        printf("\n4. Generate Parking Report");
        printf("\n5. Exit");
        printf("\nEnter Your Choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                vehicleEntry();
                break;

            case 2:
                displaySlots();
                break;

            case 3:
                vehicleExit();
                break;

            case 4:
                generateReport();
                break;

            case 5:
                printf("\nThank You!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 5);

    return 0;
}
