cflags = -Wall -Werror -pedantic -std=c99 -O2
dflags = -Wall -Werror -pedantic -std=c99 -g
includes = -I ../src/captura -I ../src/Estructuras
source = $(wildcard *.c) 
output = ../../bin/practica9

build :
	gcc $(cflags) $(source) -o $(output) $(includes) -L ../../lib -lHeap -lCaptura
	@echo "Compilo Exitosamente!!!"
rebuild:
	make -C ..\captura
	make -C ..\Estructuras\nodos
	make -C ..\Estructuras\arbol
	make -C ..\Estructuras\heap
	gcc $(cflags) $(source) -o $(output) $(includes) -L ../../lib -lHeap -lCaptura
	@echo "Compilo Exitosamente!!!"
run:
	..\..\bin\practica9.exe