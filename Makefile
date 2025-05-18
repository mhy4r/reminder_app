# ——————————————————————————————————————————————————————————————
#  Project configuration
# ——————————————————————————————————————————————————————————————
PROJECT_BIN  := UTrello
PREFIX       ?= /usr/local
BINDIR       := $(PREFIX)/bin
datadir      := $(PREFIX)/share
DATADIR      := $(datadir)/program

INCLUDES     := include
SRC_DIR      := src
BUILD_DIR    := build
CSV_DIR      := csv

# Discover sources and data
SRCS         := $(wildcard $(SRC_DIR)/*.cpp)
OBJS         := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
DEPS         := $(OBJS:.o=.d)
CSV_FILES    := $(wildcard $(CSV_DIR)/*.csv)

# Which CSV to pass when running (override via CLI)
RUN_CSV      ?= $(CSV_DIR)/idk.csv

# Optional executable override for tests
TEST_EXE     ?= $(PROJECT_BIN)

# ——————————————————————————————————————————————————————————————
#  Compiler & flags
# ——————————————————————————————————————————————————————————————
CXX          := g++
CXXFLAGS     := -std=c++20 -Wall -Wextra -Wpedantic -g
DEPFLAGS     := -MMD -MP

UNAME_S      := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
  CXXFLAGS  += -stdlib=libc++
endif

# ——————————————————————————————————————————————————————————————
#  Colorized echo (if terminal)
# ——————————————————————————————————————————————————————————————
ifeq ($(shell test -t 1 && echo yes),yes)
  GREEN := \033[0;32m
  YELLOW:= \033[1;33m
  RESET := \033[0m
else
  GREEN :=
  YELLOW:=
  RESET :=
endif

# ——————————————————————————————————————————————————————————————
#  Phony targets
# ——————————————————————————————————————————————————————————————
.PHONY: all run clean distclean check test help

# ——————————————————————————————————————————————————————————————
#  Default: build executable
# ——————————————————————————————————————————————————————————————
all: $(PROJECT_BIN)

$(PROJECT_BIN): $(OBJS)
	@echo -e "$(GREEN)==> Linking $@$(RESET)"
	$(CXX) $(CXXFLAGS) $^ -o $@

# ——————————————————————————————————————————————————————————————
#  Compile & auto-generate dependencies
# ——————————————————————————————————————————————————————————————
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	@echo -e "$(GREEN)==> Compiling $<$(RESET)"
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -I$(INCLUDES) -c $< -o $@

$(BUILD_DIR):
	@mkdir -p $@

-include $(DEPS)

# ——————————————————————————————————————————————————————————————
#  Run the program with CSV argument (with checks)
# ——————————————————————————————————————————————————————————————
run: all
	@echo "Running $(PROJECT_BIN) with CSV: $(RUN_CSV)"
	@if [ ! -f "$(RUN_CSV)" ]; then \
	  echo "Error: file '$(RUN_CSV)' not found."; exit 1; \
	fi
	./$(PROJECT_BIN) $(RUN_CSV)

# ——————————————————————————————————————————————————————————————
#  Test target: invoke judge.sh for automated testing
# ——————————————————————————————————————————————————————————————
test: all
	@echo "Running tests via judge.sh"
	@if [ ! -x "./judge.sh" ]; then \
	  echo "Error: judge.sh not found or not executable"; exit 1; \
	fi
	# Pass CSV, optional test executable and verbosity flag
	@./judge.sh -t $(RUN_CSV) $(verbosetest) -e $(TEST_EXE)

# Allow verbose testing (e.g., make test verbosetest=--verbose)
verbosetest ?=

# ——————————————————————————————————————————————————————————————
#  Test stub
# ——————————————————————————————————————————————————————————————
check:
	@echo "Running tests…"

# ——————————————————————————————————————————————————————————————
#  Cleanup & install/uninstall
# ——————————————————————————————————————————————————————————————
clean:
	@echo -e "$(YELLOW)==> Cleaning build artifacts$(RESET)"
	rm -rf $(BUILD_DIR)/*.o $(BUILD_DIR)/*.d

distclean: clean
	@echo -e "$(YELLOW)==> Removing executable$(RESET)"
	rm -f $(PROJECT_BIN)

help:
	@printf "Usage: make [TARGET] [VARIABLE=…]\n"
	@printf "\nTargets:\n"
	@printf "  all             Build $(PROJECT_BIN)\n"
	@printf "  run             Build then run (override CSV via RUN_CSV)\n"
	@printf "  test            Run tests via judge.sh\n"
	@printf "  clean           Remove object & dependency files\n"
	@printf "  distclean       Also remove built executable\n"
	@printf "  help            Show this message\n"
	@printf "\nVariables:\n"
	@printf "  PREFIX          Installation prefix (default: /usr/local)\n"
	@printf "  RUN_CSV         CSV file to pass (default: $(CSV_DIR)/questions.csv)\n"
	@printf "  TEST_EXE        Optional test executable to run (skips compile)\n"