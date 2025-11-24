#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define LOG_FILE "test_logs.txt"
#define ERROR_FILE "error_logs.txt"

#define OPEN_OPTIONS S_IWUSR | S_IRUSR | S_IRGRP | S_IROTH
#define OPEN_PERMS O_WRONLY | O_CREAT

void child_worker(const char *path){
  //create new session and become session leader (with no tty)
  setsid();
  //if we wanted to, we could fork again here to make sure we don't reaquire a tty

  //set our chroot (not 100% secure, but this isn't a security feature, just a pragmatic one so we don't block other drives from being unmounted)
  if(chroot(path) < 0 ){
    perror("chroot");
    fputs("bailing\n", stderr);
    return;
  }

  //closes stdout and stderr
  close(1);
  close(2);
  umask(000);
  int logs = open(LOG_FILE, OPEN_PERMS, OPEN_OPTIONS);
  int error = open(ERROR_FILE, OPEN_PERMS, OPEN_OPTIONS);
  //close stdin
  close(0);

  //all done! ready to work
  puts("hello");
  fputs("hello from the forked child\n", stderr);
}

int main(int argc, char* argv[]){
  puts("pre-fork");
  char cwd[1024];
  if(getcwd(cwd, 1024)==NULL){
    fputs("I couldn't figure out where we are\n", stderr);
    return 1;
  }

  printf("using: %s\n", cwd);
  pid_t erm = fork();
  switch(erm){
  case 0:
    child_worker(cwd);
    break;
  case -1:
    printf("something has gone atrocious");
    break;
  default:
    printf("hello from da parent! child is: %d\n", erm);
    sleep(1); //<-- a hack to keep the program open so the child can use stderr for error messages in init sequence without clogging up the terminal
  }
}
