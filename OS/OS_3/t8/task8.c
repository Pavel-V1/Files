#include <signal.h>
#include <sys/signalfd.h>
#include <unistd.h>
#include <stdio.h>
#include <poll.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

// gcc task8.c -o task8

// Написать программу для Linux, которая выполняет следующие действия:
int main()
{
  // 1) Создает дочерний процесс, который каждые 3 секунды посылает сигнал SIGUSR1 родительскому процессу
  pid_t pid = fork();
  if (pid == -1)
  {
    perror("fork");
    return 1;
  }
  else if (!pid) {
    while (1)
    {
      sleep(3);
      kill(getppid(), SIGUSR1);
    }
  }

  // 2) Создает в текущем каталоге именованный канал с именем reqests и открывает его для чтения
  if (mkfifo("reqests", 0666) != 0)
  {
    perror("mkfifo");
    kill(pid, SIGTERM);
    return 1;
  }
  int requests_fd = open("reqests", O_RDWR | O_NONBLOCK);
  if (requests_fd == -1) {
    perror("open");
    unlink("reqests");
    kill(pid, SIGTERM);
    return 1;
  }
  
  // 3) Создает сигнальные дескрипторы для обработки сигналов SIGINT и SIGUSR1
  sigset_t sigint;
  sigemptyset(&sigint);
  sigaddset(&sigint, SIGINT);
  sigprocmask(SIG_BLOCK, &sigint, NULL);
  int sigint_fd = signalfd(-1, &sigint, 0);

  sigset_t sigusr1;
  sigemptyset(&sigusr1);
  sigaddset(&sigusr1, SIGUSR1);
  sigprocmask(SIG_BLOCK, &sigusr1, NULL);
  int sigusr1_fd = signalfd(-1, &sigusr1, 0);

  // 4) Используя poll ожидает в цикле на дескрипторах сигналов и канала
  struct pollfd pfd[3] = {
    { .fd = requests_fd, .events = POLLIN },
    { .fd = sigusr1_fd, .events = POLLIN },
    { .fd = sigint_fd, .events = POLLIN }
  };
  
  while (1)
  {
    poll(pfd, 3, -1);

    // 5) При получении данных из именованного канала выводит данные на экран как текст
    if (pfd[0].revents & POLLIN)
    {
      char buf[16];
      int n = read(requests_fd, buf, sizeof(buf));
      if (n > 0)
      {
        printf("Received from channel: %.*s", n, buf);
      }
    }

    // 6) При получении сигнала SIGUSR1 выводит имя полученного сигнала на экран
    if (pfd[1].revents & POLLIN)
    {
      struct signalfd_siginfo siginfo = {};
      read(sigusr1_fd, &siginfo, sizeof(siginfo));
      printf("Received signal (SIGUSR1): %s\n", strsignal(siginfo.ssi_signo));
    }

    // 7) При получении сигнала SIGINT завершает цикл ожидания
    if (pfd[2].revents & POLLIN)
    {
      struct signalfd_siginfo siginfo = {};
      read(sigint_fd, &siginfo, sizeof(siginfo));
      printf("\nReceived signal (SIGINT): %s\n", strsignal(siginfo.ssi_signo));
      break;
    }
  }

  // 8) После завершения цикла ожидания посылает сигнал SIGTERM дочернему процессу
  kill(pid, SIGTERM);
  
  // 9) Ждет завершение дочернего процесса и выводит на экран его код завершения
  int code;
  waitpid(pid, &code, 0);
  if (WIFEXITED(code))
  {
    printf("Child exited with code: %d\n", WEXITSTATUS(code));
  }
  else if (WIFSIGNALED(code)) {
    printf("Child killed by signal: %d\n", WTERMSIG(code));
  }
  
  // 10) Удаляет ранее созданный именованный канал reqests и завершается
  close(requests_fd);
  close(sigint_fd);
  close(sigusr1_fd);
  unlink("reqests");
  return 0;
}
