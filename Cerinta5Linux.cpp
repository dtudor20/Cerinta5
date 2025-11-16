#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cmath>
using namespace std;

// functie care verifica daca un numar e prim
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0) return false;
    int r = sqrt(n);
    for (int i = 3; i <= r; i += 2)
        if (n % i == 0) return false;
    return true;
}

int main() {
    const int PROCS = 10;
    const int CHUNK = 1000;

    // pipe-uri: parinte->copil si copil->parinte
    int p2c[PROCS][2];
    int c2p[PROCS][2];
    pid_t pid[PROCS];

    // creare procese si pipe-uri
    for (int i = 0; i < PROCS; i++) {
        pipe(p2c[i]);
        pipe(c2p[i]);

        pid[i] = fork();

        // proces copil
        if (pid[i] == 0) {
            close(p2c[i][1]);
            close(c2p[i][0]);

            int interval[2];
            read(p2c[i][0], interval, sizeof(interval));

            int start = interval[0];
            int end   = interval[1];

            for (int n = start; n <= end; n++)
                if (isPrime(n))
                    write(c2p[i][1], &n, sizeof(n));

            close(p2c[i][0]);
            close(c2p[i][1]);
            return 0;
        }

        // proces parinte
        close(p2c[i][0]);
        close(c2p[i][1]);
    }

    // trimiterea intervalelor la copii
    for (int i = 0; i < PROCS; i++) {
        int start = i * CHUNK + 1;
        int end   = (i + 1) * CHUNK;
        int interval[2] = {start, end};
        write(p2c[i][1], interval, sizeof(interval));
        close(p2c[i][1]);
    }

    // citirea rezultatelor de la copii
    cout << "Prime numbers:\n";
    for (int i = 0; i < PROCS; i++) {
        int num;
        while (read(c2p[i][0], &num, sizeof(num)) > 0)
            cout << num << " ";
        close(c2p[i][0]);
    }

    cout << "\n";

    // asteptarea copiilor
    for (int i = 0; i < PROCS; i++)
        wait(NULL);

    return 0;
}
