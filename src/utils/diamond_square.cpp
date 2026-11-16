#include "diamond_square.hpp"
#include <vector>
#include <random>

inline static float random(int range) {
    return (std::rand() & (range*2)) - range;
}

float diamond_square(int size) {
    int array[size][size];
    array[0][0] = random(size);
    array[0][size-1] = random(size);
    array[size-1][0] = random(size);
    array[size-1][size-1] = random(size);
    array[(int)(size-1)/2][(int)(size-1)/2] = (array[0][0] + array[0][size-1] + array[size-1][0] + array[size-1][size-1]) / 4;

    for (int y=0; y<size-1; y+=2) {
        for (int x=0;x<size-1;x+=2) {
        }
    }
}