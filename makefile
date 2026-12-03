

test: dos_names
	gcc argpars2.c testing/testing.c -D ARGV_TESTING -o test.out --pedantic --ansi -Wall -fsanitize=undefined -fsanitize=address
	./test.out 2>./error.log
	
dos_names:
	python3 testing/names.py -ignore-git

clean:
	-rm error.log test.log test.out

.PHONY: test dos_names clearn

