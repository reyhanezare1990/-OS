#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main()
{
    int pipe1[2], pipe2[2];
    char buffer[100] = {0};

    if (pipe(pipe1) == -1 || pipe(pipe2) == -1)
    {
        perror("Pipe failed");
        return 1;
    }

    pid_t pid = fork();

    if (pid == 0)
    {
        close(pipe1[1]);
        close(pipe2[0]);

        read(pipe1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        char message[] = "Hello from Child";
        write(pipe2[1], message, strlen(message) + 1);

        close(pipe1[0]);
        close(pipe2[1]);
    }
    else if (pid > 0)
    {
        close(pipe1[0]);
        close(pipe2[1]);

        char message[] = "Hello from Parent";
        write(pipe1[1], message, strlen(message) + 1);

        read(pipe2[0], buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);

        close(pipe1[1]);
        close(pipe2[0]);

        wait(NULL);
    }
    else
    {
        perror("Fork failed");
        return 1;
    }

    return 0;
}