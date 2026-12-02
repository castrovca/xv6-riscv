#include "kernel/types.h"   // tipos primitivos, usados por el espacio de usuario.
#include "user/user.h" // espacio de usuario.


int main(int argc, char *argv[])
{
    // convencion de unix: Indice 0: lectura, Indice 1: escritura

    int p[2]; // arreglo de dos enteros, para el pipe  
    pipe(p); // se crea el pipe



    int pid; // identificador del proceso hijo
 

    pid = fork(); // se crea un proceso hijo

    if (pid > 0) {
        printf("padre: hijo pid: %d\n", pid);
        pid = wait(0); // espera a que el hijo termine
        printf("padre: hijo %d terminado\n", pid);
    } else if (pid == 0) {
        printf("padre: padre pid: %d\n", getpid());

    }
    else {
        printf("fork error\n");
    }

    exit(0); // se indica al kernel la salida sin errores

}


/**
 * Respecto a la confusion que tenia con los procesos imparentes y pares.
 * El proceso padre es el que crea al hijo, y el hijo es el que se crea
 * a partir del padre. Por lo que 1 es el padre y 2 es el hijo sucesivamente.
 */