# 🧩 C# + Native C++ Interop via .NET 8 NativeAOT

This project demonstrates how to call a **C# method** directly from a **native C++ program** using **.NET 8 NativeAOT**.  
No `/clr`, no COM, no runtime hosting — just pure native DLL export.

---

## 📁 Folder Structure

MyInterop/
├─ Lattice/ # C# .NET 8 class library
│ ├─ Lattice.cs
│ └─ Lattice.csproj
├─ main.cpp # Native C++ program
├─ main.exe # Built executable
├─ Lattice.dll # Published native DLL
└─ .vscode/ # Optional VS Code build configs


---

## ⚙️ Step 1: Create and Build the C# Library

### 1. Create the C# project
```bash
dotnet new classlib -n Lattice
cd Lattice

Edit Lattice class and mark the method 
CalculateLatticePathsDP as [UnmanagedCallersOnly(EntryPoint = "Add")]

Edit Lattice.csproj and add
1. <PublishAot>true</PublishAot>
2. <RuntimeIdentifier>win-x86</RuntimeIdentifier>
3. <SelfContained>true</SelfContained>
4. <InvariantGlobalization>true</InvariantGlobalization>
```

### 2. Publish as NativeAOT for 32-bit
```bash
dotnet publish -c Release -r win-x86 --self-contained true -p:PublishAot=true
```
The native DLL will be create at:
`MyLib\bin\Release\net8.0\<runtime>\publish\Lattice.dll`

### 3. Build the Native C++ App and load the `Lattice.dll`
```bash
#include <iostream>
#include <Windows.h>
#include <cstdlib> // for std::atoi

typedef int (*AddFunc)(int, int);

int main(int argc, char* argv[])
{
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <num1> <num2>\n";
        return 1;
    }

    int a = std::atoi(argv[1]);
    int b = std::atoi(argv[2]);

    if (a <= 0 || b <= 0) {
        std::cerr << "Both arguments must be positive integers.\n";
        return 1;
    }

    HMODULE lib = LoadLibraryA("Lattice.dll");
    if (!lib) {
        std::cerr << "Failed to load Lattice.dll (error " << GetLastError() << ")\n";
        return 1;
    }

    auto Add = (AddFunc)GetProcAddress(lib, "Add");
    if (!Add) {
        std::cerr << "Failed to find Add export (error " << GetLastError() << ")\n";
        FreeLibrary(lib);
        return 1;
    }

    int result = Add(a, b);
    std::cout << "Result from .NET: " << result << std::endl;

    FreeLibrary(lib);
    return 0;
}
```

### 4. Build with CMD or PowerShell
Build with MinGW (VS Code or PowerShell):
```
g++ main.cpp -o main.exe -m32
```
Build with MSVC
```
cl main.cpp /Fe:main.exe
```

### 5. Run
Make sure main.exe and Lattice.dll are in the same folder:
```
MyInterop/
 ├─ main.exe
 ├─ Lattice.dll
```
#### Example on how to run
``` 
main.exe 20 20 
```
### 6.Troubleshooting

| Error                                  | Cause                  | Fix                                                                                                                  |
| -------------------------------------- | ---------------------- | -------------------------------------------------------------------------------------------------------------------- |
| `Failed to load MyLib.dll (error 126)` | DLL not found          | Copy it next to the .exe                                                                                             |
| `Failed to load MyLib.dll (error 193)` | 32/64-bit mismatch     | Rebuild both sides with matching architecture                                                                        |
| No `Compiling AOT...` message          | Not building NativeAOT | Add `<PublishAot>true</PublishAot>` to `.csproj` or install NativeAOT workload (`dotnet workload install nativeaot`) |
