# compiler
CXX := gcc

CXXFLAGS := -lm -Isrc
LDFLAGS := -L"C:\msys64\ucrt64\lib"

# folders
SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin

TARGET := $(BIN_DIR)/game.exe

# sources file and objects
SOURCES := $(wildcard $(SRC_DIR)/*.c $(SRC_DIR)/**/*.c $(SRC_DIR)/**/**/*.c $(SRC_DIR)/**/**/**/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SOURCES))

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

build:
	$(CXX) $(SOURCES) $(CXXFLAGS) $(LDFLAGS) -o $(TARGET)

run:
	./$(TARGET)

clean:
	@echo Cleaning...
	@echo $(OBJECTS)
	-rm $(OBJECTS)
	@echo Cleaned

.PHONY: all clean