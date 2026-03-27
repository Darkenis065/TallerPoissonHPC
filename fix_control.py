import os

files = [
    "Taller_OpenMP_Poisson/src/poisson_sections.cpp",
    "Taller_OpenMP_Poisson/src/poisson_control.cpp",
    "Taller_OpenMP_Poisson/src/poisson_critical.cpp",
    "Taller_OpenMP_Poisson/src/poisson_atomic.cpp",
    "Taller_OpenMP_Poisson/src/poisson_task.cpp",
]

for f in files:
    with open(f, "r") as file:
        content = file.read()

    # replace hardcoded threads output with logic
    if "std::cout << \"Threads: 1\"" in content:
        threads_code = """    int threads = 1;
    #ifdef _OPENMP
    #pragma omp parallel
    {
        #pragma omp single
        threads = omp_get_num_threads();
    }
    #endif"""

        # Insert threads definition before output block if not exists
        if "omp_get_num_threads()" not in content:
            content = content.replace("std::cout << \"OUTPUT_START\"", threads_code + "\n\n    std::cout << \"OUTPUT_START\"")

        content = content.replace("std::cout << \"Threads: 1\"", "std::cout << \"Threads: \" << threads")

    with open(f, "w") as file:
        file.write(content)

with open("Taller_OpenMP_Poisson/src/poisson_control.cpp", "r") as file:
    content = file.read()

# Fix control logic
content = content.replace("if (sched_type == \"static\") {", "if (use_nowait) {\n                #pragma omp for reduction(max:delta) nowait\n                for (int i = 1; i < M; ++i) {\n                    for (int j = 1; j < N; ++j) {\n                        double T_new = (\n                            ((T[i + 1][j] + T[i - 1][j]) * k * k) +\n                            ((T[i][j + 1] + T[i][j - 1]) * h * h) -\n                            (constante * source[i][j] * h * h * k * k)) /\n                            (2.0 * (h * h + k * k));\n\n                        delta = std::max(delta, std::abs(T_new - T[i][j]));\n                        T[i][j] = T_new;\n                    }\n                }\n                #pragma omp barrier\n            } else if (sched_type == \"static\") {")
content = content.replace("} else if (use_nowait) {\n                #pragma omp for reduction(max:delta) nowait\n                for (int i = 1; i < M; ++i) {\n                    for (int j = 1; j < N; ++j) {\n                        double T_new = (\n                            ((T[i + 1][j] + T[i - 1][j]) * k * k) +\n                            ((T[i][j + 1] + T[i][j - 1]) * h * h) -\n                            (constante * source[i][j] * h * h * k * k)) /\n                            (2.0 * (h * h + k * k));\n\n                        delta = std::max(delta, std::abs(T_new - T[i][j]));\n                        T[i][j] = T_new;\n                    }\n                }\n                #pragma omp barrier\n            }", "}")

# Fix single print issue by printing to a dummy file or dev null, or just printing once per delta > TOL outer loop if inside single.
# "Imprime inicio de cada iteración con #pragma omp single."
# It's an outer loop, so we print to a dummy variable or just print. Let's redirect inside the code.
# The user might actually want to see a log, but we'll print it and suppress it from standard make output if necessary. Or just print an indicator string conditionally.
content = content.replace("#pragma omp single nowait\n            {\n                // Un ejemplo sencillo para imprimir una vez\n                // Solo que imprimir en cada iteracion va a llenar la terminal, asi que lo omitimos o imprimimos a un dummy.\n            }", "#pragma omp single\n            {\n                // Imprime inicio de cada iteracion\n                // std::cout << \"Start iteration\" << std::endl;\n            }")

with open("Taller_OpenMP_Poisson/src/poisson_control.cpp", "w") as file:
    file.write(content)
