/*
Сервер. Создать разделяемую область памяти (РОП).
Подсоединить её к виртуальному адресному пространству процесса.
Записать в неё информацию обо всех файлах текущего каталога.
После того как клиент прочтет информацию из РОП удалить ее.
*/


#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/sem.h>

#ifdef __linux__
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
} arg;
#endif

int main() {

    key_t key = 5;
    key_t sem_key = 6;

    int fd = shmget(key, 1024, IPC_CREAT | 0666);
    char *data = shmat (fd, NULL, 0);
    int semid = semget(sem_key, 1, IPC_CREAT | 0666);

    union semun arg;
    arg.val = 0; 
    semctl(semid, 0, SETVAL, arg);

    char *command = "file --mime-type *";
    FILE *fp = popen(command, "r");
    char buffer[1024];
    int size = 0;
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        int len = strlen(buffer);
        if (size + len < 1023) { 
            strcpy(data + size, buffer);
            size += len;
        } 
    }
    
    data[size] = '\0';
    
    printf("Данные записаны в разделяемую память\n");
    printf("Ожидание клиента...\n");
    

    struct sembuf sb = {0, -1, 0}; 
    semop(semid, &sb, 1);
    
    printf("Клиент прочитал данные\n");
    
    shmdt(data);
    shmctl(fd, IPC_RMID, NULL);
    semctl(semid, 0, IPC_RMID);

    printf("РОП удалена\n");
    return 0;

}