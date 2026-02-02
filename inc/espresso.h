#ifndef _ESPRESSO_H_
#define _ESPRESSO_H_

#include <time.h>
#include <unordered_map>
#include <unordered_set>
#include <cstdint>
#include <ctime>
#include <cmath>

#include "set.h"
#include "cube.h"
#include "boolean.h"

Set unionSet(Set &S1, Set &S2, int n_bit);
Set expand(Set &F, Set &R, Set &F_and_D, int &n_bit, double &start_time);
Set irredundant(Set &S, int &n_bit, double &start_time);
Set sharp(const Cube &c1, const Cube &c2, int n_bit);
bool isNull(const Cube &c, int n_bit);
bool covers(const Cube &c1, const Cube &c2, int n_bit);
bool disjoint(const Cube &c1, const Cube &c2, int n_bit);
void absorbInsert(Set &S, const Cube &c, int n_bit);
Set initialMergeNeighbour(Set &S, int n_bit);
Set initialMerge(Set &S, int n_bit);

#endif