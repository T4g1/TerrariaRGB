#include <iostream>

#include <OpenRGB/Client.hpp>

using orgb::ConnectStatus;
using orgb::DeviceListResult;
using orgb::RequestStatus;
using orgb::DeviceType;

int main() {
    orgb::Client client("OpenRGB Test Client");
    ConnectStatus status = client.connect("127.0.0.1");
    if (status != ConnectStatus::Success) {
        std::cout << "OpenRGB SDK: Failed to connect: " << enumString(status) << " (error code: " << int(client.getLastSystemError()) << ")" << std::endl;
    } else {
        std::cout << "OpenRGB SDK: Connected" << std::endl;
    }

    DeviceListResult result = client.requestDeviceList();
    if (result.status != RequestStatus::Success) {
        std::cout << "OpenRGB SDK: Failed to get device list: " << enumString(status) << " (error code: " << int(client.getLastSystemError()) << ")" << std::endl;
        return 2;
    }

	std::cout << "devices = [" << std::endl;
	for (const orgb::Device & device : result.devices)
	{
		print(device, 1);
	}
	std::cout << "]" << std::endl;
    
    return 0;
}