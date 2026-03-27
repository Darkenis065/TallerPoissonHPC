import sys
import json

def parse():
    results = {}
    current_key = None

    with open("execution.log", "r") as f:
        lines = f.readlines()

    in_output = False
    current_data = {}

    for line in lines:
        line = line.strip()
        if line == "OUTPUT_START":
            in_output = True
            current_data = {}
            continue
        if line == "OUTPUT_END":
            in_output = False

            strat = current_data.get("Strategy", "")
            if strat == "Secuencial": key = "secuencial"
            elif strat == "Paralelo basico": key = "parallel_for"
            elif strat == "Colapsado de bucles": key = "collapse"
            elif strat == "Inicializacion y fuente en paralelo": key = "sections"
            elif strat == "Critical": key = "critical"
            elif strat == "Atomic": key = "atomic"
            elif strat == "Task": key = "task"
            elif strat == "Control explicito + schedule":
                sub = current_data.get("Subtype", "")
                if sub == "static": key = "sched_static"
                elif sub == "dynamic": key = "sched_dynamic"
                else: key = "sched"
            elif strat == "Control de sincronizacion":
                key = "nowait"
            else:
                key = "unknown"

            results[key] = {
                "time": current_data.get("Time", "N/A"),
                "iters": current_data.get("Iterations", "N/A"),
                "tol": current_data.get("Tolerance", "N/A"),
                "threads": current_data.get("Threads", "N/A")
            }
            continue

        if in_output and ": " in line:
            parts = line.split(": ", 1)
            current_data[parts[0]] = parts[1]

    with open("results.json", "w") as f:
        json.dump(results, f, indent=4)

if __name__ == "__main__":
    parse()
