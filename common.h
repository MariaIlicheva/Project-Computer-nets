#ifndef COMMON_H
#define COMMON_H

#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>

#define KEY_PATH "/tmp"
#define SHM_SIZE sizeof(int)
#define SEM_KEY ftok(KEY_PATH, 'S')
#define SHM_KEY ftok(KEY_PATH, 'M')

// union semun — для Linux
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
    struct seminfo *__buf;
};

#endif