#include <stdio.h>
#include <unistd.h>
// #include <sys/sem.h>

// gcc task9_src.c -o task9_src

int main()
{
	pid_t pid = fork();
	if (pid == -1)
	{
	  perror("fork");
	  return 1;
	}
	else if (!pid) {
	  while (1)
	  {
	    for (int i = 0; i < 10; i++)
	    {
	      putchar('C'); fflush(stdout);
	   	  usleep(10000 /* us */); 
	    }
	    putchar('\n');
	  }
	}
	
  while (1)
  {
    for (int i = 0; i < 10; i++)
    {
      putchar('P'); fflush(stdout);
   	  usleep(10000 /* us */); 
    }
    putchar('\n');
  }
  
  return 0;
}

// Исправить (добавить семафор) в приведенную программу, чтобы исключить конфликт родительского и дочернего процессов при выводе текста на экран. Каждая строчка должна содержать или 10 символов 'P' или 10 символов 'C', символы не должны смешиваться в одной строке.
