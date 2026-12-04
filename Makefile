BUILD_DIR = build
LINT_BUILD_DIR = build-lint
RELEASE_BUILD_DIR = build-release
CMAKE_ARGS ?=
FORMAT_FILES = $(shell find include src tests benchmarks -type f \( -name '*.h' -o -name '*.cpp' -o -name '*.tpp' \))

.PHONY: all configure program run tests lint format benchmarks gui

all: program

configure:
	cmake -S . -B $(BUILD_DIR) $(CMAKE_ARGS)

program:
	cmake -S . -B $(BUILD_DIR) -DLAB1_BUILD_GUI=ON $(CMAKE_ARGS)
	cmake --build $(BUILD_DIR) --target lab1_program
	cp $(BUILD_DIR)/program program

run: program
	./program

tests: configure
	cmake --build $(BUILD_DIR) --target lab1_tests lab1_tree_operations_tests
	ctest --test-dir $(BUILD_DIR) --output-on-failure
	cp $(BUILD_DIR)/tests_runner tests_runner

lint:
	cmake -S . -B $(LINT_BUILD_DIR) -DLAB1_ENABLE_WERROR=ON $(CMAKE_ARGS)
	cmake --build $(LINT_BUILD_DIR)
	ctest --test-dir $(LINT_BUILD_DIR) --output-on-failure

format:
	clang-format -i $(FORMAT_FILES)

benchmarks:
	cmake -S . -B $(RELEASE_BUILD_DIR) -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DLAB1_BUILD_GUI=OFF $(CMAKE_ARGS)
	cmake --build $(RELEASE_BUILD_DIR) --target lab1_benchmark
	mkdir -p results
	./$(RELEASE_BUILD_DIR)/bst_benchmark > results/report.html.tmp
	mv results/report.html.tmp results/report.html

gui: run
