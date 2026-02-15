
#include "CUESDKInjection.h"

// checks file and protocol version of CUE to understand which of SDK functions can be used with this version of CUE
CorsairProtocolDetails CorsairPerformProtocolHandshake() {
    initLog();
    
    info("CALL: CorsairPerformProtocolHandshake()");

    connectClient();

    struct CorsairProtocolDetails details = {
        CUESDK_SDK_VERSION,
        CUESDK_SERVER_VERSION,
        CUESDK_SDK_PROTOCOL,
        CUESDK_SERVER_PROTOCOL,
        false
    };
    return details;
}

// returns last error that occured while using any of Corsair* functions
CorsairError CorsairGetLastError() {
    info("CALL: CorsairGetLastError()");

    return CorsairError::CE_Success;
}

//  requestes control using specified access mode. By default client has shared control over lighting so there is no need to call CorsairRequestControl unless client requires exclusive control
bool CorsairRequestControl(CorsairAccessMode accessMode) {
    info("CALL: CorsairRequestControl(accessMode=%d)", accessMode);

    saveOriginalModes();

    return true;
}

// returns number of connected Corsair devices that support lighting control.
int CorsairGetDeviceCount() {
    info("CALL: CorsairGetDeviceCount()");
    size_t count = getDeviceCount();

    info("DEVICES: Found %d device(s)", count);
    
    return count;
}

// returns information about device at provided index
CorsairDeviceInfo *CorsairGetDeviceInfo(int deviceIndex) {
    info("CALL: CorsairGetDeviceInfo(deviceIndex=%d)", deviceIndex);

    const orgb::Device * device = getDevice(deviceIndex);

    struct CorsairDeviceInfo *deviceInfo = new CorsairDeviceInfo[1];
    deviceInfo->type = mapDeviceTypeToCorsairDeviceType(device->type);
    deviceInfo->model = device->name.c_str();
    deviceInfo->ledsCount = device->leds.size();
    deviceInfo->capsMask = CorsairDeviceCaps::CDC_Lighting;
    deviceInfo->physicalLayout = CorsairPhysicalLayout::CPL_US;
    deviceInfo->logicalLayout = CorsairLogicalLayout::CLL_BE;

    info("DEVICE: %s with %d leds", deviceInfo->model, deviceInfo->ledsCount);

    return deviceInfo;
}

typedef struct CorsairLedPositions CorsairLedPositions;
typedef struct CorsairLedPosition CorsairLedPosition;

// provides list of keyboard LEDs with their physical positions.
CorsairLedPositions *_CorsairGetLedPositions(int deviceIndex) {
    const orgb::Device * device = getDevice(deviceIndex);

    CorsairLedPositions* positions = new CorsairLedPositions;
    positions->numberOfLed = device->leds.size();
    positions->pLedPosition = basicLayout;
    return positions;
}

// provides list of keyboard LEDs with their physical positions.
CorsairLedPositions *CorsairGetLedPositions() {
    info("CALL: CorsairGetLedPositions()");

    // TODO: Return for all devices as CorsairLedPositions

    return _CorsairGetLedPositions(0);
}

// provides list of keyboard or mousemat LEDs with their physical positions.
CorsairLedPositions *CorsairGetLedPositionsByDeviceIndex(int deviceIndex) {
    info("CALL: CorsairGetLedPositionsByDeviceIndex(deviceIndex=%d)", deviceIndex);

    return _CorsairGetLedPositions(deviceIndex);
}

bool _CorsairSetLedsColors(int size, CorsairLedColor* ledsColors) {
    const Device * device = getLastDevice();
    for(int i=0; i<size; i++) {
        debug("SET COLOR[%d]: LED %d to [%d, %d, %d]", 
            i,
            ledsColors[i].ledId,
            ledsColors[i].r,
            ledsColors[i].g,
            ledsColors[i].b);
        
        setLedColor(i, ledsColors[i].r, ledsColors[i].g, ledsColors[i].b);
    }

    return true;
}

bool CorsairSetLedsColors(int size, CorsairLedColor* ledsColors) {
    debug("CALL: CorsairSetLedsColors(size=%d)", size);
    return _CorsairSetLedsColors(size, ledsColors);
}

bool CorsairSetLedsColorsAsync(int size, CorsairLedColor* ledsColors, void(*CallbackType)(void*, bool, CorsairError), void *context) {
    debug("CALL: CorsairSetLedsColorsAsync(size=%d)", size);
    return _CorsairSetLedsColors(size, ledsColors);
}

// retrieves led id for key name taking logical layout into account.
CorsairLedId CorsairGetLedIdForKeyName(char keyName) {
    info("CALL: CorsairGetLedIdForKeyName(keyname=%c)", keyName);

    return CorsairLedId::CLK_Escape;
}

//releases previously requested control for specified access mode
bool CorsairReleaseControl(CorsairAccessMode accessMode) {
    info("CALL: CorsairReleaseControl(accessMode=%d)", accessMode);

    restoreOriginalModes();

    return true;
}