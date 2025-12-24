SOURCE_FOLDER 		= includes
SRCS 				= $(wildcard $(SOURCE_FOLDER)/*.cpp)

TARGET				= main

run: compile
	./$(TARGET)

compile:
	g++ $(TARGET).cpp $(SRCS) -o $(TARGET)

.PHONY: compile run