#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_CMD 256

void int_to_str(int num, char *buf)
{
    int i = 0;
    if (num < 0)
    {
        buf[i++] = '-';
        num = -num;
    }
    if (num == 0)
    {
        buf[i++] = '0';
    }
    else
    {
        char tmp[12];
        int j = 0;
        while (num > 0)
        {
            tmp[j++] = '0' + (num % 10);
            num /= 10;
        }
        while (j > 0)
        {
            buf[i++] = tmp[--j];
        }
    }
    buf[i] = '\0';
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        char *msg = "No file name provided\n";
        write(2, msg, strlen(msg));
        return 1;
    }
    int fd = open(argv[1], O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (fd == -1)
    {
        const char *msg = "open error\n";
        write(2, msg, strlen(msg));
        return 1;
    }
    char line[MAX_CMD];
    while (1)
    {
        ssize_t rlen = read(0, line, sizeof(line) - 1);
        if (rlen <= 0)
            break;
        line[rlen] = 0;
        int nums[64], count = 0;
        char *token = strtok(line, " \t\n");
        while (token && count < 64)
        {
            nums[count++] = strtol(token, NULL, 10);
            token = strtok(NULL, " \t\n");
        }
        if (count < 2)
        {
            const char *msg = "Need at least two numbers\n";
            write(1, msg, strlen(msg));
            continue;
        }
        int result = nums[0];
        int zero = 0;
        for (int i = 1; i < count; ++i)
        {
            if (nums[i] == 0)
            {
                char *msg = "Division by zero detected\n";
                write(1, msg, strlen(msg));
                zero = 1;
                break;
            }
            result /= nums[i];
        }
        if (zero)
            break;
        char buf[32];
        int_to_str(result, buf);
        write(fd, buf, strlen(buf));
        write(fd, "\n", 1);
        char *msg = "Result written: ";
        write(1, msg, strlen(msg));
        write(1, buf, strlen(buf));
        write(1, "\n", 1);
    }
    close(fd);
    return 0;
}