TARGET = mtop
CFLAGS = -g
LDFLAGS = -ltermbox2 -L/usr/local/lib

all: $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(LDFLAGS)

$(TARGET): main.o cpu.o memory.o process.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o
