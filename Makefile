TARGET = mtop

all: $(TARGET)

%.o: %.c
	$(CC) -g -c $< -o $@

$(TARGET): main.o cpu.o memory.o process.o
	$(CC) -g $^ -o $@

clean:
	rm -f $(TARGET) *.o
