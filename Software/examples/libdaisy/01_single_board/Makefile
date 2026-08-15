# Move Your Bibi ù libDaisy example
#
# Prerequisites (once):
#   git clone https://github.com/electro-smith/libDaisy Software/libDaisy
#
# Build:
#   make
#   make program-dfu

TARGET = move_your_bibi_single_board

CPP_SOURCES = 01_single_board.cpp

LIBDAISY_DIR ?= ../../../libDaisy

C_INCLUDES += -I../../../include/libdaisy -I../../../include

SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile

LDFLAGS += -u _printf_float
