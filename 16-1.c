#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>
#include <stdlib.h>
int main(int argc, char *argv[]) {
    DIR *d; struct dirent *e; struct stat st;
    int month, year, count=0;
    if (argc != 3) { printf("Usage: %s month(1-12) year\n", argv[0]); return 1; }
    month=atoi(argv[1]); year=atoi(argv[2]);
    if (month<1 || month>12) { puts("Invalid month"); return 1; }
    d=opendir("."); if (!d) { perror("opendir"); return 1; }
    while ((e=readdir(d)) != NULL) {
        if (e->d_name[0]=='.') continue;
        if (stat(e->d_name,&st)==0) {
            struct tm *t=localtime(&st.st_mtime);
            if (t && t->tm_mon+1==month && t->tm_year+1900==year) {
                puts(e->d_name); count++;
            }
        }
    }
    closedir(d); printf("Count: %d\n",count); return 0;
}
//Compile: gcc program.c -o program | Run: ./program (see usage if arguments are required)