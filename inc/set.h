#ifndef _SET_H_ 
#define _SET_H_

#include <vector>
#include <unordered_set>
#include <bitset>
#include "cube.h"

struct CubeHash {
    std::size_t operator()(const Cube& c) const noexcept {
        // Each bitset fits in 64 bits; pack them: [literals2 | literals1]
        uint64_t a = c.getLiterals1().to_ullong(); // 26 bits used
        uint64_t b = c.getLiterals2().to_ullong(); // 26 bits used
        uint64_t key = (b << 26) | a;              // 52-bit composite key
        // Return as size_t; optionally mix a bit to help on 32-bit
        key ^= (key >> 33);
        return static_cast<std::size_t>(key);
    }
};

class Set {
private:
    std::unordered_set<Cube, CubeHash> cubes;

public:
    Set();
    ~Set();

    void emptySet();
    void addCube(const Cube& cube);
    void removeCube(const Cube& cube);
    std::unordered_set<Cube, CubeHash>& getCubes();
    void clear();
    void print(int n_bit);

};

#endif