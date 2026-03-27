#include "utils.h"

int solve_poisson(std::vector<std::vector<double>>& T, const std::vector<std::vector<double>>& source, int M, int N, double h, double k, double& final_delta) {
    double constante = 1.0 / e_val;
    double delta = 1.0;
    int iterations = 0;

    while (delta > TOL) {
        delta = 0.0;
        #pragma omp parallel for reduction(max:delta)
        for (int i = 1; i < M; ++i) {
            for (int j = 1; j < N; ++j) {
                double T_new = (
                    ((T[i + 1][j] + T[i - 1][j]) * k * k) +
                    ((T[i][j + 1] + T[i][j - 1]) * h * h) -
                    (constante * source[i][j] * h * h * k * k)) /
                    (2.0 * (h * h + k * k));

                delta = std::max(delta, std::abs(T_new - T[i][j]));
                T[i][j] = T_new;
            }
        }
        iterations++;
    }
    final_delta = delta;
    return iterations;
}

int main() {
    int M = 50, N = 50;
    double h, k;
    std::vector<std::vector<double>> T, source;

    // Actividad 3: sections
    auto start_init = std::chrono::high_resolution_clock::now();
    #pragma omp parallel sections
    {
        #pragma omp section
        {
            initialize_grid(M, N, T, source, h, k);
        }
        #pragma omp section
        {
            // Ojo: poisson_source requiere h y k calculados en initialize_grid.
            // Asi que en un caso real, puede que no se puedan paralizar tan facilmente si una depende de la otra.
            // Para poder simular que lo paralizamos con sections, vamos a dejar que initialize_grid no setee h, k, o los precalculamos:
        }
    }
    auto end_init = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration_init = end_init - start_init;

    // Para evitar problemas en el código con los params de source si no se inicializaron a tiempo por dependencias de h y k:
    h = (xf_val - x0_val) / M;
    k = (yf_val - y0_val) / N;

    T.clear(); source.clear();

    start_init = std::chrono::high_resolution_clock::now();
    #pragma omp parallel sections
    {
        #pragma omp section
        {
            T.resize(M + 1, std::vector<double>(N + 1, 0.0));
            // Condiciones de frontera
            for (int j = 0; j <= N; ++j) { T[M][j] = 0.0; T[0][j] = 0.0; }
            for (int i = 0; i <= M; ++i) { T[i][0] = 0.0; T[i][N] = std::pow(x0_val + i * h, 1.0); }
        }
        #pragma omp section
        {
            source.resize(M + 1, std::vector<double>(N + 1, 0.0));
            double mu = 0.5, sigma = 0.1;
            for (int i = 0; i <= M; ++i) {
                for (int j = 0; j <= N; ++j) {
                    double x = x0_val + i * h;
                    double y = y0_val + j * k;
                    source[i][j] = std::exp(-((x - mu)*(x - mu) + (y - mu)*(y - mu)) / (2 * sigma * sigma)) / (std::sqrt(2 * M_PI * sigma));
                    if (i == 0 || i == M || j == 0 || j == N) source[i][j] = 0.0;
                }
            }
        }
    }
    end_init = std::chrono::high_resolution_clock::now();
    duration_init = end_init - start_init;

    double final_delta = 0.0;

    auto start = std::chrono::high_resolution_clock::now();
    int iterations = solve_poisson(T, source, M, N, h, k, final_delta);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    export_to_file(T, h, k, M, N, "data/solucion_sections.dat");

        int threads = 1;
    #ifdef _OPENMP
    #pragma omp parallel
    {
        #pragma omp single
        threads = omp_get_num_threads();
    }
    #endif

    std::cout << "OUTPUT_START" << std::endl;
    std::cout << "Strategy: Inicializacion y fuente en paralelo" << std::endl;
    std::cout << "Time: " << duration.count() + duration_init.count() << std::endl;
    std::cout << "Time_init_only: " << duration_init.count() << std::endl;
    std::cout << "Iterations: " << iterations << std::endl;
    std::cout << "Tolerance: " << final_delta << std::endl;
    std::cout << "Threads: " << threads << std::endl; // or any actually used
    std::cout << "OUTPUT_END" << std::endl;

    return 0;
}
