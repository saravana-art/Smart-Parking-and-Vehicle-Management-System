#include "parking.h"

// static variable to track total cumulative vehicles parked
static int totalParkingCount = 0;

int getTotalParkedCount(void) {
    return totalParkingCount;
}

void initializeSlots(ParkingSlot slots[], int count) {
    register int i;
    for (i = 0; i < count; i++) {
        slots[i].slotNumber = i + 1;
        slots[i].isOccupied = 0;
        slots[i].entryTime = 0;
    }
}

// Uses 'register' storage class for fast slot searching
int allocateSlot(ParkingSlot slots[], int count) {
    register int i;
    for (i = 0; i < count; i++) {
        if (slots[i].isOccupied == 0) {
            return i; // Return index of first vacant slot
        }
    }
    return -1; // Parking full
}

void vehicleEntry(ParkingSlot slots[], ParkingRecord records[], int *recordCount) {
    int slotIdx = allocateSlot(slots, totalSlots);
    if (slotIdx == -1) {
        printf("\n[!] Parking is FULL! No vacant slots available.\n");
        return;
    }

    if (*recordCount >= MAX_RECORDS) {
        printf("\n[!] Maximum record limit reached.\n");
        return;
    }

    ParkingSlot *slot = &slots[slotIdx];
    Vehicle *v = &slot->parkedVehicle;

    printf("\n--- Vehicle Entry ---\n");
    printf("Owner Name: ");
    scanf(" %49[^\n]", v->ownerName);

    printf("Vehicle Type (Car/Bike/SUV): ");
    scanf(" %19s", v->vehicleType);

    printf("Select ID Type (1 = Registration Number, 2 = Parking Pass ID): ");
    scanf("%d", &v->idType);

    if (v->idType == 2) {
        printf("Enter Parking Pass ID: ");
        scanf(" %19s", v->id.passID);
    } else {
        v->idType = 1;
        printf("Enter Registration Number: ");
        scanf(" %19s", v->id.regNumber);
    }

    slot->isOccupied = 1;
    slot->entryTime = time(NULL);

    // Update static total count
    totalParkingCount++;

    // Create parking record via pointer
    ParkingRecord *rec = &records[*recordCount];
    rec->recordId = totalParkingCount;
    rec->slotNumber = slot->slotNumber;
    strcpy(rec->ownerName, v->ownerName);
    strcpy(rec->vehicleIdentifier,
           (v->idType == 2) ? v->id.passID : v->id.regNumber);
    rec->entryTime = slot->entryTime;
    rec->exitTime = 0;
    rec->feePaid = 0.0f;
    rec->isExited = 0;

    // Log entry to file
    saveLogToFile(rec, "ENTRY");

    (*recordCount)++;

    printf("\n[OK] Vehicle parked successfully!\n");
    printf("     Record ID   : %d\n", rec->recordId);
    printf("     Slot Number : %d\n", slot->slotNumber);
    printf("     Identifier  : %s\n", rec->vehicleIdentifier);
    printf("     Total Entries Today: %d\n", totalParkingCount);
}
