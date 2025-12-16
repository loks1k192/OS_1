#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>

#define MAX_CMD 256

int main()
{
    int pipe1[2], pipe2[2];
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1)
    {
        const char *msg = "pipe error\n";
        write(2, msg, strlen(msg));
        return 1;
    }
    char fileName[MAX_CMD];
    char *prompt = "Enter file name: ";
    write(1, prompt, strlen(prompt));
    ssize_t len = read(0, fileName, sizeof(fileName) - 1);
    if (len <= 0)
    {
        const char *msg = "Error reading file name\n";
        write(2, msg, strlen(msg));
        return 1;
    }
    fileName[len] = 0;
    char *newline = strchr(fileName, '\n');
    if (newline)
        *newline = 0;
    pid_t pid = fork();
    if (pid < 0)
    {
        const char *msg = "fork error\n";
        write(2, msg, strlen(msg));
        return 1;
    }
    if (pid == 0)
    {
        dup2(pipe1[0], 0);
        dup2(pipe2[1], 1);
        close(pipe1[1]);
        close(pipe1[0]);
        close(pipe2[0]);
        close(pipe2[1]);
        execl("./child", "./child", fileName, NULL);
        char *msg = "execl error\n";
        write(2, msg, strlen(msg));
        exit(1);
    }
    else
    {
        close(pipe1[0]);
        close(pipe2[1]);
        char cmd[MAX_CMD];
        while (1)
        {
            char *prompt = "Enter numbers (int int int ...): ";
            write(1, prompt, strlen(prompt));
            ssize_t rlen = read(0, cmd, sizeof(cmd) - 1);
            if (rlen <= 0)
                break;
            cmd[rlen] = 0;
            if (write(pipe1[1], cmd, strlen(cmd)) == -1)
            {
                const char *msg = "write to pipe1 error\n";
                write(2, msg, strlen(msg));
                break;
            }
            char buf[128];
            ssize_t n = read(pipe2[0], buf, sizeof(buf) - 1);
            if (n > 0)
            {
                buf[n] = 0;
                write(1, "Child: ", 7);
                write(1, buf, strlen(buf));
                if (strstr(buf, "Division by zero") != NULL)
                {
                    char *msg = "Terminating due to division by zero.\n";
                    write(1, msg, strlen(msg));
                    break;
                }
            }
        }
        close(pipe1[1]);
        close(pipe2[0]);
        wait(NULL);
    }
    return 0;
}