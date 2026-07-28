#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

#define NULL 0

// attention: can not add .*
void find(char *path, char *filename)
{
    int fd;
    struct stat st;
    struct dirent de;
    char *fname, *p, nextpath[512];
    if((fd = open(path, 0)) < 0){
        printf("find: cannot open %s\n", path);
        return;
    }
    if(fstat(fd, &st) < 0){
        printf("find: cannot stat %s\n", path);
        close(fd);
        exit(1);
    }
    switch(st.type){
        case T_DEVICE:
        case T_FILE:
            // cut the filename from path
            fname = path;
            for (p = path + strlen(path); p >= path; p--) {
                if (*p == '/') {
                    fname = p + 1;
                    break;
                }
            }
            // compare the fname and filename
            if (strcmp(fname, filename) == 0) {
                printf("%s\n", path);
            }
            break;
        case T_DIR:
            while(read(fd, &de, sizeof(de)) == sizeof(de)){
                if(de.inum == 0 || strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0) {
                    continue;
                }
                strcpy(nextpath, path);
                p = nextpath + strlen(nextpath);
                *p++ = '/';
                strcpy(p, de.name);
                find(nextpath, filename);
            }
            break;
    }
    close(fd);
}

int main(int argc, char *argv[])
{
    // example: find ./ 1.txt
    if (argc != 3) {
        printf("find function argc(%d) is invalid.\n", argc);
        exit(1);
    }
    find(argv[1], argv[2]);
    exit(0);
}