#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define LOG_FILE "test_logs.txt"
#define ERROR_FILE "error_logs.txt"

#define OPEN_OPTIONS S_IWUSR | S_IRUSR | S_IRGRP | S_IWGRP | S_IROTH
#define OPEN_PERMS O_WRONLY | O_CREAT

void child_worker(void){
  //create new session and become session leader (with no tty)
  setsid();

  //closes stdout and stderr
  close(1);
  close(2);
  umask(000);
  int logs = open(LOG_FILE, OPEN_PERMS, OPEN_OPTIONS);
  int error = open(ERROR_FILE, OPEN_PERMS, OPEN_OPTIONS);
  //close stdin
  close(0);
  puts("hello");
  fputs("this is an error\n", stderr);
}

int main(int argc, char* argv[]){
  puts("pre-fork\n");
  pid_t erm = fork();
  switch(erm){
  case 0:
    child_worker();
    break;
  case -1:
    printf("something has gone atrocious");
    break;
  default:
    printf("hello from da parent! child is: %ld\n", erm);
  }
}
