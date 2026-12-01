all: rbt-tests speed-test

rbt-tests: RedBlackTree.cpp RedBlackTree.h RedBlackTreeTests.cpp
	g++ -std=c++17 -Wall -Wextra -g RedBlackTree.cpp RedBlackTreeTests.cpp -o rbt-tests

speed-test: RedBlackTree.cpp RedBlackTree.h SpeedTest.cpp
	g++ -std=c++17 -Wall -Wextra -g RedBlackTree.cpp SpeedTest.cpp -o speed-test

test: rbt-tests
	./rbt-tests

clean:
	rm -f rbt-tests speed-test
