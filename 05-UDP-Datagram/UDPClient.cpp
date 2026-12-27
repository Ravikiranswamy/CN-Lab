#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int s;
    char msg[1024];

    s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(3300);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send request to server
    sendto(s, "Hello", 6, 0,
           (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Client waiting for messages..." << endl;

    while (1) {
        int n = recvfrom(s, msg, sizeof(msg) - 1, 0, NULL, NULL);
        msg[n] = '\0';

        cout << "Server: " << msg << endl;

        if (strcmp(msg, "exit") == 0)
            break;
    }

    close(s);
    return 0;
}
