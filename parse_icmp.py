from scapy.all import sniff, ICMP, IP

def handle(pkt):
    if pkt.haslayer(ICMP) and pkt[ICMP].type == 8:  # Echo Request
        raw = bytes(pkt[ICMP].payload)
        src = pkt[IP].src
        if raw:
            print(f"From {pkt[IP].src} -> {pkt[IP].dst}")
            print(f"Payload: {raw.decode('utf-8', errors='ignore')}")
            text = raw.decode("utf-8", errors="replace")
            with open("icmp_data", "w") as f:
                f.write(f"{text}\n")

sniff(filter="icmp", prn=handle, store=0)
