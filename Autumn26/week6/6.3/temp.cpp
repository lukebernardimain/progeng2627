#include <iostream>
#include <cmath>
#include <vector>

std::vector <int> v = {1, 2, 3, 4, 4, 1, 2, 76, 4, 4, 4, 1, 9, 4, 1, -7}; // | out: 4 1 1 -7
std::vector <int> vout = {};
// note that this function must (meaningfully) use function twod_to_oned
int twod_to_oned(int row, int col, int rowlen){
    return row*rowlen+col;
}

void get_subsq(int subs, const std::vector<int>& in, std::vector<int>& out){
    // write your code here
    int l = std::sqrt(in.size());
    int sl = std::sqrt(l);
    int start = twod_to_oned(subs/sl*sl, subs%sl*sl, l);

    for (int i = 0; i < sl; i++){ // goes down collumns
        for (int j = 0; j < sl; j++){ // goes along the subsquare
            out.push_back(in[start+i*l+j]);
        }
    }
}



int main () {
get_subsq(0, v, vout);
for (int i = 0; i < vout.size(); i++){
    std::cout << vout[i];
}
}