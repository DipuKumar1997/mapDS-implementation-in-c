build:
	@mkdir bin
	@gcc map.c -o bin/map
run:
	@cc map.c -o bin/map && ./bin/map
clean:
	@rm ./bin/map && rmdir bin