#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main()
{
    int fd[2];
    char buffer[4096];

    memset(buffer, 'A', sizeof(buffer));

    if (pipe(fd) == -1)
    {
        perror("Pipe failed");
        return 1;
    }

    pid_t pid = fork();

    if (pid == 0)
    {
        close(fd[1]);

        sleep(5);

        printf("Child: Reading data...\n");
        fflush(stdout);

        while (read(fd[0], buffer, sizeof(buffer)) > 0)
        {
        }

        close(fd[0]);
    }
    else if (pid > 0)
    {
        close(fd[0]);

        printf("Parent: Writing data...\n");
        fflush(stdout);

        for (int i = 0; i < 1024; i++)
        {
            if (write(fd[1], buffer, sizeof(buffer)) == -1)
            {
                perror("Write failed");
                break;
            }
        }

        printf("Parent: Writing completed.\n");

        close(fd[1]);
        wait(NULL);
    }
    else
    {
        perror("Fork failed");
        return 1;
    }

    return 0;
}