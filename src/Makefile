CC = gcc
CFLAGS = -Wall -O2 -pthread
SRCS = proxy.c decision_engine.c adapter_tls.c metrics.c
OBJS = $(SRCS:.c=.o)
TARGET = proxy

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) $(OBJS)

test:
	@echo "No C unit tests implemented; TODO: add cmocka based tests"
