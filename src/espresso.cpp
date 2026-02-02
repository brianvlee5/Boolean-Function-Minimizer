#include "espresso.h"


Set unionSet(Set &S1, Set &S2, int n_bit){
    Set result;
    result.emptySet();

    //iterate through S1 and S2 and try to insert each cube
    int idx = 0;
    for(auto &c1: S1.getCubes()){
        absorbInsert(result, c1, n_bit);

    }
    for(auto &c2: S2.getCubes()){
        absorbInsert(result, c2, n_bit);
    }

    
    return result;
}

//F is the set to expand, R is off set
Set expand(Set &F, Set &R, Set &F_and_D, int &n_bit, double &start_time){
    double current_time;
    Set result;
    std::vector<bool> hitting_set(n_bit, 0);//storing which column(literal) can drop
    std::vector<Set> zero, one;//for storing cubes with ones/zeros in current position


    //just try to expand
    int idx = 0;

    //try to find on-dc instead of off
    for(auto &c: F.getCubes()){//try to expand every cube in loop
        Set all_minterms;//for storing all minterms merged
        all_minterms.addCube(c);//don't need to check because initial cube is from on set



        std::bitset<26> l1 = c.getLiterals1();
        std::bitset<26> l2 = c.getLiterals2();
        std::bitset<26> mask;
        Cube c_expanded = c;

        //not yet checked initial cube
        for(int i=0; i<l1.size(); i++){//check if can drop

            current_time = clock();
            if((current_time - start_time) / CLOCKS_PER_SEC > 175){//just 5 seconds for initial merge
                return F;
            }

            bool can_drop = true;
            if(l1[i] == 0 && l2[i] == 1){//cube has one at current position
                for(auto &min: all_minterms.getCubes()){//check if any cube in off set is covered

                    Cube min_temp = min;
                    min_temp.updateLiteral1(i, 1);//add a minterm where current position is opposite
                    min_temp.updateLiteral2(i, 0);


                    if(R.getCubes().find(min_temp) != R.getCubes().end() || R.getCubes().find(min) != R.getCubes().end()){//if any minterm in on-dc set is covered, drop
                        can_drop = false;
                        break;
                    }
                }

                if(can_drop){
                    c_expanded.updateLiteral1(i, 1);//can drop
                    c_expanded.updateLiteral2(i, 1);//can drop

                    Set to_add;
                    for(auto &min: all_minterms.getCubes()){//generate all minterms
                        Cube min_temp = min;
                        min_temp.updateLiteral1(i, 1);//add a minterm where current position is opposite
                        min_temp.updateLiteral2(i, 0);
                        to_add.addCube(min_temp);
                    }

                    for(auto &ta: to_add.getCubes()){//generate all minterms
                        all_minterms.addCube(ta);
                    }


                }

            }
            else if(l1[i] == 1 && l2[i] == 0){//cube has zero at current position
                for(auto &min: all_minterms.getCubes()){//check if any cube in off set is covered

                    Cube min_temp = min;
                    min_temp.updateLiteral1(i, 0);//add a minterm where current position is opposite
                    min_temp.updateLiteral2(i, 1);
                    int count = (min.getLiterals1() & mask).count();

                    if(R.getCubes().find(min_temp) != R.getCubes().end() || R.getCubes().find(min) != R.getCubes().end()){//if any minterm in on-dc set is covered, drop
                        can_drop = false;
                        break;
                    }
                }

                if(can_drop){
                    c_expanded.updateLiteral1(i, 1);//can drop
                    c_expanded.updateLiteral2(i, 1);//can drop

                    Set to_add;
                    for(auto &min: all_minterms.getCubes()){//generate all minterms
                        Cube min_temp = min;
                        min_temp.updateLiteral1(i, 0);//add a minterm where current position is opposite
                        min_temp.updateLiteral2(i, 1);
                        to_add.addCube(min_temp);
                    }

                    for(auto &ta: to_add.getCubes()){//generate all minterms
                        all_minterms.addCube(ta);
                    }

                }
            }


        }
        result.addCube(c_expanded);
    }


    return result;

}

Set irredundant(Set &S, int &n_bit, double &start_time){
    Set result;
    int term_size = pow(2, n_bit);//for counting covered minterms
    double current_time;
    std::vector<bool> covered(term_size, false);

    for(auto &c: S.getCubes()){
        
        std::bitset<26> l1 = c.getLiterals1();
        std::bitset<26> l2 = c.getLiterals2();
        Set minterms;
        minterms.addCube(c);
        for(int i=0; i<n_bit; i++){//expanding the term
            current_time = clock();
            if((current_time - start_time) / CLOCKS_PER_SEC > 175){//just 5 seconds for initial merge
                return S;
            }

            if(l1[i] == 1 && l2[i] == 1){//don't care
                Set to_add;
                for(auto &m: minterms.getCubes()){
                    Cube m_temp = m;
                    m_temp.updateLiteral1(i, 0);
                    m_temp.updateLiteral2(i, 1);
                    to_add.addCube(m_temp);
            
                    m_temp.updateLiteral1(i, 1);
                    m_temp.updateLiteral2(i, 0);
                    to_add.addCube(m_temp);
                }
                minterms = to_add;
            }
        }
        bool covered_flag = true;
        for(auto &m: minterms.getCubes()){
            int idx = m.getLiterals1().to_ulong();
            if(!covered[idx]){
                covered[idx] = true;
                covered_flag = false;
            }
        }

        if(!covered_flag)
            result.addCube(c);
    }
    return result;
}

Set sharp(const Cube &c1, const Cube &c2, int n_bit){
    Set result;
    std::bitset<26> sharp_mask;
    sharp_mask.reset();
    for(int i=0; i<n_bit; i++)
        sharp_mask[i] = 1;

    // Null checks
    if (isNull(c1, n_bit)) {
        result.emptySet();
        return result;
    }
    if (isNull(c2, n_bit)) {
        result.addCube(c1);
        return result;
    }

    // Disjoint check (assuming you have a bitset-based disjoint function)
    if (disjoint(c1, c2, n_bit)) {
        result.addCube(c1);
        return result;
    }

    // Covers check (assuming you have a bitset-based covers function)
    if (covers(c1, c2, n_bit)) {
        result.emptySet();
        return result;
    }

    // Compute dash_c1: don't care bits in c1 (value1 && value2)
    auto dash_c1 = c1.getLiterals1() & c1.getLiterals2();

    // Compute spec_c2: specific bits in c2 (value1 ^ value2)
    auto spec_c2 = (c2.getLiterals1() ^ c2.getLiterals2());

    // Compute split_bits: where c1 is don't care and c2 is specific
    auto split_bits = dash_c1 & spec_c2 & sharp_mask;

    // Loop over all bits to split
    std::bitset<26> prev; // All bits start as 0
    prev.reset();
    for (size_t i = 0; i < split_bits.size(); i++) {
        if (split_bits[i]) {
            Cube c3 = c1;
            // For each bit, update according to old logic, but with bitsets
            std::bitset<26> new_lit1, new_lit2;
            new_lit1 = (c3.getLiterals1() & ~prev) | (c2.getLiterals1() & prev);
            new_lit2 = (c3.getLiterals2() & ~prev) | (c2.getLiterals2() & prev);
            
            // Swap values for the split bit
            new_lit1[i] = c2.getLiterals2()[i];
            new_lit2[i] = c2.getLiterals1()[i];
            prev[i] = 1;

            for(int i=0; i<n_bit; i++){//masking out of bound bits
                c3.updateLiteral1(i, new_lit1[i] & sharp_mask[i]);
                c3.updateLiteral2(i, new_lit2[i] & sharp_mask[i]);
            }
            result.addCube(c3);
        }
    }

    return result;
}


//need to fix if only one is null
bool isNull(const Cube &c, int n_bit){
    //setting null mask
    std::bitset<26> null_mask;
    null_mask.set();
    for(int i=0; i<n_bit; i++)
        null_mask[i] = 0;

    //any bit that is not null will be one, and we reverse it
    return ~((c.getLiterals1() | c.getLiterals2()) | null_mask).any();
}

bool disjoint(const Cube &c1, const Cube &c2, int n_bit){
    //setting disjoint mask
    std::bitset<26> disjoint_mask;
    disjoint_mask.set();
    for(int i=0; i<n_bit; i++)
        disjoint_mask[i] = 0;

    bool disjoint = 0;
    std::bitset<26> first_bit_disjoint, second_bit_disjoint;
    first_bit_disjoint = ~((c1.getLiterals1() & c2.getLiterals1()) | disjoint_mask);//disjoint mask is 1 when bit out of bound
    second_bit_disjoint = ~((c1.getLiterals2() & c2.getLiterals2()) | disjoint_mask);
    disjoint = (first_bit_disjoint & second_bit_disjoint).any();//any for any bit is one
    return disjoint;
}

//c2 covers c1
bool covers(const Cube &c1, const Cube &c2, int n_bit){
    //setting covers mask
    std::bitset<26> covers_mask;
    covers_mask.reset();
    for(int i=0; i<n_bit; i++)
        covers_mask[i] = 1;

    bool covers = 0;
    std::bitset<26> first_bit_covers, second_bit_covers;
    first_bit_covers = (c1.getLiterals1() & ~c2.getLiterals1()) & covers_mask;//covers mask is 0 when bit out of bound
    second_bit_covers = (c1.getLiterals2() & ~c2.getLiterals2()) & covers_mask;

    covers = (first_bit_covers | second_bit_covers).any();

    return !covers;
}

void absorbInsert(Set &S, const Cube &c, int n_bit){
    //check if any cube of S covers c
    for(auto c_s: S.getCubes()){
        if(covers(c, c_s, n_bit)){
            return;
        }
    }

    //remove element that c covers(add cube to S_temp if c doesn't cover)
    std::vector<Cube> to_remove;
    for(auto c_s: S.getCubes()){
        if(covers(c_s, c, n_bit))
            to_remove.push_back(c_s);
    }

    for(auto c_r: to_remove)
        S.removeCube(c_r);
    S.addCube(c);
}

Set initialMergeNeighbour(Set &S, int n_bit){
    double start_time = clock(), current_time;

    Set result;
    std::vector<Set> merge_buckets(n_bit + 1);//bucket for each number of literals
    std::vector<std::vector<bool>> merge_buckets_flag(n_bit + 1);
    for(auto c: S.getCubes()){
        int ones = c.countOnes(n_bit);
        merge_buckets[ones].addCube(c);
        merge_buckets_flag[ones].push_back(false);//initialize all to false
    }


    bool timeout_flag = false;

    for(int i=0; i<n_bit; i++){
        int c1_idx = 0;
        for(auto c1: merge_buckets[i].getCubes()){
            if(merge_buckets_flag[i][c1_idx]){//if already merged, skip
                c1_idx++;
                continue;
            }

            int c2_idx = 0;
            Cube c_expanded;
            for(auto c2: merge_buckets[i+1].getCubes()){
                current_time = clock();

                if((current_time - start_time) / CLOCKS_PER_SEC > 5){//just 5 seconds for initial merge
                    timeout_flag = true;
                    break;
                }

                if(merge_buckets_flag[i+1][c2_idx]){//if already merged, skip
                    c2_idx++;
                    continue;
                }

                int diff_count;
                diff_count = (c1.getLiterals1() ^ c2.getLiterals1()).count();
                if(diff_count == 1){
                    //set true to both cubes
                    merge_buckets_flag[i][c1_idx] = true;
                    merge_buckets_flag[i+1][c2_idx] = true;

                    c_expanded.updateLiteral1Full(c1.getLiterals1() | c2.getLiterals1());
                    c_expanded.updateLiteral2Full(c1.getLiterals2() | c2.getLiterals2());
                    result.addCube(c_expanded);
                }

                c2_idx++;
            }
            if(timeout_flag)
                break;

            c1_idx++;
        }

        if(timeout_flag)
            break;
    }
    for(int i=0; i<=n_bit; i++){
        int idx = 0;
        for(auto c: merge_buckets[i].getCubes()){
            if(!merge_buckets_flag[i][idx])//if not merged, add to result
                result.addCube(c);
            idx++;
        }
    }

    return result;
}

