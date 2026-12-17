CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = game

SOURCES = main.cpp Menu.cpp Robot.cpp Field.cpp Cell.cpp \
          StandartStyle.cpp FileStyle.cpp Factory.cpp \
          AroundStrike.cpp LongStrike.cpp Heal.cpp \
          Teleportation.cpp OutputLines.cpp StatusList.cpp \
          Slow.cpp Overload.cpp Burning.cpp Shield.cpp \
          RandomLevel.cpp FixedLevel.cpp KeyBindings.cpp \
          KeyBindingsLoader.cpp InputHandler.cpp SaveManager.cpp

HEADERS = $(wildcard *.h) $(wildcard *.tpp)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run clean