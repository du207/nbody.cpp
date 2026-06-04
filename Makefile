CXX := g++

CXXFLAGS := -Wall -Wextra -std=c++23 \
	$(shell pkg-config --cflags sdl3) \
	$(shell pkg-config --cflags sdl3-ttf)

LDLIBS := \
	$(shell pkg-config --libs sdl3) \
	$(shell pkg-config --libs sdl3-ttf)

ifdef DEBUG
CXXFLAGS += -g
endif

BUILD_DIR := build
SRC_DIR := src
TARGET := nbody

SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

all: $(BUILD_DIR)/$(TARGET)

$(BUILD_DIR)/$(TARGET): $(OBJS)
	$(CXX) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

clean:
	rm -rf $(BUILD_DIR)

run: all
	$(BUILD_DIR)/$(TARGET)

.PHONY: all clean run