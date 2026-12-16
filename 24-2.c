#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <errno.h>
pid_t child=-1;
void alarm_handler(int s) {
    (void)s;
    if (child>0) { write(1,"Time limit exceeded: killing child\n",35); kill(child,SIGKILL); }
}
void chld_handler(int s) { (void)s; }
int main(int argc,char *argv[]) {
    if (argc<2) { printf("Usage: %s command [args...]\n",argv[0]); return 1; }
    signal(SIGALRM,alarm_handler); signal(SIGCHLD,chld_handler);
    child=fork();
    if (child<0) { perror("fork"); return 1; }
    if (child==0) { execvp(argv[1],&argv[1]); perror("execvp"); _exit(127); }
    alarm(5);
    int status; while (waitpid(child,&status,0)==-1 && errno==EINTR) {}
    alarm(0); child=-1;
    puts("Parent: child execution finished.");
    return 0;
}
//Compile: gcc program.c -o program | Run: ./program (see usage if arguments are required)