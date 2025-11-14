
/*
Создать очередь сообщений. Передать в эту очередь ряд сообщений,
 содержащих: а). имена пользователей, посылавшим Вам электронную почту в течении последней недели;
  б). имена терминалов, с которых посылалась электронная почта;  не нада
  в). Количество отправленных Вам почтовых сообщений.
*/

#include "structs.h"
#include <stdlib.h>
#include <stdio.h> // popen, pclose, perror, printf
#include <sys/types.h> // key_t
#include <sys/ipc.h> // IPC_CREAT
#include <string.h>
#include <strings.h>
#include <time.h> // strptime, time, time_t, struct tm
#include <sys/msg.h> // msgsnd msgget msgctl

int is_recent_date(char *date_str) {
    time_t now = time(NULL);
    time_t msg_time = now - 2 * 7 * 24 * 60 * 60;
    time_t week_ago = now - (7 * 24 * 60 * 60); 

    char *date_start = date_str;
    if (strncmp(date_str, "Date:", 5) == 0) {
        date_start += 5;
    }
    while (*date_start == ' ') date_start++;
    
    struct tm tm = {0};
    if (strptime(date_start, "%a, %d %b %Y %H:%M:%S %z", &tm) != NULL) {
        msg_time = mktime(&tm);
    }
    
    return (msg_time >= week_ago);
}

void parse_mail_output(struct mbuf1 *buf1, struct mbuf2 *buf2) {
    char *command = "grep -E -i '^(From:|Date:)' /var/mail/$USER";
    FILE *fp = popen(command, "r");
    char line[2048];
    char current_date[256] = {0};
    
    buf2->message_count = 0;
    buf1->senders_names[0] = '\0';
    
    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = 0;
        
        if (strncmp(line, "Date:", 5) == 0) {
            strcpy(current_date, line);
        } 
        else if (strncmp(line, "From:", 5) == 0) {
            char *sender = line + 5;
            while (*sender == ' ') sender++;
            
            if (is_recent_date(current_date)) {
                buf2->message_count++;
                
                if (!strstr(buf1->senders_names, sender)) {
                    if (buf1->senders_names[0] != '\0') {
                        strcat(buf1->senders_names, "\n");
                    }
                    strcat(buf1->senders_names, sender);
                }
            }
        }
    }
    pclose(fp);
}
int main() {
    key_t key = 1234;
    
    int temp_qid = msgget(key, 0666);
    if (temp_qid != -1) {
        msgctl(temp_qid, IPC_RMID, NULL);
        printf("Deleted old message queue\n");
    }
    
    int qid = msgget(key, IPC_CREAT | 0666);
    
    if (qid == -1) {
        perror("msgget failed");
        exit(1);
    }
    
    struct mbuf1 buf1;
    struct mbuf2 buf2;
    
    buf1.mtype = 1;
    buf2.mtype = 2;
    
    parse_mail_output(&buf1, &buf2);
    
    if (msgsnd(qid, &buf1, sizeof(buf1) - sizeof(long), IPC_NOWAIT) == -1) {
        perror("msgsnd buf1 failed");
        exit(1);
    }
    
    if (msgsnd(qid, &buf2, sizeof(buf2) - sizeof(long), IPC_NOWAIT) == -1) {
        perror("msgsnd buf2 failed");
        exit(1);
    }
    
    printf("Sent senders' names and amount of messages\n");
    
    return 0;
}

// echo "Тестовое письмо 1" | mail -s "Письмо 1" $USER