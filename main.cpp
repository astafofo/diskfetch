#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

std::wstring driveType(UINT type) {
    switch (type) {
        case DRIVE_FIXED: return L"Fixed";
        case DRIVE_REMOVABLE: return L"Removable";
        case DRIVE_REMOTE: return L"Network";
        case DRIVE_CDROM: return L"Optical";
        case DRIVE_RAMDISK: return L"RAM disk";
        default: return L"Unknown";
    }
}

std::wstring humanSize(ULARGE_INTEGER value) {
    const wchar_t* units[] = {L"B", L"KiB", L"MiB", L"GiB", L"TiB"};
    double size = static_cast<double>(value.QuadPart);
    int unit = 0;
    while (size >= 1024.0 && unit < 4) {
        size /= 1024.0;
        ++unit;
    }
    std::wostringstream output;
    output << std::fixed << std::setprecision(2) << size << L' ' << units[unit];
    return output.str();
}

int main(int argc, char* argv[]) {
    if (argc > 1 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h")) {
        std::wcout << L"Usage: diskfetch [--help]\n"
                      L"Lists mounted Windows drives and read-only capacity information.\n";
        return 0;
    }
    if (argc > 1) {
        std::cerr << "diskfetch: unexpected argument\n";
        return 2;
    }
    const DWORD mask = GetLogicalDrives();
    if (mask == 0) {
        std::wcerr << L"diskfetch: unable to enumerate logical drives (error "
                   << GetLastError() << L")\n";
        return 1;
    }
    std::wcout << std::left << std::setw(8) << L"Drive" << std::setw(13) << L"Type"
               << std::setw(14) << L"Filesystem" << std::setw(22) << L"Label"
               << std::setw(15) << L"Total" << std::setw(15) << L"Used"
               << L"Available\n";
    for (int letter = 0; letter < 26; ++letter) {
        if (!(mask & (1u << letter))) continue;
        wchar_t root[] = {static_cast<wchar_t>(L'A' + letter), L':', L'\\', L'\0'};
        wchar_t label[MAX_PATH] = L"";
        wchar_t filesystem[MAX_PATH] = L"";
        DWORD serial = 0, maxComponent = 0, flags = 0;
        const bool volumeOk = GetVolumeInformationW(root, label, MAX_PATH, &serial,
                                                     &maxComponent, &flags, filesystem, MAX_PATH) != 0;
        ULARGE_INTEGER available{}, total{}, totalFree{};
        const bool spaceOk = GetDiskFreeSpaceExW(root, &available, &total, &totalFree) != 0;
        std::wcout << std::left << std::setw(8) << root
                   << std::setw(13) << driveType(GetDriveTypeW(root))
                   << std::setw(14) << (volumeOk ? filesystem : L"-")
                   << std::setw(22) << (volumeOk && label[0] ? label : L"-");
        if (spaceOk) {
            ULARGE_INTEGER usedSpace{};
            usedSpace.QuadPart = total.QuadPart - totalFree.QuadPart;
            std::wcout << std::setw(15) << humanSize(total)
                       << std::setw(15) << humanSize(usedSpace)
                       << humanSize(available) << L'\n';
        } else {
            std::wcout << L"Capacity unavailable\n";
        }
    }
    return 0;
}
