#include "cube.h"

void Cube::print(int n_bit) const {
    for(size_t i = 0; i < n_bit; i++){
        if(literals1[i] == 0 && literals2[i] == 1){
            printf("1");
        }
        else if(literals1[i] == 1 && literals2[i] == 0){
            printf("0");
        }
        else if(literals1[i] == 1 && literals2[i] == 1){
            printf("-");
        }
        else{
            printf("x");
        }
    }
    std::cout << std::endl;
}

void Cube::updateLiteral1(int idx, bool b) {
    literals1[idx] = b;
}

void Cube::updateLiteral2(int idx, bool b) {
    literals2[idx] = b;
}

void Cube::updateLiteral1Full(const std::bitset<26> &new_lit1) {
    literals1 = new_lit1;
}   
void Cube::updateLiteral2Full(const std::bitset<26> &new_lit2){
    literals2 = new_lit2;
}

void Cube::emptyCube() {
    literals1.reset();//set all value1 to 0
    literals2.reset();//set all value2 to 0
}

int Cube::countOnes(int n_bit) const {
    //setting count mask
    std::bitset<26> count_mask;
    count_mask.reset();
    for(int i=0; i<n_bit; i++)
        count_mask[i] = 1;

    std::bitset<26> combined = ~literals1 & literals2 & count_mask; // Combine both bitsets
    return combined.count(); // Count the number of 1s in the combined bitset
}

std::bitset<26> Cube::getLiterals1() const {
    return literals1;
}

std::bitset<26> Cube::getLiterals2() const{
    return literals2;
}


bool Cube::operator==(const Cube& other) const {
    return (literals1 == other.literals1) && (literals2 == other.literals2);
}

Cube Cube::operator~() const {
    Cube result;
    result.literals1 = ~literals1;
    result.literals2 = ~literals2;
    return result;
}

Cube Cube::operator+(const Cube& other) const{
    Cube result;
    result.literals1 = literals1 ^ other.literals1;//bit wise xor, result is xor of every position
    result.literals2 = literals2 ^ other.literals2;
    return result;
}

Cube Cube::operator&(const Cube& other) const {
    Cube result;
    result.literals1 = literals1 & other.literals1;
    result.literals2 = literals2 & other.literals2;
    return result;
}
