#include <windows.h>
#include <iostream>
#include <fstream>

#include "CUESDK/include/CUESDK.h"

#define CUESDK_DLL_PATH "C:\\Users\\T4g1\\Documents\\Projets\\TerrariaRGB\\CUESDK\\bin\\i386\\CUESDK_2015.dll"
#define CUESDK_INJECTED_DLL_PATH "C:\\Users\\T4g1\\Documents\\Projets\\TerrariaRGB\\CUESDK_2015.dll"

typedef CorsairProtocolDetails (__stdcall *f_CorsairPerformProtocolHandshake)();

void ErrorExit() 
{ 
    // Retrieve the system error message for the last-error code

    LPVOID lpMsgBuf;
    DWORD dw = GetLastError(); 
    
    std::cout << "Error code: " << dw << std::endl;

    if (FormatMessage(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | 
        FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        dw,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPTSTR) &lpMsgBuf,
        0, NULL) == 0
    ) {
        std::cout << "FormatMessage failed" << std::endl;
        ExitProcess(dw);
    }
    
    std::cout << "Error message: " << (LPTSTR) lpMsgBuf << std::endl;

    LocalFree(lpMsgBuf);
    ExitProcess(dw); 
}

int main()
{
    std::cout << "Loading CUE SDK DLL..." << std::endl;
    HINSTANCE hGetProcIDDLL = LoadLibrary(CUESDK_INJECTED_DLL_PATH);
    if (!hGetProcIDDLL) {
        ErrorExit();
    }

    std::cout << "Loading CUE SDK CorsairPerformProtocolHandshake..." << std::endl;
    f_CorsairPerformProtocolHandshake CorsairPerformProtocolHandshake = (f_CorsairPerformProtocolHandshake)GetProcAddress(hGetProcIDDLL, "CorsairPerformProtocolHandshake");
    if (!CorsairPerformProtocolHandshake) {
        std::cout << "could not locate the function" << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "Calling CUE SDK CorsairPerformProtocolHandshake..." << std::endl;
    CorsairProtocolDetails protocolDetails = CorsairPerformProtocolHandshake();
    std::cout << "SDK version is " << protocolDetails.sdkVersion << std::endl;
    if (protocolDetails.serverVersion != NULL) {
        std::cout << "Server version is " << protocolDetails.serverVersion << std::endl;
    }
    std::cout << "SDK protocol version is " << protocolDetails.sdkProtocolVersion << std::endl;
    std::cout << "Server protocol version is " << protocolDetails.serverProtocolVersion << std::endl;
    if (protocolDetails.breakingChanges) {
        std::cout << "Breaking changfes occured" << std::endl;
    }

    return 0;
}