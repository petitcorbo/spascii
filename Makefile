BINARY_NAME=spascii
SOURCES=$(wildcard src/*.c)

run: $(BINARY_NAME)
	@./$(BINARY_NAME)

lab: $(BINARY_NAME)
	@./$(BINARY_NAME) lab

galaxy: $(BINARY_NAME)
	@./$(BINARY_NAME) galaxy

blackhole: $(BINARY_NAME)
	@./$(BINARY_NAME) blackhole

noise: $(BINARY_NAME)
	@./$(BINARY_NAME) noise

nebula: $(BINARY_NAME)
	@./$(BINARY_NAME) nebula

$(BINARY_NAME): $(SOURCES)
	@echo "Compiling..."
	@echo $(SOURCES)
	gcc -o $(BINARY_NAME) -lm -lncurses $(SOURCES)
	@echo "Done !"

clean:
	rm $(BINARY_NAME)
