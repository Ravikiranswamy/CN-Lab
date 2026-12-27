#include <iostream>
#include <string>
using namespace std;

string divide(string a, string b) {
    int n = a.length();
    int m = b.length();

    for (int i = 0; i <= n - m; i++) {
        if (a[i] == '1') {
            for (int j = 0; j < m; j++) {
                if (b[j] == '1') {
                    a[i + j] = (a[i + j] == '1') ? '0' : '1';
                }
            }
        }
    }

    return a.substr(n - m + 1);
}

int main() {
    string key, data, temp, encoded, r;

    cout << "Enter binary key: ";
    cin >> key;

    cout << "Enter binary data: ";
    cin >> data;

    temp = data;

    // Append zeros
    for (int i = 0; i < key.length() - 1; i++)
        temp += '0';

    // Calculate CRC remainder
    r = divide(temp, key);

    encoded = data + r;

    cout << "Encoded data: " << encoded << endl;

    cout << "Enter binary encoded data: ";
    cin >> temp;

    // Check received data
    r = divide(temp, key);

    if (r == string(key.length() - 1, '0'))
        cout << "Data is error free";
    else
        cout << "Error in the data";

    return 0;
}
