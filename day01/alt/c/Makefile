main.bin: main.c counter.c
	gcc main.c counter.c -o main.bin

PHONY: clean
clean:
	rm main.bin

PHONY: run
run:
	./main.bin < ../../inputs/input.txt