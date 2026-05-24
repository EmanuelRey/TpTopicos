#include "Enut.h"

void inicializar_ALU(ResumenRegion *vReg)
{
    char *nombres[] = {"GBA", "PAMPEANA", "NOROESTE", "NORESTE", "CUYO", "PATAGONIA"};
    ResumenRegion *pR = vReg;

    for (int i = 0; i < CANT_REGIONES; i++, pR++)
    {
        pR->codigo = i + 1;
        strcpy(pR->nombre, *(nombres + i)); // Acceso por puntero al vector de strings
        pR->cant_registros = 0;
        pR->sum_whog = 0;
        pR->sum_wper = 0;
    }
}

int trozarLinea_ALU(RegistroENUT_ALU *reg, char *linea)
{
    char *dir;
    char *pActual = linea;

    // --- PROCESO DE TROZADO (De izquierda a derecha) ---

    // 1. Extraer ID (Primer campo)
    // Buscamos el primer separador desde el inicio
    if (!(dir = strchr(pActual, SEPARADOR))) return ERROR;
    *dir = '\0'; // Cortamos la cadena para aislar el ID
    reg->id = atoi(pActual);
    pActual = dir + 1; // Avanzamos el puntero al inicio del siguiente campo [7]

    // 2. Extraer WHOG
    if (!(dir = strchr(pActual, SEPARADOR))) return ERROR;
    *dir = '\0';
    reg->whog = atof(pActual);
    pActual = dir + 1;

    // 3. Extraer WPER
    if (!(dir = strchr(pActual, SEPARADOR))) return ERROR;
    *dir = '\0';
    reg->wper = atof(pActual);
    pActual = dir + 1;

    // 4. Extraer REGION
    // Para el último campo que nos interesa, buscamos el siguiente separador
    // o el final de línea si fuera el último dato absoluto.
    if (!(dir = strchr(pActual, SEPARADOR))) return ERROR;
    *dir = '\0';
    reg->region = atoi(pActual);

    return EXITO;
}

void procesarEncuesta_ALU(const char *path, ResumenRegion *vReg)
{
    FILE *arch = fopen(path, "rt");
    if (!arch)
    {
        perror("Error al abrir el archivo");
        return;
    }

    char linea[MAX_LINEA];
    RegistroENUT_ALU reg;

    // Descarte de cabecera (primera línea con comillas) [10]
    fgets(linea, MAX_LINEA, arch);

    // Bucle de Oro: Un solo recorrido para máxima eficiencia [1]
    while (fgets(linea, MAX_LINEA, arch))
    {
        if (trozarLinea_ALU(&reg, linea) == EXITO)
        {
            // Validación de seguridad para el índice
            if (reg.region >= 1 && reg.region <= CANT_REGIONES)
            {
                // Posicionamiento por aritmética: Puntero base + desplazamiento
                ResumenRegion *pR = vReg + (reg.region - 1);
                pR->cant_registros++;
                pR->sum_whog += reg.whog;
                pR->sum_wper += reg.wper;
            }
        }
    }
    fclose(arch);
}

void mostrarResultados_ALU(ResumenRegion *vReg)
{
    printf("\n%-7s %-12s %-15s %-15s %-12s\n", "REGION", "REGISTROS", "HOGARES_EST", "PERSONAS_EST", "NOMBRE");
    printf("--------------------------------------------------------------------------\n");
    ResumenRegion *pR = vReg;
    for (int i = 0; i < CANT_REGIONES; i++, pR++)
    {
        printf("%-7d %-12d %-15.0f %-15.0f %-12s\n",
               pR->codigo, pR->cant_registros, pR->sum_whog, pR->sum_wper, pR->nombre);
    }
}
