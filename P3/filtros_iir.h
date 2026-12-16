#ifndef FILTROS_IIR_H_
#define FILTROS_IIR_H_

// =========================================================================
// FUNCIONES DE FILTRADO IIR (Parte 1 y Parte 2)
// =========================================================================

// Función Parte 1: Una sección de segundo orden en Forma Directa II
float IIR_DF2_1(float entrada, const float *b, const float *a, float w[3][3]) {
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
float IIR_DF2_N(float entrada, const float *ba, float aux[][2], int orden) {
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

#endif /* FILTROS_IIR_H_ */
