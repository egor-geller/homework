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
