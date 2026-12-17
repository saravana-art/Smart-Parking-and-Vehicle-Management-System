#include "parking.h"

void displaySlots(const ParkingSlot slots[], int count) {
    register int i;
    int vacant = 0;

    printf("\n--- Parking Slot Status ---\n");
    printf("%-6s %-10s %-18s %-15s\n", "Slot", "Status", "Identifier", "Owner");
    printf("---------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        if (slots[i].isOccupied) {
            const Vehicle *v = &slots[i].parkedVehicle;
            const char *idStr = (v->idType == 2) ? v->id.passID : v->id.regNumber;
            printf("%-6d %-10s %-18s %-15s\n",
                   slots[i].slotNumber, "Occupied", idStr, v->ownerName);
        } else {
            printf("%-6d %-10s %-18s %-15s\n",
                   slots[i].slotNumber, "Vacant", "-", "-");
            vacant++;
        }
    }
    printf("---------------------------------------------------\n");
    printf("Vacant: %d | Occupied: %d | Total Entries: %d\n",
           vacant, count - vacant, getTotalParkedCount());
}

void displayReport(const ParkingRecord records[], int recordCount) {
    register int i;
    float totalRevenue = 0.0f;

    printf("\n--- Vehicle Entry/Exit Report ---\n");
    if (recordCount == 0) {
        printf("No records found.\n");
        return;
    }

    printf("%-5s %-6s %-15s %-12s %-10s\n", "RecID", "Slot", "Identifier", "Status", "Fee");
    printf("---------------------------------------------------\n");
    for (i = 0; i < recordCount; i++) {
        printf("%-5d %-6d %-15s %-12s %.2f\n",
               records[i].recordId,
               records[i].slotNumber,
               records[i].vehicleIdentifier,
               records[i].isExited ? "Exited" : "Parked",
               records[i].feePaid);
        totalRevenue += records[i].feePaid;
    }
    printf("---------------------------------------------------\n");
    printf("Total Records: %d | Total Revenue: %.2f\n", recordCount, totalRevenue);
    printf("(Full timestamped logs saved in '%s')\n", LOG_FILE);
}

int main(void) {
    ParkingSlot slots[MAX_SLOTS];
    ParkingRecord records[MAX_RECORDS];
    int recordCount = 0;
    int choice;

    initializeSlots(slots, totalSlots);

    do {
        printf("\n============================================\n");
        printf(" Smart Parking & Vehicle Management System\n");
        printf("============================================\n");
        printf("1. Vehicle Entry\n");
        printf("2. Vehicle Exit & Fee Calculation\n");
        printf("3. View Parking Slot Status\n");
        printf("4. View Entry/Exit Report\n");
        printf("5. Exit Program\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                vehicleEntry(slots, records, &recordCount);
                break;
            case 2:
                vehicleExit(slots, records, recordCount);
                break;
            case 3:
                displaySlots(slots, totalSlots);
                break;
            case 4:
                displayReport(records, recordCount);
                break;
            case 5:
                printf("\nExiting Smart Parking System. Goodbye!\n");
                break;
            default:
                printf("\n[!] Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
