#include "kernel/types.h"   // tipos primitivos, usados por el espacio de usuario y el programa.
#include "user/user.h" // espacio de usuario.


int main(int argc, char *argv[])
{

    int p[2];
    pipe(p);
    char msg = 'A'; // el byte que enviará el padre
    char msgre; // el contenedor que recibirá el byte
    /**
     * Estandar UNIX / POSIX
     * 0 = LEER (read)
     * 1 = ESCRITURA (write)
     *  
     * */    
    int pid = fork();


    
    if (pid > 0) {
        // el proceso padre tiene el pid mayor a cero.
        printf("parent: sending message\n");
        close(p[0]);
        write(p[1], &msg, 1);
        pid = wait((int *)0);
        printf("parent: child has finished\n");
    } else if (pid == 0) {
        // el proceso hijo equivale a 0 y -1 si hay un error. 
        read(p[0], &msgre, 1);
        close(p[1]);
        printf("child: %c\n", msgre);
        exit(0);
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
 * 
 * NOTAS: RAPIDAS: 
 * 1. fork() crea un nuevo proceso. 
 * 2. Tanto padre como hijo ejecutan el mismo programa. 
 * 3. Cada proceso con su condicional tendrá resultados distintos. 
 * 4. Cada proceso tiene su estado y espacio de memoria. 
 * 5. Ambos pueden avanzar de forma independiente. 
 * 
 * Algunas veces los mensajes de printf se imprimen 
 * en un orden inesperado debido a la concurrencia 
 * de los procesos. Como dice en el libro: 
 * 
 * "might come out in either order (or even intermixed), 
 * depending on whether the parent or child gets to its printf call first." 
 * 
 */