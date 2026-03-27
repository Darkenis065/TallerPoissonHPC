import os
import json

def load_results():
    if not os.path.exists("results.json"):
        return {}
    with open("results.json", "r") as f:
        return json.load(f)

def format_time(t):
    if t is None:
        return "N/A"
    try:
        return f"{float(t):.6f}"
    except:
        return str(t)

def generate_readme():
    res = load_results()

    content = f"""# Proyecto de Paralelización con OpenMP: Ecuación de Poisson en 2D

## Contexto
Este repositorio contiene la paralelización de la ecuación de Poisson 2D mediante diferencias finitas, implementada en C++ con directivas de OpenMP. Contiene los resultados, scripts de ejecución (Makefile), y códigos fuente para distintas variantes de optimización (parallel for, sections, task, critical, atomic, collapse y sincronizaciones explícitas).

El objetivo es aplicar diferentes directivas y analizar su impacto en el rendimiento y estructura del programa.

---

## Preparación
Resultados de la versión secuencial:
- Tiempo de ejecución: {format_time(res.get('secuencial', {}).get('time', 'N/A'))} segundos
- Número de iteraciones: {res.get('secuencial', {}).get('iters', 'N/A')}
- Tolerancia alcanzada: {res.get('secuencial', {}).get('tol', 'N/A')}
- Número de threads: {res.get('secuencial', {}).get('threads', '1')}

![Solución Serial](imag/solucion_serial.png)

---

## Actividad 1: #pragma omp parallel for
Paralelizar el bucle principal en `solve_poisson`.

Resultados:
- Número de threads usados: {res.get('parallel_for', {}).get('threads', 'N/A')}
- Tiempo de ejecución: {format_time(res.get('parallel_for', {}).get('time', 'N/A'))}
- ¿Hubo diferencia en el número de iteraciones? {'No' if res.get('secuencial', {}).get('iters') == res.get('parallel_for', {}).get('iters') else 'Sí'}

- ¿Por qué es necesaria la cláusula reduction?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

- ¿Hubo mejora de rendimiento?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

![Solución Parallel For](imag/solucion_parallel_for.png)

---

## Actividad 2: collapse(2)
Acelerar anidamiento de bucles.

Resultados:
- Tiempo de ejecución: {format_time(res.get('collapse', {}).get('time', 'N/A'))}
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
- Tiempo de ejecución hasta terminar ambas funciones (o total): {format_time(res.get('sections', {}).get('time', 'N/A'))}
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
- Estrategia schedule(static): {format_time(res.get('sched_static', {}).get('time', 'N/A'))}
- Estrategia schedule(dynamic): {format_time(res.get('sched_dynamic', {}).get('time', 'N/A'))}

![Solución Static](imag/solucion_schedule_static.png)
![Solución Dynamic](imag/solucion_schedule_dynamic.png)

---

## Actividad 5: nowait, barrier, single, critical
Control de sincronización.

Resultados:
- Tiempo con nowait: {format_time(res.get('nowait', {}).get('time', 'N/A'))}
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
  Critical: {format_time(res.get('critical', {}).get('time', 'N/A'))} s
  Atomic: {format_time(res.get('atomic', {}).get('time', 'N/A'))} s
  [COMPLETAR AQUÍ LA REFLEXIÓN]
- ¿En qué casos sería preferible una sobre la otra?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

![Solución Critical](imag/solucion_critical.png)
![Solución Atomic](imag/solucion_atomic.png)

---

## Actividad 7: Exploración con tareas (task)

Conclusión:
- ¿Cómo se compara el rendimiento usando task con respecto a parallel for?
  Task: {format_time(res.get('task', {}).get('time', 'N/A'))} s
  [COMPLETAR AQUÍ LA REFLEXIÓN]
- ¿Qué ventajas y desventajas tiene este enfoque?
  [COMPLETAR AQUÍ LA REFLEXIÓN]

![Solución Task](imag/solucion_task.png)

---

## Actividad Final: Comparación de Estrategias

| Versión | Directiva usada | Tiempo (s) | Iteraciones | Observaciones |
|---------|-----------------|------------|-------------|---------------|
| Secuencial | N/A | {format_time(res.get('secuencial', {}).get('time', 'N/A'))} | {res.get('secuencial', {}).get('iters', 'N/A')} | [COMPLETAR] |
| Paralelo básico | parallel for | {format_time(res.get('parallel_for', {}).get('time', 'N/A'))} | {res.get('parallel_for', {}).get('iters', 'N/A')} | [COMPLETAR] |
| Colapsado de bucles | collapse(2) | {format_time(res.get('collapse', {}).get('time', 'N/A'))} | {res.get('collapse', {}).get('iters', 'N/A')} | [COMPLETAR] |
| Inicialización y fuente en paralelo | sections | {format_time(res.get('sections', {}).get('time', 'N/A'))} | {res.get('sections', {}).get('iters', 'N/A')} | [COMPLETAR] |
| Control explícito + schedule | schedule(static/dynamic) | {format_time(res.get('sched_static', {}).get('time', 'N/A'))} | {res.get('sched_static', {}).get('iters', 'N/A')} | [COMPLETAR] |
| Control de sincronización | nowait/single | {format_time(res.get('nowait', {}).get('time', 'N/A'))} | {res.get('nowait', {}).get('iters', 'N/A')} | [COMPLETAR] |
| Critical | critical | {format_time(res.get('critical', {}).get('time', 'N/A'))} | {res.get('critical', {}).get('iters', 'N/A')} | [COMPLETAR] |
| Atomic | atomic | {format_time(res.get('atomic', {}).get('time', 'N/A'))} | {res.get('atomic', {}).get('iters', 'N/A')} | [COMPLETAR] |
| Tareas (task) | task | {format_time(res.get('task', {}).get('time', 'N/A'))} | {res.get('task', {}).get('iters', 'N/A')} | [COMPLETAR] |

---

## Conclusiones
1. ¿Cuál fue la versión más rápida?
Respuesta: [COMPLETAR AQUÍ LA REFLEXIÓN]

2. ¿Qué directiva es más fácil de usar?
Respuesta: [COMPLETAR AQUÍ LA REFLEXIÓN]

3. ¿Hubo directivas que empeoraron el rendimiento? ¿Por qué?
Respuesta: [COMPLETAR AQUÍ LA REFLEXIÓN]
"""

    with open("README.md", "w") as f:
        f.write(content)
    print("README.md generado con éxito.")

if __name__ == "__main__":
    generate_readme()
