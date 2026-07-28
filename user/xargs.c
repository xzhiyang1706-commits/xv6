#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    char *cmd[MAXARG];
    int cmd_argc = 0;
    
    // Step1.
    if (argc <= 1) {
        printf("xargs: argc is invalid.\n");
        exit(1);
    }
    for(int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            i++;
            continue;
        } else {
            cmd[cmd_argc++] = argv[i];
        }
    }

    // Step2.
    int n = 0;
    char buf[512];
    while (read(0, &buf[n], 1) == 1) {
        if (buf[n] == '\n') {
            buf[n] = 0;
            if (fork() == 0) {
                cmd[cmd_argc] = buf;
                cmd[cmd_argc + 1] = 0;
                exec(cmd[0], cmd);
            } else {
                wait(0);
                n = 0;
            }
        } else {
            n++;
        }
    }
    exit(0);
}