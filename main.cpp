#include <pcap/pcap.h>
#include <iostream>
#include <typeinfo>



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

    std::cout << "Chosen Interface: " <<  pickedInterface->name;

    pcap_freealldevs(alldevsp);

    return 0;
}