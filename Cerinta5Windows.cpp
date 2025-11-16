#include <windows.h>
#include <iostream>
#include <vector>

bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0) return false;
    return true;
}

int main() {
    const int INTERVAL = 1000;
    HANDLE hRead[10], hWrite[10];

    SECURITY_ATTRIBUTES sa = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };

    for (int i = 0; i < 10; ++i) {
        CreatePipe(&hRead[i], &hWrite[i], &sa, 0);

        STARTUPINFO si = { sizeof(STARTUPINFO) };
        PROCESS_INFORMATION pi;

    // Citirea rezultatelor din pipe
    for (int i = 0; i < 10; ++i) {
        int num;
        DWORD bytesRead;
        while (ReadFile(hRead[i], &num, sizeof(num), &bytesRead, NULL) && bytesRead > 0) {
            std::cout << num << " ";
        }
        CloseHandle(hRead[i]);
        CloseHandle(hWrite[i]);
    }

    std::cout << std::endl;
    return 0;
}
