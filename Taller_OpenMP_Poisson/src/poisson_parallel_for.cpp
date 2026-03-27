#include "utils.h"

int solve_poisson_parallel_for(std::vector<std::vector<double>>& T, const std::vector<std::vector<double>>& source, int M, int N, double h, double k, double& final_delta, bool collapse2) {
    double constante = 1.0 / e_val;
    double delta = 1.0;
    int iterations = 0;

    while (delta > TOL) {
        delta = 0.0;
        if (collapse2) {
            #pragma omp parallel for collapse(2) reduction(max:delta)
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
        } else {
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
        }
        iterations++;
    }
    final_delta = delta;
    return iterations;
}

int main(int argc, char* argv[]) {
    int M = 50, N = 50;
    double h, k;
    std::vector<std::vector<double>> T, source;

    bool collapse2 = false;
    if (argc > 1 && std::string(argv[1]) == "collapse") {
        collapse2 = true;
    }

    initialize_grid(M, N, T, source, h, k);
    poisson_source(M, N, source, h, k);

    double final_delta = 0.0;

    auto start = std::chrono::high_resolution_clock::now();
    int iterations = solve_poisson_parallel_for(T, source, M, N, h, k, final_delta, collapse2);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    int threads = 1;
    #ifdef _OPENMP
    #pragma omp parallel
    {
        #pragma omp single
        threads = omp_get_num_threads();
    }
    #endif

    std::string strategy = collapse2 ? "Colapsado de bucles" : "Paralelo basico";
    std::string filename = collapse2 ? "data/solucion_collapse.dat" : "data/solucion_parallel_for.dat";
    export_to_file(T, h, k, M, N, filename);

    std::cout << "OUTPUT_START" << std::endl;
    std::cout << "Strategy: " << strategy << std::endl;
    std::cout << "Time: " << duration.count() << std::endl;
    std::cout << "Iterations: " << iterations << std::endl;
    std::cout << "Tolerance: " << final_delta << std::endl;
    std::cout << "Threads: " << threads << std::endl;
    std::cout << "OUTPUT_END" << std::endl;

    return 0;
}
