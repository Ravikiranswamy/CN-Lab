#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    int n, queueSize, minThreshold, maxThreshold;
    int queue = 0;

    srand(time(0));

    cout << "Enter number of packets: ";
    cin >> n;

    cout << "Enter queue size: ";
    cin >> queueSize;

    cout << "Enter minimum threshold: ";
    cin >> minThreshold;

    cout << "Enter maximum threshold: ";
    cin >> maxThreshold;

    for (int i = 1; i <= n; i++) {

        cout << "\nPacket " << i << ": ";

        if (queue < minThreshold) {
            queue++;
            cout << "Accepted";
        }
        else if (queue >= maxThreshold) {
            cout << "Dropped";
        }
        else {
            int random = rand() % 100;

            if (random < 50) {
                cout << "Dropped";
            }
            else {
                queue++;
                cout << "Accepted";
            }
        }

        cout << "\nQueue size: " << queue;

        if (queue > 0)
            queue--;
    }

    return 0;
}
