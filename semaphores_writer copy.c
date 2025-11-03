#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    // Создаём семафор (набор из 1 семафора)
    int semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (semid == -1) { perror("semget"); exit(1); }

    // Инициализируем семафор в 1 (свободен)
    union semun arg;
    arg.val = 1;
    if (semctl(semid, 0, SETVAL, arg) == -1) {
        perror("semctl SETVAL");
        exit(1);
    }

    // Создаём разделяемую память
    int shmid = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid == -1) { perror("shmget"); exit(1); }

    int *shared = (int*)shmat(shmid, NULL, 0);
    if (shared == (void*)-1) { perror("shmat"); exit(1); }

    for (int i = 0; i < 5; i++) {
        // Захватываем семафор (уменьшаем на 1)
        struct sembuf lock = {0, -1, SEM_UNDO}; // sem_num=0, op=-1, undo=on
        semop(semid, &lock, 1);

        // Критическая секция
        *shared = i;
        printf("Writer: wrote %d\n", *shared);
        sleep(1); // имитация работы

        // Освобождаем семафор (увеличиваем на 1)
        struct sembuf unlock = {0, +1, SEM_UNDO};
        semop(semid, &unlock, 1);

        sleep(1);
    }

    shmdt(shared);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(semid, 0, IPC_RMID); // удаляем семафор

    return 0;
}