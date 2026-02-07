CFLAGS = -Wall -Wextra -Werror -std=c11
TEST_CFLAGS = -Wall -Wextra -std=c11 -Wno-format $(shell pkg-config --cflags check)
TEST_LDLIBS = $(shell pkg-config --libs check)

SRC_DIR = CORE
TST_DIR = TESTS
OBJ_DIR = build

SOURCES = $(wildcard $(SRC_DIR)/s21_*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
GCOV_OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/gcov/%.o)

all: s21_matrix.a

s21_matrix.a: $(OBJECTS)
	@ar rcs $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	@gcc $(CFLAGS) -c $< -o $@

s21_matrix_report.a: $(GCOV_OBJECTS)
	@ar rcs $@ $^

$(OBJ_DIR)/gcov/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	@gcc $(CFLAGS) -fprofile-arcs -ftest-coverage -c $< -o $@

test: s21_matrix_report.a
	@gcc $(TEST_CFLAGS) $(TST_DIR)/*.c s21_matrix_report.a $(TEST_LDLIBS) -lgcov -o test_biblio
	@./test_biblio

test_linux: s21_matrix_report.a
	@gcc $(TEST_CFLAGS) -Wno-restrict $(TST_DIR)/*.c s21_matrix_report.a -lcheck -lsubunit -lm -pthread -lrt -lgcov -o test_biblio
	@./test_biblio

gcov_report: test
	@mkdir -p $(OBJ_DIR)/coverage
	@gcovr -r . --object-directory $(OBJ_DIR) --filter="CORE/.*s21_.*" --html --html-details --delete -o $(OBJ_DIR)/coverage/coverage.html
	@open $(OBJ_DIR)/coverage/coverage.html 2>/dev/null || xdg-open $(OBJ_DIR)/coverage/coverage.html || true

leaks_test: s21_matrix.a
	@gcc -std=c11 $(TST_DIR)/*.c s21_matrix.a $(TEST_LDLIBS) -o test_leaks
	@leaks -atExit -- ./test_leaks

VALGRIND_FLAGS = --leak-check=full --track-origins=yes --error-exitcode=1
valgrind_test: s21_matrix.a
	@gcc $(TEST_CFLAGS) $(TST_DIR)/*.c s21_matrix.a $(TEST_LDLIBS) -o test_valgrind
	@valgrind $(VALGRIND_FLAGS) ./test_valgrind

format:
	find . -name "*.c" -o -name "*.h" | xargs clang-format -i

format_check:
	find . -name "*.c" -o -name "*.h" | xargs clang-format -n

clean:
	@rm -rf $(OBJ_DIR)
	@rm -f s21_matrix.a s21_matrix_report.a test_biblio test_leaks test_valgrind

rebuild: clean all
