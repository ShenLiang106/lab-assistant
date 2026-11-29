CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -g -O0
LDLIBS := -lm

APP_SOURCES := main.c module1.c funcs.c input.c
APP_HEADERS := module1.h funcs.h input.h
TEST_SOURCES := test_funcs.c funcs.c
TEST_HEADERS := funcs.h

ifeq ($(OS),Windows_NT)
APP := lab-assistant.exe
TEST := test_funcs.exe
else
APP := application.out
TEST := test_funcs.out
endif

.PHONY: all test clean
all: $(APP)

$(APP): $(APP_SOURCES) $(APP_HEADERS)
	$(CC) $(CFLAGS) $(APP_SOURCES) -o $@ $(LDLIBS)

$(TEST): $(TEST_SOURCES) $(TEST_HEADERS)
	$(CC) $(CFLAGS) $(TEST_SOURCES) -o $@ $(LDLIBS)

test: $(TEST)
	./$(TEST)

clean:
ifeq ($(OS),Windows_NT)
	$(if $(wildcard $(APP) $(TEST)),cmd /C del /Q $(wildcard $(APP) $(TEST)),@echo Already clean)
else
	$(RM) $(APP) $(TEST)
endif
