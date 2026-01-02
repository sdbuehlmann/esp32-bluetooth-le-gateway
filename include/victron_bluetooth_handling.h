#include <vector>
#include <BLEAddress.h>

#include "victron_device.h"


/*
 * Setup the Victron Bluetooth handling.
 */
void setupVictronBluetoothHandling();

/*
 * Scan for Victron Bluetooth devices and return the list.
 */
std::vector<VictronDevice> scanVictronBluetoothDevices();