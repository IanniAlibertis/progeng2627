#include <iostream>
#include <string>
#include <vector>
bool row_finder(const std::vector<std::string>& grid,std::string temp_word,int& start_row, int& start_col){
    int number_of_rows = grid.size();
    int number_of_cols = grid[0].size();
    if(temp_word.length()<=number_of_cols){
        for(int i=0 ;i<number_of_rows;i++){
            for(int j=0; j <=number_of_cols-temp_word.length();j++){
                int k = 0;

                while (k < temp_word.length() && grid[i][j + k] == temp_word[k]) {
                    k++;
                }

                if (k == temp_word.length()) {
                    start_row = i;
                    start_col = j;
                    return true;


                }
            }

        }

}
return false;
}
bool col_finder(const std::vector<std::string>& grid,std::string temp_word,int& start_row, int& start_col){
    int number_of_rows = grid.size();
    int number_of_cols = grid[0].size();
    if(temp_word.length()<=number_of_rows){
        for(int i=0 ;i<=number_of_rows-temp_word.length();i++){
            for(int j=0; j < number_of_cols;j++){
                int k = 0;

                while (k < temp_word.length() && grid[i+k][j] == temp_word[k]) {
                    k++;
                }

                if (k == temp_word.length()) {
                    start_row = i;
                    start_col = j;
                    return true;


                }
            }

        }

}
return false;
}



void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    // SOLUTION GRID IS NOT MADE FOR SOME REASON BUT WILL MAKE HERE 
    int number_of_rows = grid.size();
    
    for (int row = 0; row < number_of_rows; row++) {
        std::string blank_row;
        int number_of_cols = grid[row].length();
        for (int col = 0; col < number_of_cols; col++) {
            blank_row += '#';
        }

        solution.push_back(blank_row);
    }

    // Search for one word at a time.
    int number_of_words = words.size();
    for (int i = 0; i < number_of_words; i++) {
        std::string word = words[i];
        int word_length = word.length();
        int start_row = 0;
        int start_col = 0;

        bool found_in_row = row_finder(grid, word, start_row, start_col);
        bool found_in_col = false;

        if (found_in_row==false) {
            found_in_col = col_finder(grid, word, start_row, start_col);
        }

        if (found_in_row==true) {
            for (int k = 0; k < word_length; k++) {
                solution[start_row][start_col + k] = word[k];
            }
        } else if (found_in_col==true) {
            for (int k = 0; k < word_length; k++) {
                solution[start_row + k][start_col] = word[k];
            }
        } else {
            not_found.push_back(word);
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