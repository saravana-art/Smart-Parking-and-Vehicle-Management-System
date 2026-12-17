#include "parking.h"

// Uses 'auto' storage class explicitly for fee calculation variables
float calculateParkingFee(time_t entryTime, time_t exitTime) {
    auto double seconds = difftime(exitTime, entryTime);
    auto double hours = seconds / 3600.0;
    auto float fee = 0.0f;

    if (hours < 1.0) {
        fee = minCharge;
    } else {
        fee = (float)(hours * ratePerHour);
        if (fee < minCharge) {
            fee = minCharge;
        }
    }
    return fee;
}

// File pointer implementation to save entry, exit, and payment records
void saveLogToFile(const ParkingRecord *rec, const char *eventType) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        printf("\n[!] Error opening log file %s\n", LOG_FILE);
        return;
    }

    char timeBuf[30];
    time_t now = (strcmp(eventType, "ENTRY") == 0) ? rec->entryTime : rec->exitTime;
    struct tm *t = localtime(&now);
    strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d %H:%M:%S", t);

    fprintf(fp, "[%s] RecordID:%d | Slot:%d | ID:%s | Owner:%s | Time:%s | Fee:%.2f\n",
            eventType,
            rec->recordId,
            rec->slotNumber,
            rec->vehicleIdentifier,
            rec->ownerName,
            timeBuf,
            rec->feePaid);

    fclose(fp);
}

void vehicleExit(ParkingSlot slots[], ParkingRecord records[], int recordCount) {
    int slotNum;
    printf("\n--- Vehicle Exit ---\n");
    printf("Enter Slot Number (1 - %d): ", totalSlots);
    scanf("%d", &slotNum);

    if (slotNum < 1 || slotNum > totalSlots) {
        printf("\n[!] Invalid slot number.\n");
        return;
    }

    ParkingSlot *slot = &slots[slotNum - 1];
    if (slot->isOccupied == 0) {
        printf("\n[!] Slot %d is already vacant.\n", slotNum);
        return;
    }

    time_t exitTime = time(NULL);
    float fee = calculateParkingFee(slot->entryTime, exitTime);

    char idStr[20];
    strcpy(idStr, (slot->parkedVehicle.idType == 2)
                      ? slot->parkedVehicle.id.passID
                      : slot->parkedVehicle.id.regNumber);

    // Update matching active record
    register int i;
    for (i = recordCount - 1; i >= 0; i--) {
        if (records[i].slotNumber == slotNum && records[i].isExited == 0) {
            records[i].exitTime = exitTime;
            records[i].feePaid = fee;
            records[i].isExited = 1;
            saveLogToFile(&records[i], "EXIT");
            break;
        }
    }

    printf("\n[OK] Exit Receipt\n");
    printf("     Slot Number : %d\n", slotNum);
    printf("     Vehicle ID  : %s\n", idStr);
    printf("     Duration    : %.0f seconds\n", difftime(exitTime, slot->entryTime));
    printf("     Amount Due  : %.2f\n", fee);

    // Free the slot
    slot->isOccupied = 0;
    slot->entryTime = 0;
}
