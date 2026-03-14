run :
	cmake -B build
	cmake --build build -j $(nproc)
	./build/executable

clean: 
	rm -rf build
