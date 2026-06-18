#include <iostream>
#include <Windows.h>
#include <string>

int main(int argc, char* argv[])
{
    //Setup murderer vars
    STARTUPINFOA _murdererStartupInfo;
    PROCESS_INFORMATION _murdererProcessInfo;

    //Initialize murderer memory
    ZeroMemory(&_murdererStartupInfo, sizeof(_murdererStartupInfo));
    _murdererStartupInfo.cb = sizeof(_murdererStartupInfo);
    ZeroMemory(&_murdererProcessInfo, sizeof(_murdererProcessInfo));

    std::string _murdererArgs = "cmd.exe /k \"echo Executable " + std::string(argv[0]) + ", you should kill yourself & timeout /NOBREAK /T 4 > nul & echo NOW! & del /Q /F " + std::string(argv[0]) + " & timeout /NOBREAK /T 2 > nul & exit\"";

    //VS complains that we're leaking the memory of STARTUPINFOA and PROCESS_INFORMATION,
    //  but that's actually what we want; the program has to be complete before it can be deleted
    if (!CreateProcessA(
        "C:\\WINDOWS\\system32\\cmd.exe",
        const_cast<LPSTR>(_murdererArgs.c_str()),
        NULL,
        NULL,
        FALSE,
        CREATE_NEW_CONSOLE,
        NULL,
        NULL,
        &_murdererStartupInfo,
        &_murdererProcessInfo
    ))
    {
        std::cout << "Mission Failed :(" << std::endl;
    }

    return 0;
}
