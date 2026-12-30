CXX := g++
CXXFLAGS := -std=c++20
CPPFLAGS := -Iinc -Itests/inc
GTEST_LIBS := -lgtest_main -lgtest -lgmock -pthread
BUILD_DIR := build

SRC_SOURCES := $(shell find src -type f -name '*.cpp' 2>/dev/null)
TEST_SOURCES := $(shell find tests/src -type f -name '*.cpp' 2>/dev/null)
SRC_HEADERS := $(shell find inc -type f \( -name '*.hpp' -o -name '*.h' \) 2>/dev/null)
TEST_HEADERS := $(shell find tests/inc -type f \( -name '*.hpp' -o -name '*.h' \) 2>/dev/null)
SRC_OBJECTS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(filter %.cpp,$(SRC_SOURCES)))
TEST_OBJECTS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(TEST_SOURCES))
SRC_HEADER_OBJECTS := $(patsubst %.hpp,$(BUILD_DIR)/%.hpp.o,$(filter %.hpp,$(SRC_HEADERS))) \
	$(patsubst %.h,$(BUILD_DIR)/%.h.o,$(filter %.h,$(SRC_HEADERS)))
TEST_HEADER_OBJECTS := $(patsubst %.hpp,$(BUILD_DIR)/%.hpp.o,$(filter %.hpp,$(TEST_HEADERS))) \
	$(patsubst %.h,$(BUILD_DIR)/%.h.o,$(filter %.h,$(TEST_HEADERS)))
COMPILER_BIN := $(BUILD_DIR)/compiler
TEST_BIN := $(BUILD_DIR)/unit_tests

all: test

build: $(COMPILER_BIN) $(SRC_HEADER_OBJECTS)

$(COMPILER_BIN): $(SRC_OBJECTS) $(SRC_HEADERS) | $(BUILD_DIR)/.dir
	$(CXX) $(LDFLAGS) $(SRC_OBJECTS) $(LDLIBS) -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(SRC_OBJECTS) $(TEST_OBJECTS) $(SRC_HEADERS) | $(BUILD_DIR)/.dir
	$(CXX) $(LDFLAGS) $(SRC_OBJECTS) $(TEST_OBJECTS) $(GTEST_LIBS) $(LDLIBS) -o $@

$(BUILD_DIR)/.dir:
	mkdir -p $(BUILD_DIR)
	touch $@

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)/.dir
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.hpp.o: %.hpp | $(BUILD_DIR)/.dir
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -x c++ -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.h.o: %.h | $(BUILD_DIR)/.dir
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -x c++ -MMD -MP -c $< -o $@

$(TEST_BIN): $(TEST_HEADER_OBJECTS)

-include $(SRC_OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d) \
	$(SRC_HEADER_OBJECTS:.o=.d) $(TEST_HEADER_OBJECTS:.o=.d)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all build test clean
