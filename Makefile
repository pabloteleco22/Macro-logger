INCLUDE_DIR := include

SRC_DIR := demo_src
SRC := $(wildcard $(SRC_DIR)/*.c)
TARGET := $(SRC:$(SRC_DIR)/%.c=%)
BUILD_DIR := build
BIN_DIR := $(BUILD_DIR)/bin
BIN_DIR_CXX := $(BUILD_DIR)/bin_c++
BIN := $(TARGET:%=$(BIN_DIR)/%)
BIN_CXX := $(TARGET:%=$(BIN_DIR_CXX)/%)
OBJ_DIR := $(BUILD_DIR)/obj
OBJ_DIR_CXX := $(BUILD_DIR)/obj_c++
OBJS := $(TARGET:%=$(OBJ_DIR)/%.o)
OBJS_CXX := $(TARGET:%=$(OBJ_DIR_CXX)/%.o)

CC := gcc
CFLAGS := -MMD -MP -I$(INCLUDE_DIR)

CXX := g++
CXXFLAGS := -MMD -MP -I$(INCLUDE_DIR)

DIST ?= debug
ifeq ($(DIST), debug)
DEFINE ?= DEBUG LOG_TAG COLOR_LOG TIME_LOG VERBOSE_LOG
else
	ifeq ($(DIST), release)
		DEFINE ?= INFO
	else
		DEFINE ?= INFO LOG_TAG TIME_LOG
	endif
endif

CFLAGS += $(DEFINE:%=-D%)
CXXFLAGS += $(DEFINE:%=-D%)

.PHONY: all run clean
.NOTINTERMEDIATE: $(OBJS) $(OBJS_CXX)

all: $(BIN) $(BIN_CXX)

$(BIN_DIR)/%: $(OBJ_DIR)/%.o
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BIN_DIR_CXX)/%: $(OBJ_DIR_CXX)/%.o
	@mkdir -p $(BIN_DIR_CXX)
	$(CXX) $(CXXFLAGS) -o $@ $<

$(OBJ_DIR_CXX)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR_CXX)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

-include $(OBJS:.o=.d)

run: $(BIN_DIR)/test
	@$<

clean:
	rm -rf $(BUILD_DIR)
