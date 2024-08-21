#CFLAGS ?= -Wall -O2 -DNDEBUG=1 -fPIC -D_USE_THREADING  -D_POSIX
CFLAGS ?= -Wall -DNDEBUG=1 -fPIC -D_USE_THREADING  -D_POSIX


CONTIG_MALLOC_SOURCES=../cma/cma_malloc/userlib/contiguousMalloc.c

INCLUDE_DIRS = -I../dymstatic_lib/lib_files -I../dymstatic_lib/wrappers
LIB_IN_DIR = ../dymstatic_lib/lib_files
LIB_OUT_DIR = lib
#CFLAGS ?= -Wall -g -O2 -DNDEBUG=1 -fPIC -mno-avx -mno-avx2 -mno-avx512f -mno-avx512cd -mno-sse4.2 -mno-sse4.1 -mno-sse2 -mno-ssse3

# Remove -DSG=1 if you don't need scather-gather support
# NDEBUG=1 is recommended for production
#CFLAGS += -m32
#LDFLAGS += -m32
LDFLAGS=-lpthread -lm #-lcrfslib

LDPFLAGS = -L$(LIB_OUT_DIR) -lsh -lr -Wl,-rpath=$(LIB_OUT_DIR) -fPIC -lm # -fsanitize=address

# just needs the kerneldoc script. if you don't have a kernel source
# download it somewhere and point to it
KDOC := /usr/src/linux/scripts/kernel-doc

.PHONY: prepare
prepare: $(LIB_OUT_DIR)/libr.a $(LIB_OUT_DIR)/libsh.so

$(LIB_OUT_DIR)/libr.a: $(LIB_OUT_DIR)/libr.o $(LIB_OUT_DIR)/process_engine.o 
	ar rcs $@ $^

$(LIB_OUT_DIR)/libr.o: $(LIB_IN_DIR)/libr.c 
	$(CC) -c $< -o $@

$(LIB_OUT_DIR)/process_engine.o: $(LIB_IN_DIR)/process_engine.c 
	$(CC) -c $< -o $@ -lnuma -lrt 

$(LIB_OUT_DIR)/libsh.so: $(LIB_IN_DIR)/shlib.c
	$(CC) -shared -o $@ $< -fPIC

	 
all: clean libsnappyc.so.1 snappy_test_posix snappy_test_posix_cma gen_file_posix prepare snappy_pim

snappy.o: snappy.c compat.h snappy-int.h

scmd: scmd.o snappy.o map.o util.o

CLEAN := scmd.o snappy.o scmd bench bench.o fuzzer.o fuzzer map.o verify.o \
	 verify util.o sgverify sgverify.o snappy.html snappy.man libsnappyc.so.1 \
	 snappy_test snappy_test_posix_cma snappy_test_offload snappy_test_posix gen_file gen_file_posix

clean: 
	rm -rf ${CLEAN}

src: src.lex
	flex src.lex
	gcc ${CFLAGS} -o src lex.yy.c

html: snappy.html
man: snappy.man

%.html: %.c
	${KDOC} -html $^ > $@

%.man: %.c
	${KDOC} $^ > $@

#LZO := ../comp/lzo.o
LZO := ../comp/minilzo-2.06/minilzo.o

OTHER := ${LZO} ../comp/zlib.o ../comp/lzf.o ../comp/quicklz.o \
	 ../comp/fastlz.o

# incompatible with 32bit
# broken due to namespace collision
#SNAPREF_BASE := ../../src/snappy-1.0.3
#SNAPREF_FL := -I ${SNAPREF_BASE} -D SNAPREF
#SNAPREF := ${SNAPREF_BASE}/snappy-c.o ${SNAPREF_BASE}/snappy.o \
#           ${SNAPREF_BASE}/snappy-sinksource.o \
#           ${SNAPREF_BASE}/snappy-stubs-internal.o \
LDFLAGS += -lstdc++

fuzzer.o: CFLAGS += -D COMP ${SNAPREF_FL}

fuzzer: fuzzer.o map.o util.o snappy.o ${OTHER} # ${SNAPREF}

bench: bench.o map.o snappy.o util.o ${OTHER} # ${SNAPREF}

bench.o: CFLAGS += -I ../simple-pmu -D COMP # ${SNAPREF_FL}  # -D SIMPLE_PMU

verify: verify.o map.o snappy.o util.o

sgverify: sgverify.o map.o snappy.o util.o

FTRACER := ../ftracer/ftracer.o

ftracer:
	make clean
	make CFLAGS='-Dstatic= -pg -mfentry -DSG=1 -g' LDFLAGS='-rdynamic ${FTRACER} -ldl' all

libsnappyc.so.1: snappy.o thpool.o
	$(CC) $(LDFLAGS) -shared -o $@ $^

snappy_test_posix:
	$(CC) $(LDFLAGS) snappy_test.c snappy.o thpool.o -o snappy_test_posix  -D_POSIX -D_USE_THREADING -lpthread
	cp snappy_test_posix snappy

snappy_test_posix_cma:
	$(CC) $(LDFLAGS) -DUSE_CMA -DDBG_PRINT $(CONTIG_MALLOC_SOURCES) snappy_test.c snappy.o thpool.o -o snappy_test_posix_cma  -D_POSIX -D_USE_THREADING -lpthread
	cp snappy_test_posix_cma snappy_cma


snappy_test:
	$(CC) $(LDFLAGS) snappy_test.c snappy.o thpool.o -lcrfslib -o snappy_test  -D_USE_THREADING -lpthread


snappy_test_offload:
	$(CC) $(LDFLAGS) snappy_test.c snappy.o -lcrfslib -o snappy_test_offload -D_COMPRESS_OFFLOAD -D_USE_THREADING -lpthread

gen_file:
	$(CC) gen_file.c -lpthread -lcrfslib -o gen_file

gen_file_posix:
	$(CC) gen_file.c -D_POSIX -lpthread -o gen_file_posix

snappy_pim: prepare snappy_test.c $(LIB_IN_DIR)/process_engine.o
	$(CC) $(LDFLAGS) $(INCLUDE_DIRS) snappy_test.c snappy.o thpool.o -g -o snappy_pim  -D_POSIX -D_USE_THREADING -D_NMP $(LDPFLAGS) -lpthread -lnuma -lrt
