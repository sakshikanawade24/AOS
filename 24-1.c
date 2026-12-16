#include <stdio.h>
#include <sys/stat.h>
int main(int argc, char *argv[]) {
    struct stat st;
    if (argc < 2) { printf("Usage: %s file...\n", argv[0]); return 1; }
    for (int i=1; i<argc; i++) {
        if (lstat(argv[i], &st) == -1) { perror(argv[i]); continue; }
        printf("%s : inode = %ld, ", argv[i], (long)st.st_ino);
        if (S_ISREG(st.st_mode)) puts("Regular file");
        else if (S_ISDIR(st.st_mode)) puts("Directory");
        else if (S_ISCHR(st.st_mode)) puts("Character device");
        else if (S_ISBLK(st.st_mode)) puts("Block device");
        else if (S_ISFIFO(st.st_mode)) puts("FIFO/Pipe");
        else if (S_ISLNK(st.st_mode)) puts("Symbolic link");
        else if (S_ISSOCK(st.st_mode)) puts("Socket");
        else puts("Unknown");
    }
    return 0;
}
//Compile: gcc program.c -o program | Run: ./program (add filenames after the command)