cpu:
	g++ -std=c++17 -pedantic -O3 CXX -pthread -lSDL2 fractal-explorer-cpu.cpp -o fractal-explorer-cpu

gpu:
	g++ -std=c++17 -pedantic -O3 -lsfml-graphics -lsfml-window -lsfml-system fractal-explorer-gpu.cpp -o fractal-explorer-gpu
