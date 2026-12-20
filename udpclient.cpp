#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>

#include <iostream>
#include <netinet/in.h>
#include <pthread.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
    struct in_addr localInterface;
    struct sockaddr_in groupSock;
    int sd;
    char databuf[1024] = "sexo";

    // Create a datagram socket on which to send.
    sd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sd < 0) {
        perror("opening datagram socket");
        exit(1);
    }

    //Initialize the group sockaddr structure with a group address of 225.1.1.1 and port 5555.

   memset((char *) &groupSock, 0, sizeof(groupSock));
    groupSock.sin_family = AF_INET;
    groupSock.sin_addr.s_addr = inet_addr("225.1.1.1");
    groupSock.sin_port = htons(3000);

    // Disable loopback so you do not receive your own datagrams.
    /*{
        char loopch = 0;

        if (setsockopt(sd, IPPROTO_IP, IP_MULTICAST_LOOP, (char *) &loopch, sizeof(loopch)) < 0) {
            perror("setting IP_MULTICAST_LOOP:");
            close(sd);
            exit(1);
        }
    }*/

    // Send a message to the multicast group specified by the groupSock sockaddr structure.
    if (sendto(sd, databuf, sizeof(databuf) , 0, (struct sockaddr *) &groupSock, sizeof(groupSock)) < 0) {
        perror("sending datagram message");
    }else{
        std::cout<<"enviado"<<std::endl;
    }

    char buffer[10];
    sockaddr_in client_addr;
    socklen_t len = sizeof(client_addr);
    int udpSockFd = sd;
    if(recvfrom(udpSockFd, buffer, sizeof(buffer),0, (struct sockaddr *)&client_addr,&len)<1)
        perror("error");
    std::cout<<inet_ntoa(client_addr.sin_addr)<<std::endl;
    return 0;
}
