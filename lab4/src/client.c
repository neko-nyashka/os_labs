/*
Клиент. Открыть разделяемую область памяти, созданную сервером.
Прочитать записанные сообщения и записать в стандартный файл вывода
информацию только о двоичных файлах. Вывести также идентификатор процесса,
который последним подсоединился к разделяемой области памяти.
*/

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <stdlib.h>
#include <sys/sem.h>
#include <unistd.h>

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
    struct shmid_ds sbuf;
    
    int fd = shmget(key, 1024, 0666);
    char *data = shmat(fd, NULL, SHM_RDONLY);
    
    shmctl(fd, IPC_STAT, &sbuf);
    printf("\nДвоичные файлы:\n");
    
    FILE *grep_pipe = popen("grep -e 'application/x-mach-binary'", "w");
    fputs(data, grep_pipe);
    pclose(grep_pipe);
    
    printf("\nPID процесса, который последний подключался к РОП: %d\n", sbuf.shm_lpid);

    int semid = semget(sem_key, 1, 0666);
    if (semid != -1) {
        struct sembuf sb = {0, 1, 0}; 
        semop(semid, &sb, 1);
    }
    shmdt(data);
    
    return 0;
}