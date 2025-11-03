#include <signal.h>
#include <stdio.h>
#include <unistd.h>

void handler(int sig, siginfo_t *info, void *ucontext) {
    printf("Received signal %d from pid %d, value %d\n",
           sig, info->si_pid, info->si_value.sival_int);
}

int main() {
    struct sigaction act = {0}; // Обнуляем всю структуру
    act.sa_sigaction = handler; // Указываем наш обработчик
    act.sa_flags = SA_SIGINFO; // Говорим, что хотим получать siginfo_t
    sigaction(SIGRTMIN+1, &act, NULL); // Регистрируем обработчик для SIGRTMIN+1

    union sigval val;
    val.sival_int = 42;
    sigqueue(getpid(), SIGRTMIN+1, val);
    // Создаём значение 42 и отправляем себе (getpid()) сигнал SIGRTMIN+1 вместе с этим значением.

    pause(); // // Ждём бесконечно, пока не придет сигнал
    return 0;
}
