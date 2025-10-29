CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lz

TARGET = firmware-extractor
SOURCES = firmware-extractor.c
HEADERS = firmware_priv.h

.PHONY: all clean install

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $(SOURCES) $(LDFLAGS)

clean:
	rm -f $(TARGET)

install: $(TARGET)
	install -D $(TARGET) $(DESTDIR)/usr/bin/$(TARGET)

# Test with a sample firmware package
test: $(TARGET)
	@echo "Usage: ./$(TARGET) -m /path/to/video_ucode.bin"
	@echo "       ./$(TARGET) -elc /path/to/video_ucode.bin output_dir/"