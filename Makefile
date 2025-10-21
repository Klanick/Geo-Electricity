.PHONY: build clean run

build:
	@echo "🚀 Building project..."
	mkdir -p build
	cd build && cmake .. && make -j$$(nproc)

clean:
	rm -rf build

run: build
	./build/geo_electricity

help:
	@echo "Available commands:"
	@echo "  make build    - Build project"
	@echo "  make run      - Build & run"
	@echo "  make clean    - Clean build files"