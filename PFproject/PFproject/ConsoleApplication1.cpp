 
#include<iostream>
using namespace std;
//member 1 module:
 void initialize_board();
 void load_puzzle();
 void copy_board();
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



