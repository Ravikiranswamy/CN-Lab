#include <iostream>
using namespace std;

int power(int base, int exp, int n) {
    int result = 1;

    for (int i = 0; i < exp; i++)
        result = (result * base) % n;

    return result;
}

int main() {
    int p = 3, q = 11;
    int n = p * q;
    int phi = (p - 1) * (q - 1);

    int e = 3;
    int d = 7;

    int message, encrypted, decrypted;

    cout << "Enter a number (0 to 32): ";
    cin >> message;

    encrypted = power(message, e, n);

    cout << "Encrypted data: " << encrypted << endl;

    decrypted = power(encrypted, d, n);

    cout << "Decrypted data: " << decrypted << endl;

    return 0;
}
