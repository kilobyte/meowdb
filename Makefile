ALL=test

CXX=g++
CXXFLAGS=-Wall -g -O2
LIBS=-pthread -lz

all: $(ALL)

.cc.o:
	$(CXX) $(CXXFLAGS) -c $<

test: meowdb.o errors.o syscalls.o main.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

clean:
	rm -f $(ALL) *.o
