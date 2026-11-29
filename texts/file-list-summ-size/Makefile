CC = gcc
CFLAGS = -Wall -Wextra

main: main.c
	$(CC) $(CFLAGS) main.c -o main

test: main
	mkdir -p test_dir
	printf "abc" > test1.txt
	printf "12345" > test2.txt
	printf "hello world" > test3.txt

	printf "test1.txt\n" | ./main > result.txt
	test "$$(cat result.txt)" = "3"

	printf "test2.txt\n" | ./main > result.txt
	test "$$(cat result.txt)" = "5"

	printf "test1.txt\ntest2.txt\n" | ./main > result.txt
	test "$$(cat result.txt)" = "8"

	printf "test1.txt\ntest2.txt\ntest3.txt\n" | ./main > result.txt
	test "$$(cat result.txt)" = "19"

	printf "test_dir\n" | ./main > result.txt
	test "$$(cat result.txt)" = "0"

	printf "missing.txt\n" | ./main > result.txt
	test "$$(cat result.txt)" = "0"

	printf "test1.txt\ntest_dir\nmissing.txt\n" | ./main > result.txt
	test "$$(cat result.txt)" = "3"

	printf "missing.txt\ntest_dir\n" | ./main > result.txt
	test "$$(cat result.txt)" = "0"

	printf "" | ./main > result.txt
	test "$$(cat result.txt)" = "0"

	printf "test3.txt\ntest2.txt\ntest1.txt\n" | ./main > result.txt
	test "$$(cat result.txt)" = "19"

	rm -rf test_dir test1.txt test2.txt test3.txt result.txt
	@echo "All tests passed"

clean:
	rm -f main test1.txt test2.txt test3.txt result.txt
	rm -rf test_dir

.PHONY: all test clean


all: solution

solution: solution.c
	$(CC) -o solution solution.c
