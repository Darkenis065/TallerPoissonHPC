#include "utils.h"

int solve_poisson_critical(std::vector<std::vector<double>>& T, const std::vector<std::vector<double>>& source, int M, int N, double h, double k, double& final_delta) {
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

        #pragma omp parallel
        {
            #pragma omp single
            {
                #pragma omp critical
                {
                    iterations++;
                }
            }
        }
    }
    final_delta = delta;
    return iterations;
}

int main() {
    int M = 50, N = 50;
    double h, k;
    std::vector<std::vector<double>> T, source;

    initialize_grid(M, N, T, source, h, k);
    poisson_source(M, N, source, h, k);

    double final_delta = 0.0;

    auto start = std::chrono::high_resolution_clock::now();
    int iterations = solve_poisson_critical(T, source, M, N, h, k, final_delta);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    export_to_file(T, h, k, M, N, "data/solucion_critical.dat");

        int threads = 1;
    #ifdef _OPENMP
    #pragma omp parallel
    {
        #pragma omp single
        threads = omp_get_num_threads();
    }
    #endif

    std::cout << "OUTPUT_START" << std::endl;
    std::cout << "Strategy: Critical" << std::endl;
    std::cout << "Time: " << duration.count() << std::endl;
    std::cout << "Iterations: " << iterations << std::endl;
    std::cout << "Tolerance: " << final_delta << std::endl;
    std::cout << "Threads: " << threads << std::endl;
    std::cout << "OUTPUT_END" << std::endl;

    return 0;
}
