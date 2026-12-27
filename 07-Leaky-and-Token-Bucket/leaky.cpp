#include <iostream>
using namespace std;

int main() {
    int capacity, rate, n, packet[100];
    int bucket = 0;

    cout << "Enter bucket capacity: ";
    cin >> capacity;

    cout << "Enter output rate: ";
    cin >> rate;

    cout << "Enter number of packets: ";
    cin >> n;

    cout << "Enter packet sizes:\n";

    for (int i = 0; i < n; i++)
        cin >> packet[i];

    for (int i = 0; i < n; i++) {
        cout << "\nPacket size: " << packet[i];

        if (bucket + packet[i] <= capacity) {
            bucket += packet[i];
            cout << "\nAccepted";
        }
        else {
            cout << "\nDropped";
        }

        int sent = (bucket < rate) ? bucket : rate;

        bucket -= sent;

        cout << "\nSent: " << sent;
        cout << "\nRemaining: " << bucket << endl;
    }

    return 0;
}
