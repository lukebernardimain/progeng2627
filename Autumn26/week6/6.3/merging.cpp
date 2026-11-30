#include <iostream>
#include <vector>

void merge_vectors_int(const std::vector<int>& v1, const std::vector<int>& v2, std::vector<int>& merged){
    int v1Count = 0;
    int v2Count = 0;
    for (int i = 0; i < (v1.size() + v2.size()); i++){
        if (v1Count >= v1.size()){ // if out of v1 use v2
            merged.push_back(v2[v2Count]);
            v2Count++;
        }
        else if (v2Count >= v2.size()){ // if out of v2 use v1
            merged.push_back(v1[v1Count]);
            v1Count++;
        }
        else if (v1[v1Count] < v2[v2Count]){ // if not out of either if first untouched term is smaller than v2's use v1's
            merged.push_back(v1[v1Count]);
            v1Count++;
        }
        else{
            merged.push_back(v2[v2Count]);
            v2Count++;
        }
    }
    for (int i = 0; i < merged.size(); i++){
            std::cout << merged[i] << std::endl;
    }
}

int main(){

    std::vector<int> v1;
    std::vector<int> v2;
    std::vector<int> out;

    std::vector<int> expected_output;

    v1 = {1, 3, 5, 6};
    v2 = {4, 6, 10};
    expected_output = {1, 3, 4, 5, 6, 6, 10};

    merge_vectors_int(v1, v2, out);

    if(out == expected_output){ // we can compare the content of vectors (at least in some cases)
        std::cout << "passed" << std::endl;
    }
    else{
        std::cout << "not passed" << std::endl;
    }
}