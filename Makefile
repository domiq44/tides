CC = cc
CLANG_FORMAT = clang-format
PRETTIER = npm run format --prefix .
PRETTIER_CHECK = npm run format:check --prefix .
CLANG_TIDY = clang-tidy
CPPCHECK = cppcheck
CFLAGS = -Wall -Wextra -std=c11 -g -Iinclude -Itests/support
SRCDIR = src
INCDIR = include
TESTDIR = tests
WEB_DIR = web
BUILDDIR = build

TARGET = $(BUILDDIR)/tides
TEST_TARGET = $(BUILDDIR)/run_tests
EVAL_TARGET = $(BUILDDIR)/tides_eval
HTML_TARGET = $(BUILDDIR)/tides_html

SRCS = $(SRCDIR)/main.c $(SRCDIR)/date.c $(SRCDIR)/moon.c $(SRCDIR)/solar.c $(SRCDIR)/location.c $(SRCDIR)/tide.c $(SRCDIR)/coefficient.c $(SRCDIR)/tide_calculator.c $(SRCDIR)/evaluation.c $(SRCDIR)/html_report.c $(SRCDIR)/html_template.c $(SRCDIR)/utils.c
EVAL_SRCS = $(SRCDIR)/evaluation_cli.c $(SRCDIR)/evaluation_main.c $(filter-out $(SRCDIR)/main.c,$(SRCS))
HTML_SRCS = $(SRCDIR)/html_report_cli.c $(SRCDIR)/html_report_main.c $(filter-out $(SRCDIR)/main.c,$(SRCS))
TEST_SRCS = $(TESTDIR)/run_tests.c $(TESTDIR)/test_date.c $(TESTDIR)/test_moon.c $(TESTDIR)/test_solar.c $(TESTDIR)/test_location.c $(TESTDIR)/test_coefficient.c $(TESTDIR)/test_tide.c $(TESTDIR)/test_tide_calculator.c $(TESTDIR)/test_evaluation.c $(TESTDIR)/test_html_report.c $(TESTDIR)/test_html_template.c $(TESTDIR)/test_utils.c $(TESTDIR)/test_integration.c $(TESTDIR)/test_integration_cli.c $(filter-out $(SRCDIR)/main.c,$(SRCS))

COV_CFLAGS = $(CFLAGS) --coverage
COV_TARGET = $(BUILDDIR)/run_tests_coverage
COVERAGE_DIR = coverage

FORMAT_FILES = $(SRCDIR)/*.c $(INCDIR)/*.h $(TESTDIR)/*.c $(TESTDIR)/support/*.h

.PHONY: all clean test run eval html tides_html tides_eval format format-check lint cppcheck sanitize quality coverage coverage-html coverage-clean

all: $(TARGET) $(EVAL_TARGET) $(HTML_TARGET)

tides_html: $(HTML_TARGET)

tides_eval: $(EVAL_TARGET)

$(TARGET): $(SRCS)
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -o $@ $(SRCS) -lm

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_SRCS) $(TESTDIR)/support/test.h $(TESTDIR)/tests.h
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -o $@ $(TEST_SRCS) -lm

eval: $(EVAL_TARGET)
	./$(EVAL_TARGET) data/reference_tides.csv

$(EVAL_TARGET): $(EVAL_SRCS) $(TESTDIR)/support/test.h
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -o $@ $(EVAL_SRCS) -lm

html: $(HTML_TARGET)
	./$(HTML_TARGET) 2024-01-15 Brest tide_report.html

$(HTML_TARGET): $(HTML_SRCS) $(TESTDIR)/support/test.h
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -o $@ $(HTML_SRCS) -lm

run: $(TARGET)
	./$(TARGET) 2024-01-15

format:
	$(CLANG_FORMAT) -i $(FORMAT_FILES)
	$(PRETTIER)

format-check:
	@$(CLANG_FORMAT) --dry-run --Werror $(FORMAT_FILES) > /dev/null 2>&1 && echo "Formatage C OK" || (echo "Erreur de formatage C. Lancez 'make format'."; exit 1)
	@$(PRETTIER_CHECK) > /dev/null 2>&1 && echo "Formatage web OK" || (echo "Erreur de formatage web. Lancez 'make format'."; exit 1)

lint:
	$(CLANG_TIDY) $(SRCS) $(TEST_SRCS) -- -Iinclude -Itests/support -std=c11

cppcheck:
	$(CPPCHECK) --enable=all --suppress=missingIncludeSystem --suppress=staticFunction -Iinclude -Itests/support --std=c11 $(SRCDIR) $(TESTDIR)

sanitize:
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer -o $(BUILDDIR)/run_tests_sanitize $(TEST_SRCS) -lm
	$(BUILDDIR)/run_tests_sanitize

quality: format-check lint cppcheck test sanitize

coverage: $(COV_TARGET)
	@mkdir -p $(COVERAGE_DIR)
	$(COV_TARGET)
	gcovr --root . --filter $(SRCDIR)/ --filter $(INCDIR)/ --exclude $(TESTDIR)/ --print-summary --sort uncovered-percent

coverage-html: $(COV_TARGET)
	@mkdir -p $(COVERAGE_DIR)
	$(COV_TARGET)
	gcovr --root . --filter $(SRCDIR)/ --filter $(INCDIR)/ --exclude $(TESTDIR)/ --html --html-details -o $(COVERAGE_DIR)/index.html
	@echo "Rapport HTML généré dans $(COVERAGE_DIR)/index.html"

coverage-clean:
	rm -f $(SRCDIR)/*.gcda $(SRCDIR)/*.gcno $(INCDIR)/*.gcda $(INCDIR)/*.gcno $(TESTDIR)/*.gcda $(TESTDIR)/*.gcno
	rm -rf $(COVERAGE_DIR)

$(COV_TARGET): $(TEST_SRCS) $(TESTDIR)/support/test.h $(TESTDIR)/tests.h
	@mkdir -p $(BUILDDIR)
	$(CC) $(COV_CFLAGS) -o $@ $(TEST_SRCS) -lm

clean:
	rm -rf $(BUILDDIR)
	rm -f *.html
