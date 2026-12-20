#include <sys/types.h>
#include <sys/socket.h>
#include <cstring>
#include <stdio.h> //formatted output
#include <stdlib.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>

using namespace std;
//lowk js trying to learn

int getaddrinfo(const char *node, //(i.e., web address or IP address)
                const char *service, //HTTP or port number
                const struct addrinfo *hints, // addrinfo that you have filled out
                struct addrinfo **res //linked list of results that it will give us
                );

int socket(int domain, int type, int protocol);
//which socket do you want? (IPv4 or IPv6)
//do you want a SOCKET_STREAM or SOCKET_DGRAM?
//do you want TCP or UDP?

// int bind(int sockfd, struct sockaddr *my_addr, int addrlen);
//once you have a socket, you will want to bind it onto a port in your local machine.
//this is used to match incoming packet to socket descriptor

//myaddr: your own port and IP address
//addrlen: length of your IP address in bytes

int main(int argc, char *argv[]){
    int status;
    struct addrinfo hints;
    char ipstr[INET6_ADDRSTRLEN];
    /*
    this helps filter the socket addresses  returned by the fnc
    - for example, we can specify that the address info FAMILY should always be AF_INET
    - the socket we request could be SOCK_STREAM or something
    */
    struct addrinfo *servinfo, *p, *ports; // we will make this be head of linked list

    memset(&hints, 0, sizeof hints);
    //empty out the struct of hints

    hints.ai_family = AF_UNSPEC; // return all IP addresses
    hints.ai_socktype = SOCK_STREAM; // we want TCP stream sockets
    hints.ai_flags = AI_PASSIVE; 
    /*
    we want to assign the address of my local host into the socket structures
    - then, we don't have to hardcode it
    - when we pass in getaddrinfo NULL, it puts in our host to sin_addr
    -> or, you can put like an actual address to getaddrinfo, and then AI_PASSIVE will be ignored

    - to build a client we will want to put ai_flags as 0, and then use service as 80 (HTTP)

    gives us what parameters we need to pass into socket() and connect()
    */

    if ((status = getaddrinfo(argv[1], "443", &hints, &servinfo)) != 0){
        fprintf(stderr, "get address info error: %s\n", gai_strerror(status));
        return 2;
    }

    getaddrinfo(NULL, "8001", &hints, &ports); //puts our address info into our port


    for(p = servinfo; p != NULL; p = p -> ai_next){
        //loop thru linkedlist

        void *addr;
        char *ipver;

        struct sockaddr_in *ipv4;
        struct sockaddr_in6 *ipv6;

        if(p->ai_family == AF_INET){ //implies IPv4
            ipv4 = (struct sockaddr_in *)p->ai_addr; //use this to actually parse the information (sockaddr_in), usually it's just a sockaddr which is bad
            //ai_addr stores the sockaddr
            addr = &(ipv4->sin_addr);
            ipver = "IPv4";
        }
        else{
            ipv6 = (struct sockaddr_in6 *)p->ai_addr;
            addr = &(ipv6->sin6_addr);
            ipver = "IPv6";
        }

        inet_ntop(p->ai_family, addr, ipstr, sizeof ipstr);
        printf("  %s: %s\n", ipver, ipstr);
        int sock = socket(
            p->ai_family, 
            p->ai_socktype, 
            p->ai_protocol
        );
        printf(". %d\n", sock);

        bind(sock, ports->ai_addr, ports->ai_addrlen);
    }

    /*
    each addrinfo has a sockaddr we can use later
    */


    freeaddrinfo(servinfo); // free linked list

    return 0;
}
