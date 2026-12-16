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







Now i need to figure out how to read the packets



I read that i have to first create a packet capture handle using the chosen interface.

Then edit that handle to the settings i want it. I did immediate mode

After i have to activate the handle to start receiving the packets



Now the problem i need to figure out is how to read the packets from the handle now



(NOTE: I ENDED UP NOT SAVING THE NOTES FROM BEFORE SO I HAVE TO TRY RETYPE THEM)



To read the packets from the handle i need to use structures to read the bytes properly instead of hardcoding it and having bugs in the future if a frame is abnormal.



The structures that i use are from <netinet/if\_ether.h> and <netinet/ip.h>.

To use the structures properly i have to reinterpret\_cast them so the compiler doesn't change anything but treats the pointer as either a ether\_header, ether\_addr, or ip.





