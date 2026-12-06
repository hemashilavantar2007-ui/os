#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_BUF 1024

int main()
{
    int fd;
    char *myfifo = "/tmp/myfifo.txt";
    char buf[MAX_BUF] = {0};

    mkfifo(myfifo, 0666);

    if (fork() == 0)
    {
        /* Reader Process */
        fd = open(myfifo, O_RDONLY);
        read(fd, buf, MAX_BUF);
        printf("Reader: Writer: %s\n", buf);
        close(fd);
    }
    else
    {
        /* Writer Process */
        printf("Run Reader process to read the FIFO File\n");

        fd = open(myfifo, O_WRONLY);
        write(fd, "Hi", sizeof("Hi"));
        close(fd);

        wait(NULL);
        unlink(myfifo);
    }

    return 0;
}