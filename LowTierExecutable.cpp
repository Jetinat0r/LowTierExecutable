#include <iostream>
#include <Windows.h>
#include <string>

#ifdef UNICODE
int wmain(int argc, wchar_t* argv[])
#else
int main(int argc, char* argv[])
#endif
{
    //Setup murderer vars
#ifdef UNICODE
    STARTUPINFOW _murdererStartupInfo;
#else
    STARTUPINFOA _murdererStartupInfo;
#endif
    PROCESS_INFORMATION _murdererProcessInfo;

    //Initialize murderer memory
    ZeroMemory(&_murdererStartupInfo, sizeof(_murdererStartupInfo));
    _murdererStartupInfo.cb = sizeof(_murdererStartupInfo);
    ZeroMemory(&_murdererProcessInfo, sizeof(_murdererProcessInfo));

#ifdef UNICODE
    std::wstring _victimPath = std::wstring(argv[0]);
    std::wstring _murdererArgs = L"cmd.exe /k \"echo Executable " + _victimPath + L", you should kill yourself & timeout /NOBREAK /T 4 > nul & echo NOW! & del /Q /F \"" + _victimPath + L"\" & timeout /NOBREAK /T 2 > nul & exit\"";
#else
    std::string _victimPath = std::string(argv[0]);
    std::string _murdererArgs = "cmd.exe /k \"echo Executable " + _victimPath + ", you should kill yourself & timeout /NOBREAK /T 4 > nul & echo NOW! & del /Q /F \"" + _victimPath + "\" & timeout /NOBREAK /T 2 > nul & exit\"";
#endif

    //VS complains that we're leaking the memory of STARTUPINFOA and PROCESS_INFORMATION,
    //  but that's actually what we want; the program has to be complete before it can be deleted

    //TODO: Make a proper copy of the string so it's ok to use in the Wide version
#ifdef UNICODE
    if (!CreateProcessW(
        L"C:\\WINDOWS\\system32\\cmd.exe",
        const_cast<LPWSTR>(_murdererArgs.c_str()),
#else
    if (!CreateProcessA(
        "C:\\WINDOWS\\system32\\cmd.exe",
        const_cast<LPSTR>(_murdererArgs.c_str()),
#endif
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
#ifdef UNICODE
        std::wcout << L"Failed to launch murderer" << std::endl;
#else
        std::cout << "Failed to launch murderer." << std::endl;
#endif
    }

    return 0;
}
