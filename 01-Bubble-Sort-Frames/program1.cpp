#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Frame {
    int seqNo;
    string data;
};

int main() {
    Frame f[100], temp;
    string message;
    int size, n = 0;

    cout << "Enter the message: ";
    getline(cin, message);

    cout << "Enter frame size: ";
    cin >> size;

    // Divide message into frames
    for (int i = 0; i < message.length(); i += size) {
        f[n].seqNo = n;
        f[n].data = message.substr(i, size);
        n++;
    }

    // Shuffle frames randomly
    srand(time(0));
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        temp = f[i];
        f[i] = f[j];
        f[j] = temp;
    }

    cout << "\nFrames before sorting:\n";
    for (int i = 0; i < n; i++) {
        cout << f[i].seqNo << " : " << f[i].data << endl;
    }

    // Bubble Sort
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (f[j].seqNo > f[j + 1].seqNo) {
                temp = f[j];
                f[j] = f[j + 1];
                f[j + 1] = temp;
            }
        }
    }

    cout << "\nFrames after sorting:\n";
    for (int i = 0; i < n; i++) {
        cout << f[i].seqNo << " : " << f[i].data << endl;
    }

    // Reconstruct original message
    cout << "\nOriginal message: ";
    for (int i = 0; i < n; i++) {
        cout << f[i].data;
    }

    cout << endl;
    return 0;
}
