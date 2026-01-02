#pragma once

#include <Arduino.h>
#include <BLEAddress.h>

struct VictronDevice {
  BLEAddress address;
  int rssi;
  uint16_t deviceId;
  uint8_t productClass;
  String name;

  // Konstruktor für emplace_back
    VictronDevice(BLEAddress addr, int r, uint16_t devId, uint8_t prodClass, String name)
        : address(addr), rssi(r), deviceId(devId), productClass(prodClass), name(name) {}

  String toJson() {
    String addressStr = address.toString().c_str();

    String json = "{";
    json += "\"address\":\"" + addressStr + "\",";
    json += "\"rssi\":" + String(rssi) + ",";
    json += "\"deviceId\":" + String(deviceId) + ",";
    json += "\"productClass\":" + String(productClass) + ",";
    json += "\"name\":\"" + name + "\"";
    json += "}";

    return json;
  }
};
