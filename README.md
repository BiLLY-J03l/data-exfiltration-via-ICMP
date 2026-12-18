# data-exfiltration-via-ICMP
- A certain field in ICMP protocol request can be filled with variable data and be sent as an ICMP (ping) request evading network traffic analysis.
- C is preferred for low-level control. If python3 is to be used, of course, you should use `scapy`.
## How Does it Work?
- ICMP packets include an optional "Data" field of variable length, which can be used to transmit data.
- <img width="714" height="527" alt="image" src="https://github.com/user-attachments/assets/fa678ccc-7706-49ae-8a81-8c9ca188ec1f" />
## What to improve?
- add chunking to send larger data payloads.
