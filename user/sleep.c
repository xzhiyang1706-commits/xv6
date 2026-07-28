#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int i = 0;
  char *time = 0;
  // Step1. judge argc != 1
  if (argc != 2) {
    printf("sleep function argc(%d) is invalid.\n", argc);
    exit(1);
  } else {
    // Step2. judge argv
    time = argv[1];
    while (time[i] != '\0') {
       if (time[i] < '0' || time[i] > '9') {
         printf("sleep function argv is invalid, %s.\n", argv[1]);
	 exit(1);
       }
       i++;
    }
  }
  sleep(atoi(argv[1]));
  exit(0);
}
