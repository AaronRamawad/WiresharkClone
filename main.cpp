#include <pcap/pcap.h>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ether.h>
#include <iostream>

void packetParser(u_char *user, const struct pcap_pkthdr *h, const u_char *bytes) {
    if (user != nullptr) {
        std::cout << "Making use of the user field" << std::endl;
    }
    
    //Checks to see if we have enough bytes for a header
    if (h->caplen < sizeof(ether_header)) return;
    
    const ether_header* eth = reinterpret_cast<const ether_header*>(bytes);
    const ether_addr* dhost = reinterpret_cast<const ether_addr*>(eth->ether_dhost);
    const ether_addr* shost = reinterpret_cast<const ether_addr*>(eth->ether_shost);

    std::cout << "DHost: " << ether_ntoa(dhost);
    std::cout << " | SHost: " << ether_ntoa(shost);
    //ntohs converts 16 bit integers from network byte order(big-endian) to host byte horder(little-endian)
    std::cout << " | Ether Type: " << ntohs(eth->ether_type) << '\n';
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
    for (pcap_if_t* d = alldevsp; d->next != nullptr; d = d->next) {
        std::cout << listCounter++ << ": " << d->name << '\n';
    }
    std::cout << std::endl;

    //write a input systemt to get the specific interface
    int pickedInterfaceIndex;

    std::cout << "Pick a interface [1 - " << listCounter - 1 << "] you want to listen into: ";
    std::cin >> pickedInterfaceIndex;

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