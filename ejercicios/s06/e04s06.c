#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

/*
    En la primera versión del programa (sin el pthread_join() de la linea 25),
    el hilo principal finalizaba sin esperar a que el hilo creado mediante
    pthread_create() terminase, lo que generaba una finalización abrupta 
    de todos los hilos creados por el principal. En cambio, en la segunda
    versión del programa (donde SI existe pthread_join()), el hilo
    principal espera a que terminen los otros hilos, por lo que si que se
    ve el mensaje "Hilo finalizado correctamente"
*/

void *funcionHilo(void *args) {
    sleep(2);
    fprintf(stdout, "Hilo finalizado correctamente\n");
    pthread_exit(NULL);
}

int main() {
    pthread_t hilo;

    pthread_create(&hilo, NULL, funcionHilo, NULL);
    pthread_join(hilo, NULL);
    return 0;
}