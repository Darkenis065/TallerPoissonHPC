#include "utils.h"

int solve_poisson_control(std::vector<std::vector<double>>& T, const std::vector<std::vector<double>>& source, int M, int N, double h, double k, double& final_delta, std::string sched_type, bool use_nowait) {
    double constante = 1.0 / e_val;
    double delta = 1.0;
    int iterations = 0;

    // Actividad 4: #pragma omp parallel { #pragma omp for ... }
    // Actividad 5: schedule(static|dynamic), nowait, single, critical

    while (delta > TOL) {
        delta = 0.0;
        #pragma omp parallel
        {
            #pragma omp single
            {
                // Imprime inicio de cada iteracion
                // std::cout << "Start iteration" << std::endl;
            }

            // Actividad 5: simulamos un dummy critical, no hace mucho aqui salvo ralentizar, que es la intencion
            #pragma omp critical
            {
                int a = 0; a++;
            }

            if (use_nowait) {
                #pragma omp for reduction(max:delta) nowait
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
                #pragma omp barrier
            } else if (sched_type == "static") {
                #pragma omp for schedule(static) reduction(max:delta)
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
            } else if (sched_type == "dynamic") {
                #pragma omp for schedule(dynamic) reduction(max:delta)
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

    std::string sched_type = "static";
    bool use_nowait = false;

    if (argc > 1) sched_type = argv[1];
    if (argc > 2 && std::string(argv[2]) == "nowait") use_nowait = true;

    initialize_grid(M, N, T, source, h, k);
    poisson_source(M, N, source, h, k);

    double final_delta = 0.0;

    auto start = std::chrono::high_resolution_clock::now();
    int iterations = solve_poisson_control(T, source, M, N, h, k, final_delta, sched_type, use_nowait);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    std::string strategy = use_nowait ? "Control de sincronizacion" : "Control explicito + schedule";
    std::string filename = use_nowait ? "data/solucion_nowait.dat" : "data/solucion_schedule_" + sched_type + ".dat";
    export_to_file(T, h, k, M, N, filename);

        int threads = 1;
    #ifdef _OPENMP
    #pragma omp parallel
    {
        #pragma omp single
        threads = omp_get_num_threads();
    }
    #endif

    std::cout << "OUTPUT_START" << std::endl;
    std::cout << "Strategy: " << strategy << std::endl;
    std::cout << "Subtype: " << sched_type << (use_nowait ? "_nowait" : "") << std::endl;
    std::cout << "Time: " << duration.count() << std::endl;
    std::cout << "Iterations: " << iterations << std::endl;
    std::cout << "Tolerance: " << final_delta << std::endl;
    std::cout << "Threads: " << threads << std::endl;
    std::cout << "OUTPUT_END" << std::endl;

    return 0;
}
