#include "Enut.h"

int main() {
    // Declaración del vector de estructuras (nuestras alcancías)
    ResumenRegion vRegiones[CANT_REGIONES];

    printf("--- TP ENUT 2021: Procesamiento Punto 1 ---\n");

    // 1. Preparar memoria
    inicializar_ALU(vRegiones);

    // 2. Procesar datos (Asegurate que el .csv esté en la misma carpeta)
    procesarEncuesta_ALU("enut2021_base.csv", vRegiones);

    // 3. Mostrar el informe final solicitado
    mostrarResultados_ALU(vRegiones);

    return 0;
}
