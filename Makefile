.PHONY: _default debug clean

CFLAGS:= -fno-pie -no-pie -z noexecstack -O0 -fsanitize=address -lasan -g -I./


_default: debug
	./build/debug 

debug:	
	mkdir -p build/
	gcc -c hashmap.c -o build/hashmap $(CFLAGS)
	gcc main.c build/hashmap -o build/debug $(CFLAGS)

clean:
	rm -rf ./build/