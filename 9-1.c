#include <stdio.h>
#include <unistd.h>
int main(void) {
    int p[2]; char msg[]="Parent writes and reads from unnamed pipe";
    char buf[100]; ssize_t n;
    if (pipe(p)==-1) { perror("pipe"); return 1; }
    if (write(p[1],msg,sizeof(msg))==-1) { perror("write"); return 1; }
    n=read(p[0],buf,sizeof(buf)-1);
    if (n>0) { buf[n]='\0'; printf("Read by parent: %s\n",buf); }
    close(p[0]); close(p[1]); return 0;
}
//Compile: gcc program.c -o program | Run: ./program (see usage if arguments are required)