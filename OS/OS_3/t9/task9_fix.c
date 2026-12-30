#include <stdio.h>
#include <unistd.h>
#include <sys/sem.h>

struct sembuf acquire_sem = { .sem_op = -1 };  // Захват семафора
struct sembuf release_sem = { .sem_op = 1 }; // Освобождение семафора

// gcc task9_fix.c -o task9_fix

int main()
{
	int semid = semget(IPC_PRIVATE, 1, IPC_CREAT | 0600);
  semctl(semid, 0, SETVAL, 1);

	pid_t pid = fork();
	if (pid == -1)
	{
	  perror("fork");
	  return 1;
	}
	else if (!pid) {
	  while (1)
	  {
			semop(semid, &acquire_sem, 1); // Захватываем семафор
	    for (int i = 0; i < 10; i++)
	    {
	      putchar('C'); fflush(stdout);
	   	  usleep(10000 /* us */); 
	    }
	    putchar('\n');
			semop(semid, &release_sem, 1); // Освобождаем семафор
	  }
	}
	
  while (1)
  {
		semop(semid, &acquire_sem, 1); // Захватываем семафор
    for (int i = 0; i < 10; i++)
    {
      putchar('P'); fflush(stdout);
   	  usleep(10000 /* us */); 
    }
    putchar('\n');
		semop(semid, &release_sem, 1); // Освобождаем семафор
  }
  
  return 0;
}

// Исправить (добавить семафор) в приведенную программу, чтобы исключить конфликт родительского и дочернего процессов при выводе текста на экран. Каждая строчка должна содержать или 10 символов 'P' или 10 символов 'C', символы не должны смешиваться в одной строке.
