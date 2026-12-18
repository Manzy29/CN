#include <iostream>
#include <fstream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main()
{
    int s, c, n;
    char filename[100], buffer[1000];

    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) return 1;

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(s, (sockaddr*)&server, sizeof(server)) < 0)
        return 1;

    listen(s, 5);
    cout << "Waiting for client..." << endl;

    c = accept(s, NULL, NULL);
    if (c < 0) return 1;

    n = recv(c, filename, sizeof(filename) - 1, 0);
    if (n <= 0) return 1;

    filename[n] = '\0';
    ifstream file(filename);

    if (!file)
        send(c, "File not found\n", 15, 0);
    else
    {
        while (file.getline(buffer, sizeof(buffer)))
        {
            strcat(buffer, "\n");
            send(c, buffer, strlen(buffer), 0);
        }
    }

    shutdown(c, SHUT_WR);
    close(c);
    close(s);
    return 0;
}
