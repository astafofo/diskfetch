# diskfetch

A read-only Windows utility that lists mounted drives, volume labels, filesystem types, and capacity information.

## Features

- Drive type and filesystem information
- Total, used, and available capacity in readable units
- Uses Windows drive-information APIs without changing storage

## Requirements

Windows 10 or newer, a C++17 compiler, and CMake 3.16 or newer.

## Installation

```powershell
cmake -S . -B build
cmake --build build --config Release
```

## Usage

```powershell
.\build\Release\diskfetch.exe
.\build\Release\diskfetch.exe --help
```

Some drive details may be unavailable when Windows denies access.

## Migration note

This replaces the previous `red` project with a read-only Windows drive information utility. Existing commits remain in history; previous releases, if any, are unchanged.

## Author

Astafofo — [GitHub](https://github.com/astafofo) · [Website](https://astafofo-site.vercel.app)
