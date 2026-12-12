CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude

BUILD = build

TESTS = \
	test_reference \
	test_all \
	test_errors \
	test_abi \
	test_callback \
	test_hostile_callback \
	test_random \
	test_guard \
	test_specialized


.PHONY: all test clean

all: $(BUILD)/lab $(addprefix $(BUILD)/,$(TESTS))

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/lab: src/main.c src/reference.c src/inline.c src/random.c src/asm.S include/lab.h include/random.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) src/main.c src/reference.c src/inline.c src/random.c src/asm.S -o $@

$(BUILD)/test_reference: tests/test_reference.c src/reference.c include/lab.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_reference.c src/reference.c -o $@

$(BUILD)/test_all: tests/test_all.c src/reference.c src/inline.c src/asm.S include/lab.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_all.c src/reference.c src/inline.c src/asm.S -o $@

$(BUILD)/test_errors: tests/test_errors.c src/reference.c src/inline.c src/asm.S include/lab.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_errors.c src/reference.c src/inline.c src/asm.S -o $@

$(BUILD)/test_abi: tests/test_abi.c tests/abi_check.S src/asm.S include/lab.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_abi.c tests/abi_check.S src/asm.S -o $@

$(BUILD)/test_callback: tests/test_callback.c src/asm.S include/lab.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_callback.c src/asm.S -o $@

$(BUILD)/test_hostile_callback: tests/test_hostile_callback.c tests/hostile_callback.S src/asm.S include/lab.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_hostile_callback.c tests/hostile_callback.S src/asm.S -o $@

$(BUILD)/test_random: tests/test_random.c src/reference.c src/inline.c src/asm.S src/random.c include/lab.h include/random.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_random.c src/reference.c src/inline.c src/asm.S src/random.c -o $@

$(BUILD)/test_guard: tests/test_guard.c src/reference.c src/inline.c src/asm.S include/lab.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_guard.c src/reference.c src/inline.c src/asm.S -o $@

$(BUILD)/test_specialized: tests/test_specialized.c src/specialized.S | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_specialized.c src/specialized.S -o $@
test: all
	@set -e; \
	for t in $(TESTS); do \
		echo; \
		echo "========== $$t =========="; \
		./$(BUILD)/$$t; \
	done
	@echo
	@echo "All tests passed."

clean:
	rm -f $(BUILD)/lab $(addprefix $(BUILD)/,$(TESTS))
