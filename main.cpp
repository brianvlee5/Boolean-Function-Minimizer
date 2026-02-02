#include "parser.h"
#include "espresso.h"
#include "cube.h"
#include "boolean.h"
#include "set.h"

int main(int argc, char** argv){
    int n_bit;//number of boolean variables
    Parser parser;
    std::ifstream input;
    std::ofstream output;
    Set F, D, R, F_and_D;//F: on-set, D: don't-care set, R: off-set
    Set C, S, B;

    double START,END; START = clock();


//====================================================
//                   Read Input
//====================================================

    input.open(argv[1]);
    parser.readInput(input, F, D, R, n_bit);

    //create F_and_D for expand checking
    for(auto &c: F.getCubes()){
        F_and_D.addCube(c);
    }
    for(auto &c: D.getCubes()){
        F_and_D.addCube(c);
    }
    
//====================================================
//                   main
//====================================================


    S = initialMergeNeighbour(F, n_bit);

    output.open(argv[2], std::ios::out | std::ios::trunc);
    parser.outputCubes(output, S, n_bit);
    output.close();


    S = expand(F, R, F_and_D, n_bit, START);
    S = irredundant(S, n_bit, START);
    END = clock();
    if((END - START) / CLOCKS_PER_SEC < 170){
        output.open(argv[2], std::ios::out | std::ios::trunc);
        parser.outputCubes(output, S, n_bit);
        output.close();
    }


    input.close();


    return 0;
}