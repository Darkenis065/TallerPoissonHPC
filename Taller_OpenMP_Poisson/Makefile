CXX = g++
CXXFLAGS = -O2 -fopenmp -std=c++11
SRC_DIR = src
BIN_DIR = bin
DATA_DIR = data
IMAG_DIR = imag

BINS = $(BIN_DIR)/poisson_serial $(BIN_DIR)/poisson_parallel_for $(BIN_DIR)/poisson_sections $(BIN_DIR)/poisson_control $(BIN_DIR)/poisson_critical $(BIN_DIR)/poisson_atomic $(BIN_DIR)/poisson_task

all: $(BINS) run parse plot readme

$(BIN_DIR)/%: $(SRC_DIR)/%.cpp $(SRC_DIR)/utils.h
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

run: $(BINS)
	@mkdir -p $(DATA_DIR)
	@rm -f execution.log
	@echo "Ejecutando Secuencial..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_serial | tee -a execution.log
	@echo "Ejecutando Parallel For..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_parallel_for | tee -a execution.log
	@echo "Ejecutando Collapse..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_parallel_for collapse | tee -a execution.log
	@echo "Ejecutando Sections..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_sections | tee -a execution.log
	@echo "Ejecutando Control Static..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_control static | tee -a execution.log
	@echo "Ejecutando Control Dynamic..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_control dynamic | tee -a execution.log
	@echo "Ejecutando Sincronizacion Nowait..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_control static nowait | tee -a execution.log
	@echo "Ejecutando Critical..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_critical | tee -a execution.log
	@echo "Ejecutando Atomic..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_atomic | tee -a execution.log
	@echo "Ejecutando Task..."
	/usr/bin/time -p ./$(BIN_DIR)/poisson_task | tee -a execution.log

parse:
	python3 parse_output.py

plot:
	@mkdir -p $(IMAG_DIR)
	@echo "Generando graficas..."
	python3 plot.py $(DATA_DIR)/solucion_serial.dat $(IMAG_DIR)/solucion_serial.png
	python3 plot.py $(DATA_DIR)/solucion_parallel_for.dat $(IMAG_DIR)/solucion_parallel_for.png
	python3 plot.py $(DATA_DIR)/solucion_collapse.dat $(IMAG_DIR)/solucion_collapse.png
	python3 plot.py $(DATA_DIR)/solucion_sections.dat $(IMAG_DIR)/solucion_sections.png
	python3 plot.py $(DATA_DIR)/solucion_schedule_static.dat $(IMAG_DIR)/solucion_schedule_static.png
	python3 plot.py $(DATA_DIR)/solucion_schedule_dynamic.dat $(IMAG_DIR)/solucion_schedule_dynamic.png
	python3 plot.py $(DATA_DIR)/solucion_nowait.dat $(IMAG_DIR)/solucion_nowait.png
	python3 plot.py $(DATA_DIR)/solucion_critical.dat $(IMAG_DIR)/solucion_critical.png
	python3 plot.py $(DATA_DIR)/solucion_atomic.dat $(IMAG_DIR)/solucion_atomic.png
	python3 plot.py $(DATA_DIR)/solucion_task.dat $(IMAG_DIR)/solucion_task.png

readme:
	python3 generate_readme.py

clean:
	rm -rf $(BIN_DIR)/* $(DATA_DIR)/* $(IMAG_DIR)/* execution.log results.json README.md
