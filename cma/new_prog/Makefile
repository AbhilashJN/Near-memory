all:
	make clean && make test && make pc && make pc_contiguous && make testnc

test:
	gcc -o t test.c 

testnc:
	gcc -o tnc testnc.c


pc:
	gcc -o pc pc.c

pc_contiguous:
	gcc  -o pc_contiguous pc_contiguous.c


clean:
	rm -rf t tnc pc pc_contiguous 