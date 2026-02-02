#ifndef _BOOLEAN_H_
#define _BOOLEAN_H_

#include <iostream>


struct Boolean{
    bool value1, value2;

    Boolean(): value1(0), value2(0) {}
    Boolean(bool v1, bool v2): value1(v1), value2(v2) {}

    void print();
    void update(bool v1, bool v2);

    Boolean operator &(Boolean b) const {return Boolean(value1 & b.value1, value2 & b.value2);}
    bool operator !=(const Boolean& b) const {return value1 != b.value1 || value2 != b.value2;}
    bool operator ==(const Boolean& b) const {return value1 == b.value1 && value2 == b.value2;}
    Boolean operator ~() const {return Boolean(!value1, !value2);}
    Boolean operator ^(const Boolean& b) const {return Boolean(value1 ^ b.value1, value2 ^ b.value2);}
};



#endif