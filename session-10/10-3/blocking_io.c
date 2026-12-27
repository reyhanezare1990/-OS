#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main()
{
    int fd[2];
    char buffer[100] = {0};

    if (pipe(fd) == -1)
    {
        perror("Pipe failed");
        return 1;
    }

    pid_t pid = fork();

    if (pid == 0)
    {
        close(fd[1]);

        printf("Child: Waiting for data...\n");
        fflush(stdout);

        read(fd[0], buffer, sizeof(buffer));

        printf("Child received: %s\n", buffer);

        close(fd[0]);
    }
    else if (pid > 0)
    {
        close(fd[0]);

        sleep(5);

        char message[] = "Hello from Parent";

        printf("Parent: Sending data...\n");
        fflush(stdout);

        write(fd[1], message, strlen(message) + 1);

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