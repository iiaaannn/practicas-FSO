#include <stdio.h>
#include <pthread.h>

/*
    En general, para no volver a cometer el error que he tenido, cuando 
    nos pidan lanzar varios hilos, por ejemplo N, y queremos que cada
    hilo reciba una estructura del tipo que sea, debemos crear N estructuras
    y N hilos, esto se consigue con arrays de estructuras y de hilos (como
    se ve en el main)
*/

typedef struct {
    int id;
    int repeticiones;
} estructura_para_hilo;

void *funcionHilo(void *arg) {
    estructura_para_hilo *p = NULL;
    p = (estructura_para_hilo *) arg;

    for (int i = 0; i < p->repeticiones; i++) {
        fprintf(stdout, "soy el hilo %d, repeticion %d\n", p->id, i);
    }

    pthread_exit(NULL);
}

int main() {
    int I[3];
    int reps = 3;
    //pthread_t hilo; -> hay que declarar un array de hilos
    pthread_t hilos[3];
    estructura_para_hilo estructuras[3]; // hay que declarar un array de estructuras
    for (int i = 0; i < 3; i++) {
        I[i] = i;
    }

    for (int i = 0; i < 3; i++) {
        estructuras[i].id = i;
        estructuras[i].repeticiones = reps;
        pthread_create(&hilos[i], NULL, funcionHilo, (void *) &estructuras[i]);
        reps++;
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(hilos[I[i]], NULL);
    }

    return 0;
}