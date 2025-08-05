#include <stdio.h>
#include <omp.h>

int main() {
    int suma_hilos = 0;
    int suma_arreglo = 0;
    int arreglo[100];
    int cantidad_pares = 0;
    int i;

    omp_set_num_threads(4); 

    
    #pragma omp parallel
        printf("Hilo %d activo\n", omp_get_thread_num());
        suma_hilos += omp_get_thread_num();

    
    #pragma omp parallel for shared(arreglo)
    for (i = 0; i <= 100; i++) {
        arreglo[i] = i * 2;
    }

    
    #pragma omp parallel for
    for (i = 0; i < 100; i++) {
        suma_arreglo += arreglo[i];
    }

    
    #pragma omp parallel for
    for (i = 0; i < 100; i++) {
        if (arreglo[i] % 2 == 0) {
            cantidad_pares++;
        }
    }

    
    printf("Suma de IDs de hilos: %d\n", suma_hilos);
    printf("Suma de elementos del arreglo: %d\n", suma_arreglo);
    printf("Cantidad de números pares en el arreglo: %d\n", cantidad_pares);

    return 0;
}