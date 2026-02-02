#ifndef _CUBE_H_
#define _CUBE_H_

#include <vector>
#include <bitset>

#include "boolean.h"

class Cube{
private:
    std::bitset<26> literals1;//for first bool
    std::bitset<26> literals2;//for second bool

public:
    void print(int n_bit) const;
    void addLiteral(Boolean b);
    void emptyCube();
    void updateLiteral1(int idx, bool b);
    void updateLiteral2(int idx, bool b);
    void updateLiteral1Full(const std::bitset<26> &new_lit1);
    void updateLiteral2Full(const std::bitset<26> &new_lit2);
    int countOnes(int n_bit) const;
    std::bitset<26> getLiterals1() const;
    std::bitset<26> getLiterals2() const;

    bool operator==(const Cube& other) const;
    Cube operator&(const Cube& other) const; // Intersection operator
    Cube operator~() const; 
    Cube operator+(const Cube& other) const;
};

#endif