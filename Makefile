CXX = g++
CXXFLAGS = -std=gnu++17 -Wall -Iinclude

TARGET = memsim

OBJ = \
src/main.o \
src/allocator/first_fit.o \
src/allocator/best_fit.o \
src/allocator/worst_fit.o \
src/allocator/physical_memory.o \
src/buddy/buddy.o \
src/cache/cache.o

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET)

src/main.o: src/main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

src/allocator/%.o: src/allocator/%.cpp include/allocator.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

src/buddy/%.o: src/buddy/%.cpp include/buddy.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

src/cache/%.o: src/cache/%.cpp include/cache.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET) $(TARGET).exe
