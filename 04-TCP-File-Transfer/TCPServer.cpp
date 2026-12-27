#include <iostream>
#include <fstream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
using namespace std;

int main() {
    int s, c;
    char fname[100] = {0};
    char buffer[1024];

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(3300);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr*)&addr, sizeof(addr));

    listen(s, 5);

    cout << "Server ready for connection\n";

    c = accept(s, NULL, NULL);

    cout << "Client connected\n";

    recv(c, fname, sizeof(fname) - 1, 0);

    ifstream file(fname);

    if (!file) {
        send(c, "File not found\n", 15, 0);
    }
    else {
        while (file.getline(buffer, sizeof(buffer))) {
            send(c, buffer, strlen(buffer), 0);
            send(c, "\n", 1, 0);
        }
    }

    file.close();
    close(c);
    close(s);

    return 0;
}
