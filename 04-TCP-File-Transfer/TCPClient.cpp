#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int s, n;
    char fname[100];
    char buffer[1024];

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(3300);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (struct sockaddr*)&addr, sizeof(addr));

    cout << "Enter the filename: ";
    cin >> fname;

    send(s, fname, strlen(fname), 0);

    cout << "\nFile contents:\n";

    while ((n = recv(s, buffer, sizeof(buffer), 0)) > 0) {
        cout.write(buffer, n);
    }

    close(s);

    return 0;
}
