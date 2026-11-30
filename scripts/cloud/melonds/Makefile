# Builds the headless melonDS driver against a prebuilt melonDS core.
#   make -C scripts/cloud/melonds            -> build/tools/melonds_shot
#   make -C scripts/cloud/melonds MELONDS=/path/to/melonDS MELONDS_BUILD=/path/to/build
# The core must be configured with -DBUILD_QT_SDL=OFF -DENABLE_OGLRENDERER=OFF
# -DENABLE_GDBSTUB=OFF (default JIT on, LTO on, Release) and `ninja core` built.

MELONDS       ?= /opt/src/melonDS
MELONDS_BUILD ?= $(MELONDS)/build
REPO_ROOT     := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../../..)
OUT           ?= $(REPO_ROOT)/build/tools/melonds_shot

CXX      ?= g++
CXXFLAGS ?= -O2
CXXFLAGS += -std=gnu++17 -flto=auto -fwrapv -Wno-invalid-offsetof \
            -DARCHITECTURE_x86_64=1 -DJIT_ENABLED \
            -I$(MELONDS)/src -I$(MELONDS_BUILD)/src -I$(MELONDS)/src/teakra/include
LIBS     := $(MELONDS_BUILD)/src/libcore.a $(MELONDS_BUILD)/src/teakra/src/libteakra.a \
            -lpng -lz -lpthread -lrt

all: $(OUT)

$(OUT): melonds_shot.cpp $(MELONDS_BUILD)/src/libcore.a
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ melonds_shot.cpp $(LIBS)

clean:
	rm -f $(OUT)

.PHONY: all clean
