#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main()
{
    int client = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in saddr = {AF_INET, htons(8080), inet_addr("127.0.0.1")};

    sendto(client, "HI", 2, 0, (sockaddr*)&saddr, sizeof(saddr));

    cout << "Waiting for server messages..." << endl;

    char buf[1024];
    while (true)
    {
        int bytes = recvfrom(client, buf, sizeof(buf)-1, 0, NULL, NULL);
        if (bytes <= 0) break;

        buf[bytes] = '\0';
        cout << "Server says: " << buf << endl;
    }

    close(client);
    return 0;
}
