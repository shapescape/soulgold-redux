# MSYS2

SoulGold Redux supports a native Windows build using its host-tool portability
fixes and linker response files. See [local development](../../../LOCAL_DEVELOPMENT.md)
for the tested portable setup and PowerShell launcher.

ARM GCC must be installed in a path without spaces. The verified setup uses
xPack ARM GCC 13.2.1 and libpng 1.6.48 and produces a ROM identical to the recorded
Linux baseline. WSL2 remains an alternative; this native route does not require
a Windows restart.
