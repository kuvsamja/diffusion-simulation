CXX = clang++
CC  = clang

BUILD ?= release

ifeq ($(BUILD),debug)
  OPT = -g -O0
else
  OPT = -O3
endif

INCLUDE  = -Iinclude
LIBS     = -lglfw -lGL
CXXFLAGS = -std=c++17 $(INCLUDE) -Wall -Wextra -MMD -MP $(OPT)
CFLAGS   = $(INCLUDE) -MMD -MP $(OPT)

OBJDIR = obj/$(BUILD)
TARGET = bin/$(BUILD)/main
OBJS   = $(OBJDIR)/main.o $(OBJDIR)/glad.o
DEPS   = $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	mkdir -p $(@D)
	$(CXX) $^ -o $@ $(LIBS)

$(OBJDIR)/%.o: src/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/%.o: src/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

debug:
	$(MAKE) BUILD=debug

rundebug:
	$(MAKE) BUILD=debug run

clean:
	rm -rf obj bin

-include $(DEPS)

.PHONY: all run debug rundebug clean