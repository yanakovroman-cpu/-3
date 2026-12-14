work.exe: main.o stack.o input.o insertion_sort.o merge_sort.o tests.o
	gcc main.o stack.o input.o insertion_sort.o merge_sort.o tests.o -o work.exe

%.o: %.c
	gcc -c $< -o $@

main.o: stack.h input.h insertion_sort.h merge_sort.h tests.h
stack.o: stack.h
input.o: input.h stack.h
insertion_sort.o: insertion_sort.h stack.h
merge_sort.o: merge_sort.h stack.h
tests.o: tests.h input.h insertion_sort.h merge_sort.h stack.h

run: work.exe
	.\work.exe

test: work.exe
	.\work.exe --test

