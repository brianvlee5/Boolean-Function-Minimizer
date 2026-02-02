#include "set.h"

Set::Set() {}
Set::~Set() {}

void Set::addCube(const Cube& cube) {
    cubes.insert(cube);
}

void Set::emptySet(){//turn into only null cube
    Cube c;
    c.emptyCube();
    cubes.clear();
    cubes.insert(c);
}

void Set::removeCube(const Cube& cube) {
    cubes.erase(cube);
}

std::unordered_set<Cube, CubeHash>& Set::getCubes(){
    return cubes;
}

void Set::clear() {
    cubes.clear();
}

void Set::print(int n_bit) {
    for (auto& cube : cubes) {//const for auto unordered set
        cube.print(n_bit);
    }
}