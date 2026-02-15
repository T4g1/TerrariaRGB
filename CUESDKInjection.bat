C:\msys64\mingw32\bin\g++.exe -I"C:\Users\T4g1\Documents\Outils\OpenRGB\include" -c -o log.o log.cpp
C:\msys64\mingw32\bin\g++.exe -I"C:\Users\T4g1\Documents\Outils\OpenRGB\include" -c -o mapper.o mapper.cpp
C:\msys64\mingw32\bin\g++.exe -I"C:\Users\T4g1\Documents\Outils\OpenRGB\include" -c -o OpenRGB.o OpenRGB.cpp
C:\msys64\mingw32\bin\g++.exe -I"C:\Users\T4g1\Documents\Outils\OpenRGB\include" -c -o CUESDKInjection.o CUESDKInjection.cpp -D CUESDK_EXPORTS
C:\msys64\mingw32\bin\g++.exe -L"C:\msys64\mingw32\lib" -L"C:\Users\T4g1\Documents\Outils\OpenRGB\build" -o CUESDK_2015.dll CUESDKInjection.o log.o mapper.o OpenRGB.o -lorgbsdk -lws2_32 -s -shared -mwindows
move CUESDK_2015.dll "C:\Program Files (x86)\Steam\steamapps\common\Terraria"