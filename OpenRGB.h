#ifndef _OPENRGB_H_
#define _OPENRGB_H_

#define SDK_HOST "127.0.0.1"

#include <OpenRGB/Client.hpp>

#include "log.h"

using namespace orgb;
using orgb::ConnectStatus;
using orgb::DeviceListResult;
using orgb::RequestStatus;
using orgb::DeviceType;

bool connectClient();
size_t getDeviceCount();
const Device* getDevice(int deviceIndex);
const Device* getLastDevice();
void setLedColor(int ledIndex, uint8_t r, uint8_t g, uint8_t b);
void saveOriginalModes();
void restoreOriginalModes();

#endif