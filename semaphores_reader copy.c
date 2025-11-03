#include "common.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    int semid = semget(SEM_KEY, 1, 0); // получаем существующий
    if (semid == -1) { perror("semget"); exit(1); }

    int shmid = shmget(SHM_KEY, SHM_SIZE, 0);
    if (shmid == -1) { perror("shmget"); exit(1); }

    int *shared = (int*)shmat(shmid, NULL, 0);
    if (shared == (void*)-1) { perror("shmat"); exit(1); }

    for (int i = 0; i < 5; i++) {
        struct sembuf lock = {0, -1, SEM_UNDO};
        semop(semid, &lock, 1);

        printf("Reader: read %d\n", *shared);

        struct sembuf unlock = {0, +1, SEM_UNDO};
        semop(semid, &unlock, 1);

        sleep(1);
    }

    shmdt(shared);
    // Не удаляем — это делает writer
    return 0;
}