# Build HexSum with MinGW-w64 (GCC) + SDL3.
# Usage: mingw32-make        (build)
#        mingw32-make run    (build and run)
#        mingw32-make clean

SHELL := cmd.exe

MINGW_DIR ?= C:/mingw64
SDL_DIR   ?= C:/SDL3
CXX       := $(MINGW_DIR)/bin/g++
# _GLIBCXX_ASSERTIONS: bounds-checked std::vector etc. (aborts on bad index).
CXXFLAGS  := -std=c++17 -O0 -g -Wall -D_GLIBCXX_ASSERTIONS -MMD -MP -I$(SDL_DIR)/include
# -static bundles the GCC runtime; SDL3 still links to its DLLs via the import libs.
LDFLAGS   := -static
LIBS      := $(foreach l,SDL3_mixer SDL3_ttf SDL3_image SDL3,$(SDL_DIR)/lib/lib$(l).dll.a)

TARGET  := HexSum.exe
OBJDIR  := build

ENGINE_SRCS := Camera.cpp Color.cpp Game.cpp GameObject.cpp Geometry.cpp \
               InputManager.cpp Music.cpp Resources.cpp Sound.cpp Sprite.cpp \
               State.cpp StillAnimation.cpp Text.cpp Timer.cpp main.cpp
GAME_SRCS   := $(wildcard Hexsum/*.cpp)

OBJS := $(addprefix $(OBJDIR)/,$(notdir $(ENGINE_SRCS:.cpp=.o) $(GAME_SRCS:.cpp=.o)))

vpath %.cpp . Hexsum

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) -o $@ $^ $(LDFLAGS) $(LIBS)

$(OBJDIR)/%.o: %.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR):
	if not exist $(OBJDIR) mkdir $(OBJDIR)

run: $(TARGET)
	$(TARGET)

clean:
	if exist $(OBJDIR) rmdir /s /q $(OBJDIR)
	if exist $(TARGET) del /q $(TARGET)

-include $(OBJS:.o=.d)

.PHONY: all run clean
