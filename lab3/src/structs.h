
#ifndef STRUCTS_H
#define STRUCTS_H

struct mbuf1 {
    long mtype;
    char senders_names[1024];
    };

struct mbuf2 {
    long mtype;
    int message_count;
    };

#endif