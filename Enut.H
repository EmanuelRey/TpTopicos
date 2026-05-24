#ifndef ENUT_H_INCLUDED
#define ENUT_H_INCLUDED

#include "globales.h"

// TDA de Entrada: Datos mínimos para el Punto 1
typedef struct
{
    int id;
    double whog;
    double wper;
    int region;
} RegistroENUT_ALU;

// TDA Resumen Punto 1: Alcancía de totales por región
typedef struct
{
    int codigo;
    char nombre[10];
    int cant_registros;
    double sum_whog;
    double sum_wper;
} ResumenRegion;

// Prototipos obligatorios con sufijo _ALU
void inicializar_ALU(ResumenRegion *vReg);
int trozarLinea_ALU(RegistroENUT_ALU *reg, char *linea);
void procesarEncuesta_ALU(const char *path, ResumenRegion *vReg);
void mostrarResultados_ALU(ResumenRegion *vReg);

#endif
