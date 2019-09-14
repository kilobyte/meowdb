ALL=test

CXX=g++
CXXFLAGS=-Wall -g -O2 -pthread -lz

all: $(ALL)

.cc.o:
	$(CXX) $(CXXFLAGS) -c $<

test: meowdb.o errors.o syscalls.o main.o
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^

clean:
	rm -f $(ALL) *.o
