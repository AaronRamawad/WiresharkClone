# WiresharkClone

A small command-line packet sniffer written in C++ with [libpcap](https://www.tcpdump.org/). It lists your network interfaces, captures live traffic on the one you pick, and prints a one-line summary of each Ethernet frame.

This is an early-stage learning project, not a replacement for Wireshark.

## Features

- Lists the available network interfaces and lets you choose one
- Captures packets live in immediate mode, so they are delivered as they arrive
- Shows the interface's data link type
- Prints each packet's local timestamp (to the microsecond), destination MAC, source MAC and EtherType
- Names the IPv4, ARP and IPv6 EtherTypes (others are left blank)

## Requirements

- Linux
- A C++ compiler (`g++`)
- libpcap development headers

On Debian or Ubuntu:

```bash
sudo apt install g++ libpcap-dev
```

## Build

```bash
git clone https://github.com/AaronRamawad/WiresharkClone.git
cd WiresharkClone
bash compile.sh
```

## Run

Capturing packets usually requires elevated privileges:

```bash
sudo ./main
```

Enter the number of an interface when prompted, and press `Ctrl+C` to stop.

Example output (illustrative):

```
2026-12-27 14:03:21.004512 | DHost: ff:ff:ff:ff:ff:ff | SHost: 0:1a:2b:3c:4d:5e | EtherType: ARP
```

## Project structure

| File | Purpose |
|---|---|
| `main.cpp` | Interface selection, capture setup and packet parsing |
| `compile.sh` | Build command |
| `WiresharkClone Notes.md` | Development notes |

## Known limitations

- The last interface in the system's list is not shown.
- Interface input is not validated, so enter only a listed number.
- Frames are always parsed as Ethernet, so output is wrong on interfaces with other link types.
- IP, TCP and UDP headers are not decoded yet.
- There is no capture filtering or saving to file.

## Use responsibly

Only capture traffic on networks you own or have permission to monitor.