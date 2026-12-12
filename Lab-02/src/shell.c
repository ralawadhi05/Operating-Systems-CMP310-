#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

int main()
{
    char command[100];
    char path[150];
    pid_t pid;
    while (1)
    {
        printf("shell> ");
        scanf("%99s", command);
        if (strcmp(command, "exit") == 0)
            break;
        strcpy(path, "/bin/");
        strcat(path, command);
        pid = fork();
        if (pid < 0)
        {
            printf("Fork failed\n");
            return 1;
        }
        else if (pid == 0)
        {
            execl(path, command, NULL);
            printf("Command not found\n");
            exit(1);
        }
        else
        {
            wait(NULL);
        }
    }
    return 0;
}
