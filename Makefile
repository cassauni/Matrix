CC = gcc

CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

BUILD_DIR = build
GCOV_BUILD_DIR = $(BUILD_DIR)/gcov_report
SRC_DIR = .
TEST_DIR = $(SRC_DIR)/tests

SRCS = $(wildcard $(SRC_DIR)/*.c)
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)

OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
TEST_OBJS = $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/tests/%.o, $(TEST_SRCS))

GCOV_OBJS = $(patsubst $(SRC_DIR)/%.c, $(GCOV_BUILD_DIR)/%.o, $(SRCS))
GCOV_TEST_OBJS = $(patsubst $(TEST_DIR)/%.c, $(GCOV_BUILD_DIR)/tests/%.o, $(TEST_SRCS))

LIB_NAME = s21_matrix
LIB_FILE = $(LIB_NAME).a

ifeq ($(shell uname), Darwin)
CHECK_LIB = -lcheck -lm -lpthread
else
CHECK_LIB = -lcheck -lm -lsubunit -lpthread -lrt
endif

all: create_dirs $(LIB_FILE) test gcov_report

create_dirs:
	@mkdir -p $(BUILD_DIR) $(BUILD_DIR)/tests $(GCOV_BUILD_DIR) $(GCOV_BUILD_DIR)/tests

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | create_dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/tests/%.o: $(TEST_DIR)/%.c | create_dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB_FILE): $(OBJS)
	ar rcs $@ $^
	ranlib $@

test: $(LIB_FILE) $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/test $(TEST_OBJS) -L. -l:$(LIB_FILE) $(CHECK_LIB)
	$(BUILD_DIR)/test

gcov_report: create_gcov_dirs $(GCOV_OBJS) $(GCOV_TEST_OBJS)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(GCOV_OBJS) $(GCOV_TEST_OBJS) -o $(GCOV_BUILD_DIR)/test $(CHECK_LIB)
	$(GCOV_BUILD_DIR)/test
	gcov $(GCOV_BUILD_DIR)/*.gcno
	lcov -t "gcov_report" -o $(GCOV_BUILD_DIR)/gcov_report.info -c -d $(GCOV_BUILD_DIR)
	genhtml -o $(GCOV_BUILD_DIR)/gcov_report $(GCOV_BUILD_DIR)/gcov_report.info
	mv *.gcov $(GCOV_BUILD_DIR)
	open $(GCOV_BUILD_DIR)/gcov_report/index.html

create_gcov_dirs:
	@mkdir -p $(GCOV_BUILD_DIR) $(GCOV_BUILD_DIR)/tests

$(GCOV_BUILD_DIR)/%.o: $(SRC_DIR)/%.c | create_gcov_dirs
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@

$(GCOV_BUILD_DIR)/tests/%.o: $(TEST_DIR)/%.c | create_gcov_dirs
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(LIB_FILE)

.PHONY: all clean test gcov_report create_dirs create_gcov_dirs