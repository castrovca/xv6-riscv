/**
 * Estudio de sistemas operativos, 
 * Tipos primitivos de xv6 -> kernel / types.h
 * Espacio de usuario -> user / user.h  
 *  DEL LIBRO: 
 *  A tick is a notion of time defined by the xv6 kernel, 
 *  namely the time between two interrupts from the timer chip. 
 *  If the user forgets to pass a number of ticks, sleep should print an error message. 
 *      -- Your solution should be in the file user/sleep.c. 
 */

#include "kernel/types.h"   // tipos primitivos, usados por el espacio de usuario. 
#include "user/user.h" // espacio de usuario.

int main(int argc, char *argv[])
{
    if (argc < 2) // si hay menos de dos argumentos 
    {
        printf("uso: sleep <ticks>\n"); // se imprime un mensaje de error
        exit(1); // se indica al kernel la salida con error
    } else {
        printf("sleep: proceso sleep activado\n"); // por debug
        pause(atoi(argv[1])); // atoi convierte de string o char a entero. 
        printf("sleep: proceso terminado\n"); // debug para saber cuando termino.
        exit(0); // se indica al kernel la salida sin errores 
    }

}

/**
 * Xv6 no mide el tiempo en segundos, sino en ticks.
 * Un tick es una noción de tiempo definida por el kernel de xv6, 
 * cuenta cuantas veces el temporizador del hardware interrumpe al procesador.
 * Por lo que el tiempo no se mide en segundos o milisegundos de forma nativa.
 * 
 */