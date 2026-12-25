PRG = pidctest
TST = pidcunit

OBJ_DIR = obj
EXE_DIR = bin

CFLAGS ?= -g -O2
CFLAGS += -Wall -Wextra -std=c99
CPPFLAGS += -Iinc -MMD -MP
LDLIBS += -lm

PRG_OBJ = $(OBJ_DIR)/pidc.o $(OBJ_DIR)/main.o
TST_OBJ = $(OBJ_DIR)/pidc.o $(OBJ_DIR)/test_pidc.o

.PHONY: all test clean

all: $(EXE_DIR)/$(PRG)

test: $(EXE_DIR)/$(TST)
	./$(EXE_DIR)/$(TST)

$(EXE_DIR)/$(PRG): $(PRG_OBJ) | $(EXE_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(EXE_DIR)/$(TST): $(TST_OBJ) | $(EXE_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(OBJ_DIR)/%.o: src/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

$(OBJ_DIR)/%.o: test/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

$(OBJ_DIR) $(EXE_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJ_DIR) $(EXE_DIR)

-include $(wildcard $(OBJ_DIR)/*.d)
