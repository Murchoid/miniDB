rm -rf build
mkdir  build
cd build
cmake -G Ninja ..
ninja
# valgrind --leak-check=full ./miniDb
./miniDb