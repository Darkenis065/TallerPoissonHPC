#include "utils.h"

int solve_poisson_task(std::vector<std::vector<double>>& T, const std::vector<std::vector<double>>& source, int M, int N, double h, double k, double& final_delta) {
    double constante = 1.0 / e_val;
    double delta = 1.0;
    int iterations = 0;
    int block_size = 10; // Tamaño del bloque

    while (delta > TOL) {
        double iter_delta = 0.0;
        #pragma omp parallel
        {
            #pragma omp single
            {
                for (int bi = 1; bi < M; bi += block_size) {
                    for (int bj = 1; bj < N; bj += block_size) {
                        #pragma omp task shared(T, source)
                        {
                            double local_delta = 0.0;
                            for (int i = bi; i < std::min(bi + block_size, M); ++i) {
                                for (int j = bj; j < std::min(bj + block_size, N); ++j) {
                                    double T_new = (
                                        ((T[i + 1][j] + T[i - 1][j]) * k * k) +
                                        ((T[i][j + 1] + T[i][j - 1]) * h * h) -
                                        (constante * source[i][j] * h * h * k * k)) /
                                        (2.0 * (h * h + k * k));

                                    local_delta = std::max(local_delta, std::abs(T_new - T[i][j]));
                                    T[i][j] = T_new;
                                }
                            }
                            #pragma omp critical
                            {
                                iter_delta = std::max(iter_delta, local_delta);
                            }
                        }
                    }
                }
                #pragma omp taskwait
            }
        }
        delta = iter_delta;
        iterations++;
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
    int iterations = solve_poisson_task(T, source, M, N, h, k, final_delta);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    export_to_file(T, h, k, M, N, "data/solucion_task.dat");

        int threads = 1;
    #ifdef _OPENMP
    #pragma omp parallel
    {
        #pragma omp single
        threads = omp_get_num_threads();
    }
    #endif

    std::cout << "OUTPUT_START" << std::endl;
    std::cout << "Strategy: Task" << std::endl;
    std::cout << "Time: " << duration.count() << std::endl;
    std::cout << "Iterations: " << iterations << std::endl;
    std::cout << "Tolerance: " << final_delta << std::endl;
    std::cout << "Threads: " << threads << std::endl;
    std::cout << "OUTPUT_END" << std::endl;

    return 0;
}
