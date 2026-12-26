cmake -B build
cd build/
make
cd ..
ctest --test-dir build --output-on-failure
