 
#include<iostream>
using namespace std;
void initialzieBoard(int game[9][9], int level);
void copyBoard(int source[9][9], int result[9][9]);
 void is_valid_row();
 void is_valid_column();
 void is_valid_box();
 void is_safe();
 void is_valid_board();
 void is_valid_input();
 //member 2 module:
 void find_empty_cell();
 void solve_sudoku();
 void count_solutions();
 void is_puzzle_solvable();
 void fill_diagnol_boxes();
 void fill_remainig();
 void generate_full_board();
 void remove_numbers();
 //member 3 module:
 void place_number();
 void remove_number();
 void is_fixed_cell();
 void check_mistake();
 void set_difficulty();
 void check_win();
 void reset_game();
 void get_hint();
 void calculate_score();

 int main()
 {
     int game[9][9];
     int level;
     cout << "Enter level number(-1 for easy,0 for medium ,1 for hard)";
     cin >> level;
     initialzieBoard(game, level);

 }
 void initialzieBoard(int game[9][9], int level)
 {
     int easy[9][9] = {
         { 1,8,6,0,0,0,0,0,5 },
         { 0,0,5,0,0,0,1,0,4 },
         { 0,9,0,0,0,1,0,0,0 },
         { 0,5,0,1,0,2,0,8,0 },
         { 0,0,1,4,0,0,7,0,0 },
         { 8,0,0,5,9,7,6,1,0 },
         { 2,1,0,0,4,0,0,0,6 },
         { 6,0,0,9,0,0,0,4,0 },
         { 5,0,0,7,1,0,0,3,8 }
     };
     int medium[9][9] = {
         { 0,8,6,6,0,0,0,1,0 },
         { 0,0,0,0,0,8,2,5,6 },
         { 0,0,1,0,0,0,0,0,0 },
         { 0,0,0,9,0,4,6,0,3 },
         { 0,0,9,0,7,0,5,0,0 },
         { 4,0,7,5,0,2,0,0,0 },
         { 0,0,0,0,0,0,8,0,0 },
         { 7,1,3,4,0,0,0,0,0 },
         { 0,5,0,0,0,9,0,3,0 }
     };
     int hard[9][9] = {
         { 7,0,2,0,0,1,0,3,0 },
         { 0,0,0,0,0,0,0,0,0 },
         { 6,5,3,0,0,0,7,0,0 },
         { 2,0,0,3,0,0,8,0,7 },
         { 0,9,4,8,7,0,0,0,0 },
         { 0,0,0,0,0,2,3,4,0 },
         { 0,8,0,0,4,0,0,0,6 },
         { 0,0,0,0,0,0,4,0,0 },
         { 0,0,9,0,0,0,0,5,0 }
     };
     if (level == -1)
     {
         copyBoard(easy, game);
     }
     else if (level == 0)
     {
         copyBoard(medium, game);
     }
     else
         copyBoard(hard, game);
 }
 void copyBoard(int source[9][9], int result[9][9])
 {
     for (int row = 0;row < 9;row++)
     {
         for (int col = 0;col < 9;col++)
         {
             result[row][col] = source[row][col];
         }
     }
 }
