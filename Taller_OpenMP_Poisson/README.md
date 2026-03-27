# Proyecto de Paralelización con OpenMP: Ecuación de Poisson en 2D

## Contexto
Este repositorio contiene la paralelización de la ecuación de Poisson 2D mediante diferencias finitas, implementada en C++ con directivas de OpenMP. Contiene los resultados, scripts de ejecución (Makefile), y códigos fuente para distintas variantes de optimización (parallel for, sections, task, critical, atomic, collapse y sincronizaciones explícitas).

El objetivo es aplicar diferentes directivas y analizar su impacto en el rendimiento y estructura del programa.

---

## Preparación
Resultados de la versión secuencial:
- Tiempo de ejecución: 0.228636 segundos
- Número de iteraciones: 7609
- Tolerancia alcanzada: 9.53674e-07
- Número de threads: 1

![Solución Serial](imag/solucion_serial.png)

---

## Actividad 1: #pragma omp parallel for
Paralelizar el bucle principal en `solve_poisson`.

Resultados:
- Número de threads usados: 4
- Tiempo de ejecución: 0.086227
- ¿Hubo diferencia en el número de iteraciones? Sí

- ¿Por qué es necesaria la cláusula reduction?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

- ¿Hubo mejora de rendimiento?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

![Solución Parallel For](imag/solucion_parallel_for.png)

---

## Actividad 2: collapse(2)
Acelerar anidamiento de bucles.

Resultados:
- Tiempo de ejecución: 0.086201
- ¿Mejoró respecto a la versión anterior? [COMPLETAR SÍ/NO]

Reflexión:
- ¿Qué hace collapse(2)?
  [COMPLETAR AQUÍ LA REFLEXIÓN]
- ¿Es siempre recomendable su uso?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

![Solución Collapse](imag/solucion_collapse.png)

---

## Actividad 3: sections
Ejecutar funciones independientes en paralelo.

Resultados:
- Tiempo de ejecución hasta terminar ambas funciones (o total): 0.078578
- ¿Tuviste que reordenar las funciones? ¿Por qué?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

Reflexión:
- ¿Vale la pena paralelizar funciones tan rápidas?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

![Solución Sections](imag/solucion_sections.png)

---

## Actividad 4: parallel y for separados
Controlar la región paralela.

Resultados de tiempo:
- Estrategia schedule(static): 0.103249
- Estrategia schedule(dynamic): 0.303566

![Solución Static](imag/solucion_schedule_static.png)
![Solución Dynamic](imag/solucion_schedule_dynamic.png)

---

## Actividad 5: nowait, barrier, single, critical
Control de sincronización.

Resultados:
- Tiempo con nowait: 0.100767
- ¿Hubo cambio con respecto al uso por defecto?
  [COMPLETAR AQUÍ LA REFLEXIÓN]
- ¿Dónde colocaste la directiva single y por qué?
  [COMPLETAR AQUÍ LA REFLEXIÓN]
- ¿critical ralentizó la ejecución? ¿En qué contexto sería útil?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

![Solución Nowait](imag/solucion_nowait.png)

---

## Actividad 6: Contar el número de iteraciones con acceso compartido

Conclusiones:
- ¿Qué diferencias observas en el rendimiento entre usar critical y atomic?
  Critical: 0.097119 s
  Atomic: 0.108501 s
  [COMPLETAR AQUÍ LA REFLEXIÓN]
- ¿En qué casos sería preferible una sobre la otra?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

![Solución Critical](imag/solucion_critical.png)
![Solución Atomic](imag/solucion_atomic.png)

---

## Actividad 7: Exploración con tareas (task)

Conclusión:
- ¿Cómo se compara el rendimiento usando task con respecto a parallel for?
  Task: 0.343056 s
  [COMPLETAR AQUÍ LA REFLEXIÓN]
- ¿Qué ventajas y desventajas tiene este enfoque?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

![Solución Task](imag/solucion_task.png)

---

## Actividad Final: Comparación de Estrategias

| Versión | Directiva usada | Tiempo (s) | Iteraciones | Observaciones |
|---------|-----------------|------------|-------------|---------------|
| Secuencial | N/A | 0.228636 | 7609 | [COMPLETAR] |
| Paralelo básico | parallel for | 0.086227 | 7611 | [COMPLETAR] |
| Colapsado de bucles | collapse(2) | 0.086201 | 7623 | [COMPLETAR] |
| Inicialización y fuente en paralelo | sections | 0.078578 | 7623 | [COMPLETAR] |
| Control explícito + schedule | schedule(static/dynamic) | 0.103249 | 7623 | [COMPLETAR] |
| Control de sincronización | nowait/single | 0.100767 | 7623 | [COMPLETAR] |
| Critical | critical | 0.097119 | 7608 | [COMPLETAR] |
| Atomic | atomic | 0.108501 | 7623 | [COMPLETAR] |
| Tareas (task) | task | 0.343056 | 7624 | [COMPLETAR] |

---

## Conclusiones
1. ¿Cuál fue la versión más rápida?
Respuesta: [COMPLETAR AQUÍ LA REFLEXIÓN]

2. ¿Qué directiva es más fácil de usar?
Respuesta: [COMPLETAR AQUÍ LA REFLEXIÓN]

3. ¿Hubo directivas que empeoraron el rendimiento? ¿Por qué?
Respuesta: [COMPLETAR AQUÍ LA REFLEXIÓN]
