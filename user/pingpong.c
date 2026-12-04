#include "kernel/types.h"   // tipos primitivos, usados por el espacio de usuario y el programa.
#include "user/user.h" // espacio de usuario.


int main(int argc, char *argv[])
{

    int p2c[2]; 
    int c2p[2]; 

    pipe(p2c); // padre a hijo
    pipe(c2p); // hijo a padre
    
    
    int pid = fork();
    

    if(pid > 0) {
        int N; // número de intercambios

        close(p2c[0]); // el padre no lee de p2c
        close(c2p[1]); // el padre no escribe en c2p

        if(!argv[1]) {
            fprintf(2, "Usando default (10000 intercambios)\n");
            N = 10000; // valor por defecto si no se proporciona un argumento
        } else {
            N = atoi(argv[1]); // obtener el número de intercambios desde los argumentos de línea de comandos
            fprintf(1, "Usando %d intercambios\n", N);
        }

        int startTime = uptime(); // obtener el tiempo de inicio

        for(int i = 0; i < N; i++) {
            char b = 'b';
            write(p2c[1], &b, 1);
            read(c2p[0], &b, 1);
        }
        int stopTime = uptime(); // obtener el tiempo al terminar
        int elapsedTime = stopTime - startTime; // calcular el tiempo transcurrido

        fprintf(1, "Tiempo transcurrido: %d ticks\n", elapsedTime);

         //evitar division por cero en caso de que el tiempo transcurrido sea cero
        if (elapsedTime > 0) {
            int intercambiosPorSegundo = (N*10) / elapsedTime; // calcular el número de intercambios por segundo
            fprintf(1, "Intercambios por segundo: %d\n", intercambiosPorSegundo);

        }


        close(p2c[1]); // envia EOF al hijo cerrando el extremo de escritura del pipe p2c
        close(c2p[0]); // ya no tendrá mas lecturas del pipe c2p

        wait(0); // espera a que el hijo termine
    } else if (pid == 0) { 
        char b;
        close(p2c[1]); // el hijo no escribe en p2c
        close(c2p[0]); // el hijo no lee de c2p

        while(read(p2c[0], &b, 1) > 0) {
            write(c2p[1], &b, 1);
        }

        close(p2c[0]); // recibimos EOF del padre, cerramos el extremo de lectura del pipe p2c
        close(c2p[1]); // ya no se enviará más bytes al padre. 

        exit(0);
    } else {
        // si el fork() falla, se imprime un mensaje de error y se termina el programa
        fprintf(2, "fork failed\n");
        exit(1);
    }

    exit(0);
    // siempre asegurarse de liberar los recursos al completar el programa sea cual sea el resultado. 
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
 * EJERCICIO TERMINADO 3/12/2026 
 * 
 */