# Build HexSum with MinGW + SDL2.
# Usage: mingw32-make        (build)
#        mingw32-make run    (build and run)
#        mingw32-make clean

SHELL := cmd.exe

SDL_DIR  ?= C:/SDL2
CXX      := g++
CXXFLAGS := -std=c++11 -Dmain=SDL_main -O0 -g -Wall -MMD -MP -I$(SDL_DIR)/include/SDL2
LDFLAGS  := -L$(SDL_DIR)/lib -static-libgcc -static-libstdc++
LIBS     := -lmingw32 -lSDL2main -lSDL2_image -lSDL2_ttf -lSDL2_mixer -lSDL2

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
	$(CXX) $(LDFLAGS) -o $@ $^ $(LIBS)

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
