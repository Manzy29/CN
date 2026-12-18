#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main()
{
    int s, n;
    char filename[100], buffer[1000];

    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) return 1;

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&server, sizeof(server)) < 0)
        return 1;

    cout << "Enter file name: ";
    cin >> filename;

    send(s, filename, strlen(filename) + 1, 0);

    cout << "\nFile contents:\n";

    while ((n = recv(s, buffer, sizeof(buffer), 0)) > 0)
        cout.write(buffer, n);

    close(s);
    return 0;
}
