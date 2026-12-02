CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall

# Any goal ending in .cpp, e.g. "make x.cpp"
CPP_GOALS := $(filter %.cpp,$(MAKECMDGOALS))

# Phony, so make runs the recipe even though x.cpp exists as a file
.PHONY: $(CPP_GOALS) usage

ifneq ($(CPP_GOALS),)
$(CPP_GOALS):
	$(CXX) $(CXXFLAGS) $@ -o $(basename $@)
	./$(basename $@)
	cat output.txt
else
usage:
	@echo "usage: make <file>.cpp"
endif
