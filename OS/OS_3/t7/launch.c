#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
    if (argc < 3) {
        return 1;
    }

    const char *prog = argv[1];
    const char *file = argv[2];

    pid_t pid = fork();
    if (pid == -1)
    {
        perror("fork");
        return 1;
    }
    else if (!pid) {
        int tmp = open(file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
        if (tmp == -1) 
        {
            perror("open");
            _exit(1);
        }
        if (dup2(tmp, 1) == -1)
        {
            perror("dup2");
            close(tmp);
            _exit(1);
        }
        close(tmp);
        execlp(prog, prog, NULL);
        perror("execl");
        _exit(1);
    }
    printf("waiting for child %d ...\n", pid);
    int code;
    pid_t cpid = wait(&code);
    printf("child %d is done with code %d\n", cpid, code);
    return 0;
}

// Написать на языке C программу launch для Linux, которая принимает в первом параметре командной строки имя файла программы для запуска, а во втором параметре командной строки имя файла стандартного вывода для запущенной программы.
// launch <prog> <file>
// Программа launch должна запустить программу <prog> в дочернем процессе и перенаправить стандартный вывод запущенной программы в файл <file>, дождаться завершения дочернего процесса и вывести на экран PID и код возврата завершенного процесса.
