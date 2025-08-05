#include <stdio.h>
#include <omp.h>

int main() {
    int suma_hilos = 0;
    int suma_arreglo = 0;
    int arreglo[100];
    int cantidad_pares = 0;
    int i;

    omp_set_num_threads(4); 

    
    #pragma omp parallel reduction(+:suma_hilos)
    {
        int tid = omp_get_thread_num();
        printf("Hilo %d activo\n", tid);
        suma_hilos += tid;
    }

    
    #pragma omp parallel for shared(arreglo)
    for (i = 0; i < 100; i++) {
        arreglo[i] = i * 2;
    }

    
    #pragma omp parallel for reduction(+:suma_arreglo)
    for (i = 0; i < 100; i++) {
        suma_arreglo += arreglo[i];
    }

    
    #pragma omp parallel for reduction(+:cantidad_pares)
    for (int i = 0; i < 100; ++i) {
        if ((arreglo[i] & 1) == 0) {
            cantidad_pares += 1;
        }
    }

    
    printf("Suma de IDs de hilos: %d\n", suma_hilos);
    printf("Suma de elementos del arreglo: %d\n", suma_arreglo);
    printf("Cantidad de números pares en el arreglo: %d\n", cantidad_pares);

    return 0;
}