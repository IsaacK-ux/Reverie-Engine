CXX = g++

CXXFLAGS = -std=c++20  -Wall -Wextra -pthread \
           -I. \
           -I./Reverie \
           -I./Vender \
           -I./Vender/imgui \
           -I./Vender/imgui/backends \
           -I./Entrypoint \
           -I./Math

LDFLAGS = -lGL -lGLEW -lglfw -lassimp

SRC_DIR = Reverie EntryPoint
IMGUI_DIR = Vender/imgui
BUILD_DIR = build

SRC = $(shell find $(SRC_DIR) -name '*.cpp')
IMGUI_SRC = \
$(IMGUI_DIR)/imgui.cpp \
$(IMGUI_DIR)/imgui_draw.cpp \
$(IMGUI_DIR)/imgui_tables.cpp \
$(IMGUI_DIR)/imgui_widgets.cpp \
$(IMGUI_DIR)/imgui_demo.cpp \
$(IMGUI_DIR)/backends/imgui_impl_glfw.cpp \
$(IMGUI_DIR)/backends/imgui_impl_opengl3.cpp
ALL_SRC = $(SRC) $(IMGUI_SRC)

OBJ = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(ALL_SRC))

TARGET = Reverie-Engine

all: $(TARGET)

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean run