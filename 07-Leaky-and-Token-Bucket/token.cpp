#include <iostream>
using namespace std;

int main() {
    int capacity, rate, n, packet[100];
    int tokens;

    cout << "Enter bucket capacity: ";
    cin >> capacity;

    cout << "Enter token generation rate: ";
    cin >> rate;

    cout << "Enter number of packets: ";
    cin >> n;

    cout << "Enter packet sizes:\n";

    for (int i = 0; i < n; i++)
        cin >> packet[i];

    tokens = capacity;

    for (int i = 0; i < n; i++) {
        cout << "\nPacket size: " << packet[i];

        if (packet[i] <= tokens) {
            tokens -= packet[i];
            cout << "\nPacket accepted";
        }
        else {
            cout << "\nPacket dropped";
        }

        cout << "\nRemaining tokens: " << tokens;

        tokens += rate;

        if (tokens > capacity)
            tokens = capacity;
    }

    return 0;
}
