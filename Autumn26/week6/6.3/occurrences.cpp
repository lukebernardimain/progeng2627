#include <fstream>
#include <vector>
#include <iostream>

void file_strip(std::string tname, std::string wname, std::vector<std::string>& text, std::vector<std::string>& words){
    std::ifstream f1;
    f1.open(tname);
    std::ifstream f2;
    f2.open(wname);

    std::string temp;
    while (f1 >> temp){
        text.push_back(temp);
    }
    while (f2 >> temp){
        words.push_back(temp);
    }

    f1.close();
    f2.close();
}

void occurrence_count(const std::vector<std::string>& text, const std::vector<std::string>& words, std::vector<int>& out){
    for (int i = 0; i < words.size(); i++){
        int count = 0;
        for (int j = 0; j < text.size(); j++){
            if (text[j] == words[i]){
                count++;
            }
        }
        out.push_back(count);
    }
}

int main () {
    std::vector <std::string> vt = {};
    std::vector <std::string> vw = {};
    std::vector <int> vout = {};
    file_strip("text.txt","words.txt",vt,vw);
    occurrence_count(vt,vw,vout);

    for (int i = 0; i < vw.size(); i++){
        std::cout << vw[i] << ": " << vout[i] << std::endl;
    }
}
