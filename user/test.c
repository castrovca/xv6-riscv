#include "kernel/types.h"
#include "user/user.h"


int main(int argc, char *argv[])
{
    int p[2];

    pipe(p);

    int pid = fork();

    if(pid > 0 ) // proceso padre
    {
        char buff[] = "ABCDE";
        close(p[0]);
        write(p[1], buff, sizeof(buff));
        close(p[1]);
        wait(0);

    } 
    else if (pid == 0) // proceso hijo
    {
        close(p[1]);
        char buff[1];
        while(read(p[0], buff, sizeof(buff)) > 0)
        {
            printf("Hijo leyo: %s\n", buff);
        }
        close(p[0]);
        exit(0);
    } 
    else // error
    {
        printf("Error al crear el proceso hijo\n");
        exit(1);
    } 

    exit(0);

}