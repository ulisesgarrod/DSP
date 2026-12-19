#ifndef MIS_FILTROS_H
#define MIS_FILTROS_H

#include "out_imp.h" // Necesario para obtener los coeficientes 'h' y el tamaño 'N'

// 1. Filtro paso bajo simple de primer orden (media de 2 muestras)
static inline float aplicar_filtro_paso_bajo(float muestra_actual) {
    static float ValAnt = 0.0f;
    
    float salida = 0.5f * (muestra_actual + ValAnt);
    ValAnt = muestra_actual;
    
    return salida;
}

// 2. Filtro CIC (media móvil) de 10 coeficientes
static inline float aplicar_filtro_cic_10(float muestra_actual) {
    static int pntro = 0;
    static float buffer[9] = {0.0f};
    
    float ValTot = muestra_actual;
    for (int j = 0; j < 9; j++) {
        ValTot += buffer[j];
    }
    
    float salida = 0.1f * ValTot;
    
    buffer[pntro] = muestra_actual;
    pntro = (pntro + 1) % 9;
    
    return salida;
}

// 3. Filtro FIR de 51 coeficientes
static inline float aplicar_filtro_fir_51(float muestra_actual) {
    const float *fir = h;
    static int pntro = 0;
    static float buffer[N - 1] = {0.0f};
    
    float ValTot = fir[0] * muestra_actual;
    int pntro_fir = pntro;
    
    for (int j = 0; j < N - 1; j++) {
        pntro_fir--;
        if (pntro_fir < 0) {
            pntro_fir = N - 2;
        }
        ValTot += fir[pntro_fir] * buffer[j];
    }
    
    buffer[pntro] = muestra_actual;
    pntro = (pntro + 1) % (N - 1);
    
    return ValTot;
}

#endif // MIS_FILTROS_H
