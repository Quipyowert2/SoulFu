CC ?= gcc
PKG ?= pkg-config
CFLAGS = -I../source $(shell $(PKG) --cflags check) -Wall -Wextra -g
LDFLAGS = $(shell $(PKG) --libs check) -lm
SRCS = test_hello.c test_decode_ddd.c ../source/dcodeddd.c
OBJS = $(SRCS:.c=.o)
TARGET = test_runner

# propagate top-level FLAGS if set (e.g. -m32)
ifdef FLAGS
CFLAGS += $(FLAGS)
LDFLAGS += $(FLAGS)
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

check: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all check clean