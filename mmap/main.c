#include <stdio.h>
#include <sys/fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main(){
    int fd = open("/home/osil/Bureau/fichier",O_RDWR);
    if(fd < 0){
        printf("Erreur fd\n");
        return -1;
    }
    struct stat s;
    fstat(fd,&s);
    __ssize_t taille = s.st_size;
    printf("Taille du fichier %zu\n",taille);
    char *content = mmap(NULL,taille,PROT_READ,MAP_PRIVATE,fd,0);

    if(content == MAP_FAILED){
        printf("mmap erreur\n");
        return -1;
    }
    printf("%s\n",content);
    munmap(content,taille);
    close(fd);
    return 0;
}