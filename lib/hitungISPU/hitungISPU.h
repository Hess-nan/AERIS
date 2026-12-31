#ifndef HITUNGISPU_H
#define HITUNGISPU_H
#include <Arduino.h>

// Struct untuk PM2.5 dan batas nilai ISPU
struct PolutanData{
    float X[5][2];
    float I_limits[5][2];
};

const PolutanData pm25 = {
    {{0, 15.5}, {15.6, 55.4}, {55.5, 150.4}, {150.5, 250.4}, {250.5, 500}},
    {{0, 50}, {51, 100}, {101, 200}, {201, 300}, {301, 500}}

};

int hitungISPU(float konsentrasiPM25){
    if (konsentrasiPM25 < 0){
        return 0;
    }else if (konsentrasiPM25 > pm25.X[4][1]){
        return 500;
    }

    int idx = 5;
    for (int i = 0; i < 5; i++){
        if (konsentrasiPM25 <= pm25.X[i][1]){
            idx = i;
            break;
        }
    }

    float Xb = pm25.X[idx][0];
    float Xa = pm25.X[idx][1];
    float Ib = pm25.I_limits[idx][0];
    float Ia = pm25.I_limits[idx][1];

    float hasilISPU = ( (Ia - Ib) / (Xa - Xb) ) * (konsentrasiPM25 - Xb) + Ib;
    if (hasilISPU > 500.0) hasilISPU = 500.0;
    
    return round(hasilISPU);
}

const char* ispuFinal(float hasilISPU) {
    if (hasilISPU <= 50) {
        return "Baik";
    } else if (hasilISPU > 50 && hasilISPU <= 100){
        return "Sedang";
    } else if (hasilISPU > 100 && hasilISPU <= 200){
        return "T sehat";
    } else if (hasilISPU > 200 && hasilISPU <= 300) {
        return "ST SEHAT";
    } else {
        return "Bahaya";
    }
}

#endif