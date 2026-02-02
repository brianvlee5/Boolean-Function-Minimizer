#ifndef _PARSER_H
#define _PARSER_H

#include "set.h"
#include "cube.h"
#include "boolean.h"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>


class Parser{
public:
    void readInput(std::ifstream &input, Set &F, Set &D, Set &R, int &n_bit);
    void outputCubes(std::ofstream &output, Set &S, int n_bit);
};

#endif