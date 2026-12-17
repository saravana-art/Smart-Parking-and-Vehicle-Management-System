#ifndef PARKING_H
#define PARKING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SLOTS 10
#define MAX_RECORDS 100
#define LOG_FILE "parking_log.txt"

// extern shared parking settings (defined in settings.c)
extern int totalSlots;
extern float ratePerHour;
extern float minCharge;

// Union: alternative vehicle identification details
typedef union {
    char regNumber[20];
    char passID[20];
} VehicleID;

// Structure: Vehicle details
typedef struct {
    int idType;         // 1 = Registration Number, 2 = Parking Pass ID
    VehicleID id;
    char ownerName[50];
    char vehicleType[20]; // Car, Bike, etc.
} Vehicle;

// Structure: Parking slot details
typedef struct {
    int slotNumber;
    int isOccupied;     // 0 = Vacant, 1 = Occupied
    Vehicle parkedVehicle;
    time_t entryTime;
} ParkingSlot;

// Structure: Entry/Exit & Payment record
typedef struct {
    int recordId;
    int slotNumber;
    char vehicleIdentifier[20];
    char ownerName[50];
    time_t entryTime;
    time_t exitTime;
    float feePaid;
    int isExited;       // 0 = Currently parked, 1 = Exited
} ParkingRecord;

// Function Prototypes (passing via pointers)
void initializeSlots(ParkingSlot slots[], int count);
int allocateSlot(ParkingSlot slots[], int count);
void vehicleEntry(ParkingSlot slots[], ParkingRecord records[], int *recordCount);
float calculateParkingFee(time_t entryTime, time_t exitTime);
void vehicleExit(ParkingSlot slots[], ParkingRecord records[], int recordCount);
void saveLogToFile(const ParkingRecord *rec, const char *eventType);
void displaySlots(const ParkingSlot slots[], int count);
void displayReport(const ParkingRecord records[], int recordCount);
int getTotalParkedCount(void);

#endif
