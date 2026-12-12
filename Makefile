BUILD_DIR = build
LINT_BUILD_DIR = build-lint
RELEASE_BUILD_DIR = build-release
CMAKE_ARGS ?=
LAB ?= lab1
FORMAT_FILES = main.cpp $(shell find common lab1 lab2 -type f \( -name '*.h' -o -name '*.cpp' -o -name '*.tpp' \))

.PHONY: all configure program run tests lint format benchmarks gui

all: program

configure:
	cmake -S . -B $(BUILD_DIR) $(CMAKE_ARGS)

program:
	cmake -S . -B $(BUILD_DIR) -DLAB1_BUILD_GUI=ON $(CMAKE_ARGS)
	cmake --build $(BUILD_DIR) --target labs_program
	cp $(BUILD_DIR)/program program

run: program
	./program $(LAB)

tests:
	cmake -S . -B $(BUILD_DIR) -DLAB1_BUILD_GUI=OFF $(CMAKE_ARGS)
	cmake --build $(BUILD_DIR) --target lab1_tests lab2_tests
	ctest --test-dir $(BUILD_DIR) --output-on-failure

lint:
	cmake -S . -B $(LINT_BUILD_DIR) -DLAB1_ENABLE_WERROR=ON $(CMAKE_ARGS)
	cmake --build $(LINT_BUILD_DIR)
	ctest --test-dir $(LINT_BUILD_DIR) --output-on-failure

format:
	clang-format -i $(FORMAT_FILES)

benchmarks:
	cmake -S . -B $(RELEASE_BUILD_DIR) -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DLAB1_BUILD_GUI=OFF $(CMAKE_ARGS)
	cmake --build $(RELEASE_BUILD_DIR) --target lab1_benchmark lab2_benchmark
	mkdir -p results
	cd lab1 && "$(abspath $(RELEASE_BUILD_DIR))/lab1/bst_benchmark" > ../results/report.html.tmp
	mv results/report.html.tmp results/report.html
	./$(RELEASE_BUILD_DIR)/lab2/index_benchmark > results/index.txt.tmp
	mv results/index.txt.tmp results/index.txt

gui: run
