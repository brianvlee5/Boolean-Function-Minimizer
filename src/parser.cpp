#include "parser.h"


void Parser::readInput(std::ifstream &input, Set &F, Set &D, Set &R, int &n_bit) {
    if(!input){
        printf("No input\n");
        return;
    }

    input >> n_bit;

    std::vector<bool> on_dc_set(pow(2, n_bit), false);//to check if the minterm is repeated in on-set and dc-set

    if(n_bit <= 0){
        return;
    } 

    std::string line;
    int minterm_num;

    std::getline(input, line); // read on-set
    while(line.empty()) {
        std::getline(input, line);//skip empty lines
    }
    std::istringstream iss1(line);//turn string into a input like format

    //add on-set cubes
    while (iss1 >> minterm_num) {
        Cube cube;
        on_dc_set[minterm_num] = true;
        for (int i = n_bit - 1, idx=0; i >= 0; --i, idx++) {
            int bit = (minterm_num >> i) & 1;//shift the bit we want to lsb and use a 1 mask to get it
            if(bit == 1){
                cube.updateLiteral1(idx, 0);
                cube.updateLiteral2(idx, 1);
            }
            else{
                cube.updateLiteral1(idx, 1);
                cube.updateLiteral2(idx, 0);
            }
        }
        F.addCube(cube);    
    } 

    std::getline(input, line); // read dc-set
    std::istringstream iss2(line);//turn string into a input like format

    //add don't care cubes
    while (iss2 >> minterm_num) {
        Cube cube;
        on_dc_set[minterm_num] = true;
        for (int i = n_bit - 1, idx=0; i >= 0; --i, idx++) {
            int bit = (minterm_num >> i) & 1;//shift the bit we want to lsb and use a 1 mask to get it
            if(bit == 1){
                cube.updateLiteral1(idx, 0);
                cube.updateLiteral2(idx, 1);
            }
            else{
                cube.updateLiteral1(idx, 1);
                cube.updateLiteral2(idx, 0);
            }
        }
        D.addCube(cube);    
    } 

    //add off-set cube
    for(int i=0; i<on_dc_set.size(); i++){
        if(!on_dc_set[i]){//if the minterm is not in on-set and dc-set, add it to off-set
            Cube cube;
            for (int j = n_bit - 1, idx=0; j >= 0; --j, idx++) {
                int bit = (i >> j) & 1;//shift the bit we want to lsb and use a 1 mask to get it
                if(bit == 1){
                    cube.updateLiteral1(idx, 0);
                    cube.updateLiteral2(idx, 1);
                }
                else{
                    cube.updateLiteral1(idx, 1);
                    cube.updateLiteral2(idx, 0);
                }
            }
            R.addCube(cube);    
        }
    }

}


void Parser::outputCubes(std::ofstream &output, Set &S, int n_bit){
    if(!output){
        printf("No output\n");
        return;
    }

    if(n_bit == 0){
        output << std::endl;
        return ;
    }


    int i=0;
    for(auto &c: S.getCubes()){
        std::bitset<26> l1 = c.getLiterals1();
        std::bitset<26> l2 = c.getLiterals2();
        bool is_null = false;
        std::string output_cubes = "";
        for(int i=0; i<n_bit; i++){
            if(l1[i] == 0 && l2[i] == 1){//if the bit is one
                output_cubes += "1";
            }
            else if(l1[i] == 1 && l2[i] == 0){//if the bit is zero
                output_cubes += "0";
            }
            else if(l1[i] == 1 && l2[i] == 1){//if the bit is don't care
                output_cubes += "-";
            }
            else{//if the bit is null
                is_null = true;
                break;
            }
        }
        if(i < S.getCubes().size() - 1 && !is_null)
            output << output_cubes << "\n";
        else
            output << output_cubes;
        i++;
    }

}
