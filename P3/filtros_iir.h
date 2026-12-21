#ifndef FILTROS_IIR_H_
#define FILTROS_IIR_H_

#include "common/multicore_shared_memory.h"

// =========================================================================
// FUNCIONES DE FILTRADO IIR (Parte 1 y Parte 2)
// =========================================================================

// Función Parte 1: Una sección de segundo orden en Forma Directa II
static inline float IIR_DF2_1(float entrada, const float *b, const float *a, float w[3][3]) {
    const int num_coefs = 3;
    w[0][0] = a[0] * entrada + w[0][2] * (-a[2]) + w[0][1] * (-a[1]);
    float ValTot = w[0][0] * b[0] + w[1][1] * b[1] + w[2][2] * b[2];

    int pntro = 0;
    for (int j = 0; j < num_coefs - 1; j++) {
        pntro--;
        if (pntro <= 0) {
            pntro = num_coefs - 1;
        }
        w[0][pntro] = w[0][pntro - 1];
    }

    for (int j = 0; j < num_coefs; j++) {
        w[2][j] = w[1][j];
        w[1][j] = w[0][j];
    }

    return ValTot;
}

// Función Parte 2: N secciones SOS en cascada en Forma Directa II
// Recibe el vector baX de MATLAB (6*orden coeficientes SOS + orden+1 ganancias g)
static inline float IIR_DF2_N(float entrada, const float *ba, float aux[][2], int orden) {
    const float *g = &ba[6 * orden];
    float x = entrada * g[0];

    for (int j = 0; j < orden; j++) {
        int idx = j * 6;
        float y   = ba[idx + 0] * x + aux[j][0];
        aux[j][0] = ba[idx + 1] * x - ba[idx + 4] * y + aux[j][1];
        aux[j][1] = ba[idx + 2] * x - ba[idx + 5] * y;
        x = y * g[j + 1];
    }

    return x;
}

// =========================================================================
// PROCESAMIENTO POR BLOQUE CON SELECCIÓN DE FILTRO POR PULSADORES
// =========================================================================

static inline float filtrar_con_botones(float entrada) {
    static const float ba1[29] = {
        1.0000000000e+00f, 2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.9367772290e+00f, 9.3781475929e-01f,
        1.0000000000e+00f, 2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.9459887019e+00f, 9.4703116682e-01f,
        1.0000000000e+00f, 2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.9632418583e+00f, 9.6429356565e-01f,
        1.0000000000e+00f, 2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.9862505871e+00f, 9.8731462021e-01f,
        2.6222136885e-04f, 2.6222136885e-04f, 2.6222136885e-04f, 2.6222136885e-04f, 1.0000000000e+00f
    };

    static const float ba2[29] = {
        1.0000000000e+00f, 2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.4568929255e+00f, 5.4455524490e-01f,
        1.0000000000e+00f, 2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.6486083658e+00f, 7.7935760079e-01f,
        1.0000000000e+00f, -2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.9331885063e+00f, 9.3459157212e-01f,
        1.0000000000e+00f, -2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.9771745243e+00f, 9.7827325533e-01f,
        1.6164949099e-01f, 1.6164949099e-01f, 1.6164949099e-01f, 1.6164949099e-01f, 1.0000000000e+00f
    };

    static const float ba3[29] = {
        1.0000000000e+00f, -2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.3435020629e+00f, 4.5419615397e-01f,
        1.0000000000e+00f, -2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.4017399331e+00f, 5.1723237045e-01f,
        1.0000000000e+00f, -2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.5237898734e+00f, 6.4933827386e-01f,
        1.0000000000e+00f, -2.0000000000e+00f, 1.0000000000e+00f, 1.0000000000e+00f, -1.7193929142e+00f, 8.6105747953e-01f,
        7.7589693606e-01f, 7.7589693606e-01f, 7.7589693606e-01f, 7.7589693606e-01f, 1.0000000000e+00f
    };

    static float aux[4][2] = {0.0f};
    static int filtro_actual = 0;

    if (multicore_data->sharc_sam_pb_1_pressed) {
        filtro_actual = (filtro_actual + 1) < 2 ? (filtro_actual + 1) : 2;
        multicore_data->sharc_sam_pb_1_pressed = 0;
    }
    if (multicore_data->sharc_sam_pb_2_pressed) {
        filtro_actual = (filtro_actual - 1) > 0 ? (filtro_actual - 1) : 0;
        multicore_data->sharc_sam_pb_2_pressed = 0;
    }

    const float *ptr_ba = (filtro_actual == 0) ? ba1 : ((filtro_actual == 1) ? ba2 : ba3);

    return IIR_DF2_N(entrada, ptr_ba, aux, 4);
}


#endif /* FILTROS_IIR_H_ */
