#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdlib.h>
void handler(int s) {
    if (s==SIGHUP) write(1,"Child caught SIGHUP\n",20);
    else if (s==SIGINT) write(1,"Child caught SIGINT\n",20);
    else if (s==SIGQUIT) { write(1,"My Papa has Killed me!!!\n",25); _exit(0); }
}
int main(void) {
    pid_t p=fork();
    if (p<0) { perror("fork"); return 1; }
    if (p==0) {
        signal(SIGHUP,handler); signal(SIGINT,handler); signal(SIGQUIT,handler);
        while (1) pause();
    } else {
        for (int i=0;i<4;i++) { sleep(3); kill(p,(i%2)?SIGINT:SIGHUP); }
        sleep(3); kill(p,SIGQUIT); waitpid(p,NULL,0);
    }
    return 0;
}
//Compile: gcc program.c -o program | Run: ./program (see usage if arguments are required)