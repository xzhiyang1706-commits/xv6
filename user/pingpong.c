#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    int p1[2], p2[2];
    char buf[4];
    pipe(p1);   // son read, father write
    pipe(p2);   // father read, son write
    int pid = fork();
    if (pid == 0) {
        // son process
        close(p1[1]); close(p2[0]);
        read(p1[0], buf, 4);
        printf("%d: received ping\n", pid);
        // printf("<%d>: received ping, %s.\n", pid, buf);

        write(p2[1], "pong", 4);
        close(p1[0]); close(p2[1]);
        exit(0);

    } else {
        // father process
        close(p1[0]); close(p2[1]);

        write(p1[1], "ping", 4);
        wait(0);
        
        read(p2[0], buf, 4);
        printf("%d: received pong\n", pid);
        // printf("<%d>: received pong, %s.\n", pid, buf);

        close(p1[1]); close(p2[0]);
        exit(0);
    }
}
