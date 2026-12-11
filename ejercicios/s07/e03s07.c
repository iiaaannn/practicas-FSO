#include <stdio.h>
#include <semaphore.h>
#include <pthread.h>

/*
    En la salida de este programa puede que varíe el orden de los hilos pero NO debe varíar el orden
    en el que sale "siguiente_id". El semáforo lo que garantiza es que los hilos no accedan todos a la
    vez al recurso compartido a la vez, no el orden de los hilos.
*/

int siguiente_id = 1;
sem_t mutex;

void *funcionHilo(void *arg) {
    int identificador = *(int *) arg;
    int id;
    // SECCION CRITICA
    for (int i = 0; i < 5; i++) {
        sem_wait(&mutex); // operacion P : acceso excluyente
        id = siguiente_id;
        siguiente_id++;
        printf("Hilo %d, mensaje numero %d\n", identificador, id);
        sem_post(&mutex); // operacion V : liberamos el semaforo
    }
    // SALIMOS DE LA SECCION CRITICA
    
    pthread_exit(NULL);
}

int main() {
    sem_init(&mutex, 0, 1);

    pthread_t hilos[4]; // creamos un array de 4 hilos
    int indice_hilos[4];

    for (int i = 0; i < 4; i++) {
        indice_hilos[i] = i;
    }

    for (int i = 0; i < 4; i++) {
        pthread_create(&hilos[indice_hilos[i]], NULL, funcionHilo, &indice_hilos[i]);
    }
    // sem_wait(&mutex); // esperamos a que nos den el listo -> esto NO se hace. Main se queda con el permiso 1 del 
    // semaforo y al no hacer nunca sem_post() se queda colgado y no hace nada

    for (int i = 0; i < 4; i++) {
        pthread_join(hilos[indice_hilos[i]], NULL);
    }
    sem_destroy(&mutex);
}