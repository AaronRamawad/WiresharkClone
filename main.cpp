#include <pcap/pcap.h>
#include <iostream>



int main() {
    std::cout << "Welcome to Wireshark Copy" << std::endl;


    pcap_if_t* alldevsp;
    char errbuf[PCAP_ERRBUF_SIZE];

    if (pcap_findalldevs(&alldevsp, errbuf) == -1) {
        std::cout << errbuf << std::endl;
        return 1;
    }

    std::cout << "List of Interfaces: " << std::endl;
    for (pcap_if_t* d = alldevsp; d->next != nullptr; d = d->next) {
        std::cout << d->name << '\n';
    }

    pcap_freealldevs(alldevsp);

    return 0;
}