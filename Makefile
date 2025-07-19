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
HNDLR_DIR    := handlers
BUILD_DIR    := build
CSV_DIR      := csv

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
#  Discover sources and data
# ——————————————————————————————————————————————————————————————
# grab every .cpp in src/ and handlers/
SRCS    := $(wildcard $(SRC_DIR)/*.cpp) $(wildcard $(HNDLR_DIR)/*.cpp)
# strip directory: foo.cpp, handler.cpp, …
SRCS_BN := $(notdir $(SRCS))
# build/*.o for each basename
OBJS    := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS_BN))
# dependency files
DEPS    := $(OBJS:.o=.d)
CSV_FILES := $(wildcard $(CSV_DIR)/*.csv)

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
# ensure build directory exists
$(BUILD_DIR):
	@mkdir -p $@

# from src/*.cpp → build/*.o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	@echo -e "$(GREEN)==> Compiling $<$(RESET)"
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -I$(INCLUDES) -c $< -o $@

# from handlers/*.cpp → build/*.o
$(BUILD_DIR)/%.o: $(HNDLR_DIR)/%.cpp | $(BUILD_DIR)
	@echo -e "$(GREEN)==> Compiling $<$(RESET)"
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -I$(INCLUDES) -c $< -o $@

# include auto-generated deps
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
	@printf "  RUN_CSV         CSV file to pass (default: $(CSV_DIR)/idk.csv)\n"
	@printf "  TEST_EXE        Optional test executable to run (skips compile)\n"
