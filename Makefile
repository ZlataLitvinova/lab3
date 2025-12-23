all : img_filter
ifneq ($(OS), Windows_NT)
	mkdir -p img1
	mkdir -p img2
	mkdir -p img3
	mkdir -p img4
	mkdir -p img5
else
	if not exist img1 mkdir img1
	if not exist img2 mkdir img2
	if not exist img3 mkdir img3
	if not exist img4 mkdir img4
	if not exist img5 mkdir img5
endif
img_filter : main.o dynarray_pgm.o dynarray_stat.o dynarray.o
	g++ -static main.o dynarray_pgm.o dynarray_stat.o dynarray.o  -o  img_filter.exe
main.o : main.cpp
	g++ -c main.cpp
dynarray_pgm.o : dynarray_pgm.cpp dynarray_pgm.h
	g++ -c dynarray_pgm.cpp
dynarray_stat.o : dynarray_stat.cpp dynarray_stat.h
	g++ -c dynarray_stat.cpp
dynarray.o : dynarray.cpp dynarray.h
	g++ -c dynarray.cpp
