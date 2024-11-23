
CXX = g++
CXXFLAGS = -std=c++11 -Wall


SRCS = main.cpp flashcard_manager.cpp box.cpp progress_tracker.cpp review_day.cpp flashcard.cpp


OBJS = $(SRCS:.cpp=.o)


TARGET = LeitnerBox


all: $(TARGET)


$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)


%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	rm -f $(TARGET) $(OBJS)



