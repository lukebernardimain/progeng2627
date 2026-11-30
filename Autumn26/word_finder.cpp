#include <iostream>
#include <vector>
#include <string>

void search_string(const std::string s, const std::vector<std::string>& words, std::vector<std::string>& found, std::vector<int>& locations){
    for (int i = 0; i < words.size(); i++){
        if (s.find(words[i]) != std::string::npos){ // found something from character and ending before final index
            found.push_back(words[i]);
            for (int j = 0; j < words[i].length(); j++){ // add locations from start of word to end (for final grid)
                locations.push_back(s.find(words[i])+j); // word start + amount of char through
            }
        }
    }
}

void collumn_search(const std::vector<std::string>& g, int c, const std::vector<std::string>& words, std::vector<std::string>& found, std::vector<int>& locations){
    std::string s_in = "";
    for (int r = 0; r < g.size(); r++){ // assembles collumn
        s_in += g[r][c];
    }
    search_string(s_in, words, found, locations); // adds any word found in c, and marks locations
}

void row_search(const std::vector<std::string>& g, int r, const std::vector<std::string>& words, std::vector<std::string>& found, std::vector<int>& locations){
    std::string s_in = "";
    s_in = g[r]; // gets full row
    search_string(s_in, words, found, locations); // adds any word found in r, and marks locations
}


void find_words(const std::vector<std::string>& grid,const std::vector<std::string>& words,std::vector<std::string>& solution,std::vector<std::string>& not_found){
    std::vector<std::vector<int>> coordinates; // 2D indexes
    std::vector<std::string> found; // total tracking

    std::vector<int> locations; // temp 1D storage

    //setup
    for (int r = 0; r < grid.size(); r++){ // check each row
        locations.clear();
        row_search(grid,r,words,found,locations);
        for (int i = 0; i < locations.size(); i++){
            coordinates.push_back({r, locations[i]}); // row, collumn
        }
    }
    for (int c = 0; c < grid[0].length(); c++){ // check each collumn
        locations.clear();
        collumn_search(grid,c,words,found,locations);
        for (int i = 0; i < locations.size(); i++){
            coordinates.push_back({locations[i], c}); // row, collumn
        }
    }
    // solution
    for (int i = 0; i < grid.size(); i++){ // rows
        solution.push_back("");
        for (int j = 0; j < grid[0].length(); j++){ // collumns
            bool used = false;
            for (int c = 0; c < coordinates.size(); c++){
                if (coordinates[c][0] == i && coordinates[c][1] == j){ // if coordinate matches set used to true
                    used = true;
                }
            }
            if (used){ // add value at coordinate
                solution[i] += (grid[i][j]); 
            }
            else{
                solution[i] += ("#");
            }
        }
    }
    // not_found
    for (int i = 0; i < words.size(); i++){ // for each searched word
        bool found_word = false;
        for (int j = 0; j < found.size(); j++){ 
            if (words[i] == found[j]){ // if the word is in the found list then don't add to not_found
                found_word = true;
            }
        }
        if (found_word == false){
            not_found.push_back(words[i]);
        }
    }
    
}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}