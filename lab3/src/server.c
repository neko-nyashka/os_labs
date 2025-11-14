#include "structs.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main(int argc, char **argv) {
    if (argc != 2 || argc == 2 && (*argv[1] != '1' && *argv[1] != '2')) {
        printf("Wrong input\n");
        exit(1);
    }
    key_t key = 1234;
    long m_type = *argv[1] - '0';
    int qid = msgget(key, IPC_CREAT | 0666);
    
    if (qid == -1) {
        perror("msgget failed");
        exit(1);
    }

    struct msqid_ds queue_info;
    if (msgctl(qid, IPC_STAT, &queue_info) == -1) {
        perror("msgctl IPC_STAT failed");
        exit(1);
    }
    printf("Total messages in queue: %ld\n", queue_info.msg_qnum);

    if (m_type == 1) {
        struct mbuf1 buf1;
        if (msgrcv(qid, &buf1, sizeof(buf1) - sizeof(long), m_type, IPC_NOWAIT) == -1) {
            perror("msgrcv failed");
        } else {
            printf("Last message of type %ld (senders):\n%s\n", m_type, buf1.senders_names);
        }
    } else {
        struct mbuf2 buf2;
        if (msgrcv(qid, &buf2, sizeof(buf2) - sizeof(long), m_type, IPC_NOWAIT) == -1) {
            perror("msgrcv failed");
        } else {
            printf("Last message of type %ld (message count): %d\n", m_type, buf2.message_count);
        }

    }
    
    return 0;
}

