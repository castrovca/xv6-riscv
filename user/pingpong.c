#include "kernel/types.h"   // tipos primitivos, usados por el espacio de usuario y el programa.
#include "user/user.h" // espacio de usuario.


int main(int argc, char *argv[])
{
    
    int pid = fork();
    
    if (pid > 0) {
        // el proceso padre tiene el pid mayor a cero.
    } else if (pid == 0) {
        // el proceso hijo equivale a 0 y -1 si hay un error. 
    } else {
        // Imprimir error. 
        printf("Error al crear el proceso.");
        exit(1);
    }
    
    exit(0);

}


/**
 * 
 * Despues del fork(), el sistema operativo crea una copia del proceso
 * padre. Por lo que se tienen dos procesos en memoria. En este caso, 
 * el proceso hijo se crea a partir del padre.
 *
 * Por lo tanto sólo el padre entrará en la condicional "pid > 0"
 * y el hijo entrará en la condicional "pid == 0".
 *
 * En caso de que la función fork() falle, retornará -1.
 */