CC ?= gcc
PKG ?= pkg-config
CFLAGS = -I../source $(shell $(PKG) --cflags check) -Wall -Wextra -g
LDFLAGS = $(shell $(PKG) --libs check) -lm -lGL -lSDL2 -lSDL2_net -logg -lvorbis -ljpeg

# propagate top-level FLAGS if set (e.g. -m32)
ifdef FLAGS
CFLAGS += $(FLAGS)
LDFLAGS += $(FLAGS)
endif

# list of tests
TESTS = test_hello test_decode_ddd

# per-test source lists
test_hello_SRCS = test_hello.c
test_decode_ddd_SRCS = test_decode_ddd.c ../source/dcodeddd.c

all: $(TESTS)

# generic rule to build each test from its SRCS variable
$(TESTS):
	@echo "Building $@"
	$(CC) $(CFLAGS) -o $@ $($(subst -,_,$@)_SRCS) $(LDFLAGS)

check: all
	@echo "Running tests..."
	./test_hello
	./test_decode_ddd

clean:
	rm -f $(TESTS) *.o

.PHONY: all check clean $(TESTS)