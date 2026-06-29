CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11

SRCDIR = src
INCDIR = include
BUILDDIR = build
TARGET = student_manager

# Find all cpp files in src directory
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
# Create corresponding object files in build directory
OBJECTS = $(patsubst $(SRCDIR)/%.cpp,$(BUILDDIR)/%.o,$(SOURCES))

# Main target
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -I$(INCDIR) $^ -o $@

# Compile source files to object files
$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -c $< -o $@

# Clean up build files
clean:
	rm -rf $(BUILDDIR) $(TARGET)

.PHONY: clean
