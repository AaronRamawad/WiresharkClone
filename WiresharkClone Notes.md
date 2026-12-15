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

