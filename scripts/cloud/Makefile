# Standalone build for the headless emulator tools: mgba_shot (screenshots),
# mgba_rpc (the emulator the sky regression suite drives) and melonds_rpc (the
# DS twin of mgba_rpc, for comparing against Explorers of Sky).
#
# Not included by the root Makefile: run `make -C scripts/cloud` explicitly.
#
#   all (default)  mgba_shot, mgba_rpc against the system libmgba
#                  (libmgba-dev: headers in /usr/include/mgba) and libpng-dev
#   vendored       mgba_shot_vendored, mgba_rpc_vendored against the static
#                  libmgba built from third_party/mgba
#   melonds        melonds_rpc against the melonDS core built from
#                  third_party/melonDS
#
# `vendored` and `melonds` need the libraries built first:
# scripts/cloud/build_emulators.sh does both steps.

TOOL_DIR := ../../build/tools
EMU_DIR := ../../build/emu

TOOL := $(TOOL_DIR)/mgba_shot
RPC := $(TOOL_DIR)/mgba_rpc
VTOOL := $(TOOL_DIR)/mgba_shot_vendored
VRPC := $(TOOL_DIR)/mgba_rpc_vendored
MELONDS := $(TOOL_DIR)/melonds_rpc

MGBA_PREFIX := $(EMU_DIR)/mgba-install
MGBA_LIB := $(MGBA_PREFIX)/lib/libmgba.a
MELONDS_SRC := ../../third_party/melonDS/src
MELONDS_BUILD := $(EMU_DIR)/melonDS/src
MELONDS_LIBS := $(MELONDS_BUILD)/libcore.a $(MELONDS_BUILD)/teakra/src/libteakra.a
# The core's public defines (build_emulators.sh builds it with the JIT): the
# headers' class layouts depend on them, so the driver must match.
UNAME_M := $(shell uname -m)
MELONDS_ARCH := $(if $(filter aarch64 arm64,$(UNAME_M)),ARM64,x86_64)
MELONDS_DEFS := -DJIT_ENABLED -DARCHITECTURE_$(MELONDS_ARCH)=1

.PHONY: all vendored melonds clean

all: $(TOOL) $(RPC)

vendored: $(VTOOL) $(VRPC)

melonds: $(MELONDS)

$(TOOL): mgba_shot.c Makefile | $(TOOL_DIR)
	cc -std=c11 -Wall -Wextra -O2 mgba_shot.c -o $@ -lmgba -lpng

$(RPC): mgba_rpc.c Makefile | $(TOOL_DIR)
	cc -std=c11 -Wall -Wextra -O2 mgba_rpc.c -o $@ -lmgba

$(VTOOL): mgba_shot.c Makefile $(MGBA_LIB) | $(TOOL_DIR)
	cc -std=c11 -Wall -Wextra -O2 -I$(MGBA_PREFIX)/include mgba_shot.c -o $@ $(MGBA_LIB) -lpng -lm -lpthread

$(VRPC): mgba_rpc.c Makefile $(MGBA_LIB) | $(TOOL_DIR)
	cc -std=c11 -Wall -Wextra -O2 -I$(MGBA_PREFIX)/include mgba_rpc.c -o $@ $(MGBA_LIB) -lm -lpthread

$(MELONDS): melonds_rpc.cpp Makefile $(MELONDS_LIBS) | $(TOOL_DIR)
	c++ -std=c++17 -Wall -O2 $(MELONDS_DEFS) -I$(MELONDS_SRC) -I$(MELONDS_BUILD) melonds_rpc.cpp -o $@ $(MELONDS_LIBS) -lpng -lpthread

$(MGBA_LIB) $(MELONDS_LIBS):
	@echo "$@ is missing: run scripts/cloud/build_emulators.sh" >&2; exit 1

$(TOOL_DIR):
	mkdir -p $@

clean:
	rm -f $(TOOL) $(RPC) $(VTOOL) $(VRPC) $(MELONDS)
