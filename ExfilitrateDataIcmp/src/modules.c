#include "modules.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <iphlpapi.h>
#include <icmpapi.h>


int SendIcmpPayload(HANDLE hIcmp,const char* dstIP, const char* payload, DWORD timeout_ms) {


    unsigned long dest_ip = inet_addr(dstIP);
    if (dest_ip == INADDR_NONE) {
        printf("Invalid IP address: %s\n", dstIP);
        IcmpCloseHandle(hIcmp);
        return -1;
    }

    WORD payload_len = (WORD)strlen(payload);   // do NOT include the null terminator
    
    /*
    if (payload_len == 0 || payload_len > 1472) {
        printf("Payload length %u out of range (1..1472)\n", payload_len);
        IcmpCloseHandle(hIcmp);
        return -1;
    }
    */

    DWORD reply_size = sizeof(ICMP_ECHO_REPLY) + payload_len + 8;
    void* reply_buf = malloc(reply_size);
    if (!reply_buf) {
        printf("malloc failed\n");
        IcmpCloseHandle(hIcmp);
        return -1;
    }

    DWORD replies = IcmpSendEcho(
        hIcmp,
        (IPAddr)dest_ip,
        (LPVOID)payload,          // payload = the text bytes
        payload_len,
        NULL,
        reply_buf,
        reply_size,
        timeout_ms
    );
    /*
    https://learn.microsoft.com/gl-es/previous-versions/aa915648(v=msdn.10)#1 -> the err codes
    */
    int result = -1;
    if (replies == 0) {
        printf("No reply / error: %lu\n", GetLastError());
    }
    else {
        PICMP_ECHO_REPLY rep = (PICMP_ECHO_REPLY)reply_buf;
        if (rep->Status == IP_SUCCESS) {
            printf("Delivered %u bytes; reply from %s, RTT=%lu ms\n",
                payload_len,
                inet_ntoa(*(struct in_addr*)&rep->Address),
                rep->RoundTripTime);
            result = 0;
        }
        else {
            printf("ICMP status error: %lu\n", rep->Status);
        }
    }

    free(reply_buf);
    IcmpCloseHandle(hIcmp);
    return result;
	//return 0;
}