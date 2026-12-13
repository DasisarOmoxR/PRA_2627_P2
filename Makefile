all: HashTable

TableEntry: testTableEntry.cpp TableEntry.h
	    mkdir -p bin
		g++ -o bin/testTableEntry testTableEntry.cpp
HashTable: testHashTable.cpp HashTable.h
	mkdir -p bin
	g++ -o bin/testHashTable testHashTable.cpp
clean:
	rm -rf *.o *.gch *.pch bin
