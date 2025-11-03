#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Глобальный счётчик — разделяемый ресурс
int counter = 0;

// Семафоры
sem_t empty;  // Сколько "мест" свободно для записи (изначально 1)
sem_t full;   // Сколько "единиц данных" готово к чтению (изначально 0)

// Функция производителя
void* producer(void* arg) {
    for (int i = 0; i < 5; ++i) {
        sem_wait(&empty);      // Ждём, пока будет место для записи
        counter = i + 1;
        printf("Производитель записал: %d\n", counter);
        sem_post(&full);       // Уведомляем потребителя, что данные готовы
        sleep(1);              // Имитация задержки
    }
    return NULL;
}

// Функция потребителя
void* consumer(void* arg) {
    for (int i = 0; i < 5; ++i) {
        sem_wait(&full);       // Ждём, пока будут данные для чтения
        printf("Потребитель прочитал: %d\n", counter);
        sem_post(&empty);      // Освобождаем место для новой записи
        sleep(1);              // Имитация задержки
    }
    return NULL;
}

int main() {
    pthread_t prod_thread, cons_thread;

    // Инициализация семафоров
    sem_init(&empty, 0, 1);   // 1 место для записи
    sem_init(&full, 0, 0);    // 0 готовых данных

    // Создание потоков
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Ожидание завершения потоков
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Уничтожение семафоров
    sem_destroy(&empty);
    sem_destroy(&full);

    printf("Работа завершена.\n");
    return 0;
}