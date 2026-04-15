all: icon main

icon:
	windres resource.rc -o resource.o

main:
	gcc main.c resource.o -o noSleep.exe -mwindows -lshell32