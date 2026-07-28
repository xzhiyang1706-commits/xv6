#include "kernel/types.h"
#include "user/user.h"

void getPrime(int pipe1)
{
    int buf = 0, first = 0;
    int pipe2[2];
    // Step1. read first number
    if (read(pipe1, &first, sizeof(int)) == 0) {
        exit(0);
    }
    printf("prime %d\n", first);
    pipe(pipe2);
    if (fork() == 0) {
        // son
        close(pipe2[1]);
        // Step3. repeat the parent steps
        getPrime(pipe2[0]);
    } else {
        // parent
        close(pipe2[0]);
        // Step2. read the remain numbers, write to the next pipe
        while(read(pipe1, &buf, sizeof(int)) > 0) {
            if (buf % first != 0) {
                write(pipe2[1], &buf, sizeof(int));
            }
        }
        close(pipe1);
        close(pipe2[1]);
    }
}

int main(int argc, char *argv[])
{
    int pipe1[2];
    pipe(pipe1);
    for (int i = 2; i <= 35; i++) {
        write(pipe1[1], &i, sizeof(int));
    }
    close(pipe1[1]);
    getPrime(pipe1[0]);
    wait(0);
    exit(0);
}