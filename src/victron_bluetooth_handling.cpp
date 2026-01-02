#include "victron_bluetooth_handling.h"
#include <Arduino.h>

#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

#define VICTRON_COMPANY_ID 0x02E1
#define VICTRON_FRAME_TYPE 0x10

// ================== private ==================
bool isVictronAdv(const std::string& mfg) {
  if (mfg.length() < 4) return false;

  uint8_t b0 = mfg[0];
  uint8_t b1 = mfg[1];
  uint8_t frameType = mfg[2];

  uint16_t companyId = b0 | (b1 << 8);
  return companyId == VICTRON_COMPANY_ID && frameType == VICTRON_FRAME_TYPE;
}

// ================== public ==================
void setupVictronBluetoothHandling() {
  Serial.println("Initializing BLE device...");
  BLEDevice::init("ESP32_BLE_Scanner");
}

std::vector<VictronDevice> scanVictronBluetoothDevices() {
  BLEScan* pBLEScan = BLEDevice::getScan();
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99);

  BLEScanResults scanResults = pBLEScan->start(5, false);

  std::vector<VictronDevice> victronDevices;
  for (int i = 0; i < scanResults.getCount(); i++) {
    BLEAdvertisedDevice device = scanResults.getDevice(i);
    std::string mfg = device.getManufacturerData();
    if (isVictronAdv(mfg)) {
        String address = String(device.getAddress().toString().c_str());;
      String name = device.haveName() ? String(device.getName().c_str()) : String("");
      String serviceUuid = device.haveServiceUUID() ? String(device.getServiceUUID().toString().c_str()) : String("");
      String serviceData = device.haveServiceData() ? String(device.getServiceData().c_str()) : String("");
      String appearance = device.haveAppearance() ? String(device.getAppearance()) : String("");
      String txPower = device.haveTXPower() ? String(device.getTXPower()) : String("");

      Serial.println("Found Victron device:");
      Serial.println("  Address: " + address);
      Serial.println("  Name: " + name);
      Serial.println("  RSSI: " + String(device.getRSSI()));
      Serial.println("  Service UUID: " + serviceUuid);
      Serial.println("  Service Data: " + serviceData);
      Serial.println("  Appearance: " + appearance);
      Serial.println("  TX Power: " + txPower);

      victronDevices.emplace_back(
        device.getAddress(),
        device.getRSSI(),
        (uint8_t)mfg[4] | ((uint8_t)mfg[5] << 8),
        (uint8_t)mfg[6],
        name);
    }
  }

  return victronDevices;
}