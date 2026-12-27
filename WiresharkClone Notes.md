WiresharkClone Notes



**12/14/2026**

Started late on the notes but so far:

created the repo

List the interfaces of the computer

Implemented input to choose what interface to listen on



Current Problems I ran in on:



**12/15/2026**

Had to figure out how pcap\_findalldevs() uses the pointer, and then points it toward a list that contains all the devices



How to traverse the linked list (Use pointer->next)



Didn't know how to add user input to pick what interface to listen on. Just labeled the interfaces and edit a pointer to point towards the chosen interface



Figure out what the data link layer is by using pcap\_datalink(pchandle), and it has a value and the proper name by getting pcap\_datalink\_val\_to\_name(dlt).



Now i need to figure out how to read the packets



I read that i have to first create a packet capture handle using the chosen interface.

Then edit that handle to the settings i want it. I did immediate mode

After i have to activate the handle to start receiving the packets



Now the problem i need to figure out is how to read the packets from the handle now



(NOTE: I ENDED UP NOT SAVING THE NOTES FROM BEFORE SO I HAVE TO TRY RETYPE THEM)



To read the packets from the handle i need to use structures to read the bytes properly instead of hardcoding it and having bugs in the future if a frame is abnormal.



The structures that i use are from <netinet/if\_ether.h> and <netinet/ip.h>.

To use the structures properly i have to reinterpret\_cast them so the compiler doesn't change anything but treats the pointer as either a ether\_header, ether\_addr, or ip.



Then i ran into a issue of how to dispaly the mac addresses properly. Intially i was gonna use a for loop to go through all 6 pairs then parse it back together but even if that would only be O(6), i thought it would be slow so i change the approach.



Using the same reinterpret\_cast i converted the uint8\_t into a ether\_addr then using ether\_ntoa, it cleanly reformats the address to output it.



Used a switch case logic to cleanly seperate what algorithms to use depending on the etherType of the packet. EtherType field tells whether the payload is a ipv4, arp, ipv6, or etc.



To get the EtherType first i need to use ntohs() which converts 16 bit integers from network byte order (big-endian) to host byte order (little-endian)



Started to work on adding the time to output to which is when the packet arrives.

Had to figure out how to use the timeval structure to get the time. Apparently i have to take the attribute tv\_sec and convert that to local time, or a time standard using the library <ctime>



Then after converting it to local time, i had to use a 32 byte buffer and the function strftime to format the localtime into a appropriate string to print



But to add the nano seconds, i imported the library <iomanip> which gave met he abilty to manipulate the output. I used setw(6) to set the width to 6, and setfill('0') to make sure the nanoseconds is 6 width.



Now after figuring out how to read the ethernet header, i need to figure out how to read the ip headers.



To get to the ip headers i need to add a offset that skips over the mac addresses and ethertype field, the field is 14 bytes longs so i use bytes + sizeof(ether\_header). Equivalent to bytes + 14.



after figuring out how to apply the offset i then used another reinterpret\_cast to cast bytes into a ip structure to easily access the fields.



The destination and sources ip addresses were difficult to display. I had to <arpa/inet.h> to use the function inet\_ntop to convert the address into a proper format.



Just like what i did for etherType i did the same for packet len, but not for ttl and protocol because it works for 2 byte values, but ttl and protocol are only 1 byte so we can use them as is. But ip\_ttl and ip\_p are u\_char so we have to convert it into a int first so we can print it.



Task for the next day or next time you touch this project.

\-Add a promiscious mode to actual packet sniff.

**12/27/2026**

When i used claude to generate a README.md it also pointed out some limitations of the code. 

I fixed the interfaces list since previously it didnt show the last interface in the list. Cutting it short. 

Then I also validated the interface input so only a valid interface can be picked and there is no bug when type a number that is not in the list. 