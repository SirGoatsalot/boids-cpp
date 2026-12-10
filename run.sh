if cmake --build build -j; then
	./build/Boids
else
	echo "Build Failed"
	exit 1
fi
