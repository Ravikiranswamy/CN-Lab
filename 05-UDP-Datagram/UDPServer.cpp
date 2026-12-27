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

    sockaddr_in serverAddr, clientAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(3300);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    socklen_t len = sizeof(clientAddr);

    cout << "Server waiting for client..." << endl;

    // Receive client's request
    recvfrom(s, msg, sizeof(msg), 0,
             (struct sockaddr*)&clientAddr, &len);

    cout << "Client connected" << endl;

    while (1) {
        cout << "Enter message: ";
        cin.getline(msg, sizeof(msg));

        sendto(s, msg, strlen(msg) + 1, 0,
               (struct sockaddr*)&clientAddr, len);

        if (strcmp(msg, "exit") == 0)
            break;
    }

    close(s);
    return 0;
}
