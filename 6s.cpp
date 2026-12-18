#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
using namespace std;

int main()
{
    int server = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in saddr = {AF_INET, htons(8080), INADDR_ANY};

    bind(server, (sockaddr*)&saddr, sizeof(saddr));

    cout << "Waiting for client..." << endl;

    sockaddr_in caddr;
    socklen_t len = sizeof(caddr);
    char buf[1024];

    recvfrom(server, buf, sizeof(buf), 0, (sockaddr*)&caddr, &len);

    cout << "Client connected! Type messages below:" << endl;

    while (true)
    {
        string msg;
        getline(cin, msg);
        sendto(server, msg.c_str(), msg.length(), 0, (sockaddr*)&caddr, len);
    }

    close(server);
    return 0;
}
