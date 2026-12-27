#include <pcap/pcap.h>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <iomanip>
#include <netinet/ether.h>
#include <ctime>
#include <iostream>

void ipv4Parser(const u_char *bytes) {
    const ip* packet = reinterpret_cast<const ip*>(bytes);

    std::cout << " | LEN: " << ntohs(packet->ip_len);
    
    char src[16];
    inet_ntop(AF_INET, &packet->ip_src, src, sizeof(src));
    char dst[16];
    inet_ntop(AF_INET, &packet->ip_dst, dst, sizeof(dst));
    std::cout << " | " << src << " -> " << dst;

    std::cout << " | TTL: " << +packet->ip_ttl;


    int packetProtocol = +packet->ip_p;
    std::cout << " | Protocol: ";

    switch (packetProtocol) {
        case 1:
            std::cout << "ICMP";
            break;
        case 6:
            std::cout << "TCP";
            break;
        case 17:
            std::cout << "UDP";
            break;
        default:
            std::cout << packetProtocol;
            break;
    }
}

void packetParser(u_char *user, const struct pcap_pkthdr *h, const u_char *bytes) {
    if (user != nullptr) {
        std::cout << "Making use of the user field" << std::endl;
    }
    
    //Checks to see if we have enough bytes for a header
    if (h->caplen < sizeof(ether_header)) return;

    time_t packetTime = h->ts.tv_sec;
    tm* local = localtime(&packetTime);

    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", local);
    
    std::cout << buf << '.' << std::setw(6) << std::setfill('0') << h->ts.tv_usec;

    const ether_header* eth = reinterpret_cast<const ether_header*>(bytes);
    const ether_addr* dhost = reinterpret_cast<const ether_addr*>(eth->ether_dhost);
    const ether_addr* shost = reinterpret_cast<const ether_addr*>(eth->ether_shost);

    std::cout << " | DHost: " << ether_ntoa(dhost);
    std::cout << " | SHost: " << ether_ntoa(shost);
    std::cout << " | EtherType: ";
    //ntohs converts 16 bit integers from network byte order(big-endian) to host byte horder(little-endian)    
    int etherType = ntohs(eth->ether_type);

    switch (etherType) {
        case 2048:
            std::cout << "IPv4";
            ipv4Parser(bytes + sizeof(ether_header)); //or I couldve used &bytes[14]
            break;
        case 2054:
            std::cout << "ARP";
            break;
    }

    std::cout << std::endl;
}


int main() {
    std::cout << "Welcome to Wireshark Copy\n" << std::endl;

    pcap_if_t* alldevsp;
    char errbuf[PCAP_ERRBUF_SIZE];

    if (pcap_findalldevs(&alldevsp, errbuf) == -1) {
        std::cout << errbuf << std::endl;
        return 1;
    }

    std::cout << "List of Interfaces: " << std::endl;
    int listCounter = 1;
    for (pcap_if_t* d = alldevsp; d != nullptr; d = d->next) {
        std::cout << listCounter++ << ": " << d->name << '\n';
    }
    std::cout << std::endl;

    //write a input systemt to get the specific interface
    int pickedInterfaceIndex;
    
    do {
        std::cout << "Pick a interface [1 - " << listCounter - 1 << "] you want to listen into: ";
        std::cin >> pickedInterfaceIndex;
    } while (pickedInterfaceIndex < 1 || pickedInterfaceIndex > listCounter - 1);
   
    
    pcap_if_t* pickedInterface = alldevsp;
    while (pickedInterfaceIndex - 1 != 0) {
        pickedInterface = pickedInterface->next;
        --pickedInterfaceIndex;
    }

    std::cout << "Chosen Interface: " <<  pickedInterface->name << std::endl;

    pcap_t* pchandle;
    if (pcap_create(pickedInterface->name, errbuf) == nullptr) {
        std::cout << errbuf << std::endl;
        return -1;
    }

    pchandle = pcap_create(pickedInterface->name, errbuf);
    std::cout << "Created PC Handle" << std::endl;

    //set pcap to immediate mode to have packets always delivered as soon as they arrive
    if (pcap_set_immediate_mode(pchandle, 1) == PCAP_ERROR_ACTIVATED) {
        std::cout << "ERROR: Immediate mode not activated" << std::endl;
    } else {
        std::cout << "Setting to immediate mode" << std::endl;
    }

    if (pcap_activate(pchandle) != 0) {
        std::cout << "PC Handle not activated" << std::endl;
    } else {
        std::cout << "PC Handle activated" << std::endl;
    }

    int dlt = 0;
    if (pcap_datalink(pchandle) != PCAP_ERROR_NOT_ACTIVATED) {
        dlt = pcap_datalink(pchandle);
        std::cout << "Data link-layer value: " << dlt <<
                "\nData link-layer name: " << pcap_datalink_val_to_name(dlt) << std::endl;
    }
    
    if (pcap_loop(pchandle, 0, packetParser, nullptr) != 0) {
        std::cout << "ERROR: Packet loop did not start" << std::endl;
    }

    pcap_close(pchandle);
    pcap_freealldevs(alldevsp);

    return 0;
}