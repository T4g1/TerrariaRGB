#include "mapper.h"

#include <map>

CorsairDeviceType mapDeviceTypeToCorsairDeviceType(DeviceType type) {
    switch(type) {
        case DeviceType::Mouse:
            return CorsairDeviceType::CDT_Mouse;
        case DeviceType::Keyboard:
            return CorsairDeviceType::CDT_Keyboard;
        case DeviceType::Headset:
            return CorsairDeviceType::CDT_Headset;
        case DeviceType::MouseMat:
            return CorsairDeviceType::CDT_MouseMat;
        default:
            return CorsairDeviceType::CDT_Unknown;
    }
}