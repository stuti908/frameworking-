# Toolchain & flags
CC = /usr/bin/arm-linux-gnueabihf-gcc
CFLAGS = -Wall -g
LDFLAGS = -lpthread

# Target binary
TARGET = frame

# Source files
SRCS = main.c payload_frame.c crc.c
HEADERS = main.h payload_frame.h crc.h
# Object files (replace .c with .o)
OBJS = $(SRCS:.c=.o)

# Default rule
all: $(TARGET)

# Linking
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

# Compiling source files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean rule
clean:
	rm -f $(TARGET) $(OBJS)
