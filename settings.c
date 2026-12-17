Smart Parking and Vehicle Management System
#include "parking.h"

// Shared parking settings referenced via 'extern' across modules
int totalSlots = MAX_SLOTS;
float ratePerHour = 20.0f;   // Currency per hour
float minCharge = 10.0f;     // Minimum parking fee
