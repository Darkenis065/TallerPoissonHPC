#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <chrono>

#ifdef _OPENMP
#include <omp.h>
#endif

const double x0_val = 0.0, xf_val = 1.0;
const double y0_val = 0.0, yf_val = 1.0;
const double e_val = 8.85e-12; // Permitividad eléctrica
const double TOL = 1e-6;

inline void initialize_grid(int M, int N, std::vector<std::vector<double>>& T, std::vector<std::vector<double>>& source, double& h, double& k) {
    h = (xf_val - x0_val) / M;
    k = (yf_val - y0_val) / N;

    T.resize(M + 1, std::vector<double>(N + 1, 0.0));
    source.resize(M + 1, std::vector<double>(N + 1, 0.0));

    // Condiciones de frontera
    for (int j = 0; j <= N; ++j) {
        T[M][j] = 0.0;
        T[0][j] = 0.0;
    }
    for (int i = 0; i <= M; ++i) {
        T[i][0] = 0.0;
        T[i][N] = std::pow(x0_val + i * h, 1.0);
    }
}

inline void poisson_source(int M, int N, std::vector<std::vector<double>>& source, double h, double k) {
    double mu = 0.5, sigma = 0.1;
    for (int i = 0; i <= M; ++i) {
        for (int j = 0; j <= N; ++j) {
            double x = x0_val + i * h;
            double y = y0_val + j * k;
            source[i][j] = std::exp(-((x - mu)*(x - mu) + (y - mu)*(y - mu)) / (2 * sigma * sigma)) / (std::sqrt(2 * M_PI * sigma));

            // Condiciones de contorno para la fuente
            if (i == 0 || i == M || j == 0 || j == N) {
                source[i][j] = 0.0;
            }
        }
    }
}

inline void export_to_file(const std::vector<std::vector<double>>& T, double h, double k, int M, int N, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "No se pudo abrir el archivo para escritura." << std::endl;
        return;
    }
    for (int i = 0; i <= M; ++i) {
        for (int j = 0; j <= N; ++j) {
            double x = x0_val + i * h;
            double y = y0_val + j * k;
            file << x << "\t" << y << "\t" << T[i][j] << "\n";
        }
    }
    file.close();
}

#endif
