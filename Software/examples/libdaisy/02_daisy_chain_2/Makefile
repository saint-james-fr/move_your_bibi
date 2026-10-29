# Move Your Bibi — libDaisy daisy-chain example (2 boards)
#
# Prerequisites (once):
#   git clone https://github.com/electro-smith/libDaisy Software/libDaisy
#
# Build:
#   make
#   make program-dfu

TARGET = move_your_bibi_daisy_chain_2

CPP_SOURCES = 02_daisy_chain_2.cpp

LIBDAISY_DIR ?= ../../../libDaisy

C_INCLUDES += -I../../../include/libdaisy -I../../../include

SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile

LDFLAGS += -u _printf_float
