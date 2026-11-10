 
#include<iostream>
#include<random>//for generating random num,usind random_device and mt19937
#include<algorithm>//required for shuffle
using namespace std;
int board[9][9] = { 0 }
int count = 0;//global varoiable used in count_solutions functions
void initialzieBoard(int game[9][9], int level);
void copy_board(int source[9][9], int result[9][9]);
bool validR(int board[9][9], int n, int row);
bool validC(int board[9][9], int n, int col);
bool validB(int board[9][9], int n, int row, int col);
bool safe(int board[9][9], int n, int row, int col);
bool validInput(int n);

 void is_valid_input();
 //member 2 module:
 bool find_empty_cell(int board[9][9],int &row,int &col);//calling by reference so that the solver knows the coordinates on which candidate innput value can be put
 bool solve_sudoku(int board[9][9]);//it will use backtracking to see if there are still empty spots on the grid,if not it will return 0
 void count_solutions(int board[9][9],int &count);//will track no of valid answers across all recursive calls
 bool is_puzzle_solvable();
 void fill_diagnol_boxes();
 bool fill_remaining(int row,int col);
 void generate_full_board();
 void remove_numbers(int board[9][9],int remove_cells);
 //member 3 module:
 void place_number(int board[9][9], int game[9][9], int row, int column, int number,int count1,int count3);
 void remove_number(int board[9][9], int game[9][9], int row, int column);
 bool is_fixed_cell(int board[9][9], int row, int column);
 bool check_mistake(int game[9][9], int row, int column, int number);
 void set_difficulty();
 bool check_win(int game[9][9], int solution[9][9]);
 void reset_game(int board[9][9], int game[9][9]);
 void get_hint(int board[9][9], int game[9][9], int solution[9][9], int row, int column,int count2);
 int calculate_score(int count1, int count2, int count3);

 int main()
 {
     int count1 = 0;
     int count2 = 0;
     int count3 = 0;
     int board[9][9],game[9][9];
     int level;
     cout << "Enter level number(-1 for easy,0 for medium ,1 for hard)";
     cin >> level;
     initialzieBoard(board, level);
     copy_board(board, game);

     int row, column, number;
     int option;

     cout << "Enter 1 for entering a number and 0 for removing a number: ";
     cin >> option;

     cout << "Enter the row (1-9) :";
     cin >> row;
     row--;

     cout << "Enter the column (1-9) :";
     cin >> column;
     column--;

     cout << "Enter the number: ";
     cin >> number;

     if (option == 1) {
         place_number(board, game, row, column,number,count1,count3);
     }
     else {
         remove_number(board, game, row, column);
     }

     if (check_win(game, solution/*solution board by zainab*/)) {
         cout << "You Won!";
     }
     cout<<"Your score is: "<< calculate_score(count1, count2, count3);


 }
 void initialzieBoard(int board[9][9], int level)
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
         copyBoard(easy, board);
     }
     else if (level == 0)
     {
         copyBoard(medium, board);
     }
     else
         copyBoard(hard, board);
 }
 void copy_board(int source[9][9], int result[9][9])
 {
     for (int row = 0;row < 9;row++)
     {
         for (int col = 0;col < 9;col++)
         {
             result[row][col] = source[row][col];
         }
     }
 }
 bool validR(int board[9][9], int n, int row) //n is the number that user entered
 {
     for (int col = 0;col < 9;col++)
     {
         if (board[row][col] == n)
         {
             return false;
         }
     }
     return true;
 }
 bool validC(int board[9][9], int n, int col) 
 {
     for (int row = 0;row < 9;row++)
     {
         if (board[row][col] == n)
         {
             return false;
         }
     }
     return true;
 }
 bool validB(int board[9][9], int n, int row, int col)
 {
     int startR = (row / 3) * 3;
     int startC = (col / 3) * 3;
     for (int i = startR;i < startR + 3;i++)
     {
         for (int j = startC;j < startC + 3;j++)
         {
             if (board[i][j] == n)
             {
                 return false;
             }
         }

     }
     return true;
 }
 bool safe(int board[9][9], int n, int row, int col)
 {
     if (validR(board, n, row) && validC(board, n, col) && validB(board, n, row, col))
     {
         return true;
     }
     return false;
 }
 bool validInput(int n)
 {
     if (n < 1 || n>9)
     {
         return false;
     }
     return true;
 }
 //member 2
 bool find_empty_cell(int board[9][9], int& row, int& col) {
     / calling by reference so that the bool check is applied directly on original variable
         for (row = 0;row < 9;row++) {
             for (col = 0;col < 9;col++) {
                 if (board[row][col] == 0) { return 1; }
             }

         }return 0;//outside all loops meaning if it returns false that means all the locations are filled
 }//this function will be used at two events,1. at start for puzzle generation to make sure exactly one solvable puzzle exist,2. when hint is to be required
  //solve sudoku by backtracking, bool is false if invalidation causes backtracking and true if grid is solved

 bool solve_sudoku(int board[9][9]) {  //its backtraking checks if the active board is valid and slvabke

     int r;
     int c;
     // traversal order is row by row
     if (!find_empty_cell(board, r, c)) { return true; }
     for (int n = 1;n <= 9;n++) {
         if (safe(board, n, r, c)) {
             //temporary assignment
             board[r][c] = n;
             //recursion
             if (solve_sudoku(board)) {
                 return true;
             }
             // bacjtracking(removed n from this cell back to 0)

             board[r][c] = 0;
         }
     }//returning false(wrong path)
     return 0;
 }
 //this backtrack forces the loop to keep searching for other valid answers after finding one valid answer

 int count_solutions(int board[9][9], int& count) {
     if (count > 1) {
         return;//if exactly one solution exist(succes) then it will stop
     }
     int r, c;
     if (!find_empty_cell(board, r, c)) {
         count++;//all cells are filled so it increment from zero to exactly one
         return;
     }
     for (int n = 1;n <= 9;n++) {
         if (safe(board, n, r, c)) {
             //temporary assignment
             board[r][c] = n;
             //recursion
             count_solutions(board, count);
             //even after finding one valid sol we will continue the search to find secondary solutions
                          // This forces the loop to try the next digits and scan for alternative solutions.

             board[r][c] = 0;

         }
     }
     bool is_puzzle_solvable() {
         bool solvable;
         int backup_board[9][9];
         //calling func to take num from (source)board and duplicate them in (result) backup_board
         copy_board(board, backup_board);
         //this will backtrack  and fill cells with valid numbers creating exactly 1 solution
         solvable = solve_sudoku();
         //here we are taking untouached game from backupp and copy it back to source(board),the global variable board(),we just know noe that puzzle is solvable
         copy_board(backup_board, board);
         return solvanle;
     }

     void fill_diagnol_boxes() {
         int seed;
         seed = time(0);//the o tells just return current time without storing it anywhere else,standard way of taking time in seconds for generating rand nums
         mt19937 gen(seed);

         //loop for subgrids main diagnols
         //top_left=r=0,c=0
         //center r=3,c=3
         //bottom_right r=6,c=6
         for (int i = 0;i < 9;i += 3) {
             int number[] = { 1,2,3,4,5,6,7,8,9 };
             shuffle(number, number + 9, gen);
             int pop_index;
             pop_index = 0;
             for (int r = 0;r < 3;r++) {
                 for (int c = 0;c < 3;c++) {
                     board[i + r][i + c] = number[pop_index++];
                 }
             }
         }
     }

     bool fill_remaining(int row;int col) {
         row = 0, col = 3;
         if (col >= 9 && row < 8) {
             row += 1;
             col = 0;
         }

         if (row >= 9 && col >= 9)return true;

         if (row < 3) {
             if (col < 3)col = 3;
         }

         else if (row < 6) {
             if (col == (row / 3) * 3)col += 3;
         }

         else {
             if (col == 6) {
                 row += 1;
                 col = 0;
                 if (row >= 9)return true;
             }
         }
         //main back_tracking
         for (int num = 1;num <= 9;++num) {
             if (safe(row, col, num)) {
                 board[row][col] = num;

                 if (fill_remaining(row, col + 1))return true;
                 board[row][col] = 0;
             }
         }return false;
     }

     void generate_full_board() {
         initialize_board();
         fill_diagnol_boxes();
         fill_remaining(0, 3);
     }






     //MEMBER 3

     void place_number(int board[9][9], int game[9][9],int row, int column, int number,int count1,int count3) {
         

        int x= is_fixed_cell(board, row, column);
        if (x) {
            cout << "It is a fixed cell!" << endl;
            return 0;
        }
        int t= validInput(number);
        if (t) {
            cout << "Invalid number!";
            return 0;
        }

        int y= check_mistake(game,row,column,number);
        if (y) {
            cout << "Wrong Move!" << endl;
            count3++;
            return 0;
        }
        board[row][column] = n;
        cout << "Number placed!" << endl;
        count1++;



     }
     bool is_fixed_cell(int board[9][9], int row, int column) {
         if (board[row][column] == 0)
             return false;

         else
             return true;

     }
     bool check_mistake(int game[9][9], int row, int column, int number) {
         int z = safe(game, number, row, column) {
             if (!z) {

                 return true;
             }
             else
                 return false;
         }

     }
     void remove_number(int board[9][9], int game[9][9], int row, int column) {
         int x = is_fixed_cell(board, row, column);
         if (x) {
             cout << "It is a fixed cell!";
             return 0;

         }
         game[row][column] = 0;
         cout << "Number removed successfuly! ";
     }
     bool check_win(int game[9][9], int solution[9][9]) {
         for (int i = 0;i < 9;i++) {
             for (int j = 0;j < 9;j++{
                 if (game[i][j] != solution[i][j]) {
                     cout<<"Error somewhere! ";
                     return false;
                 }

                 if(game[i][j]==0) {
                     cout<<"There is still an empty cell!";
                     return false;

                 }
             }
        

         }
         return true;
     }
     void reset_game(int board[9][9], int game[9][9]) {
         copy_board(board, game);
         cout << "Game reset! ";


     }
     void get_hint(int board[9][9], int game[9][9], int solution[9][9], int row, int column,int count2) {
         int x = is_fixed_cell(board, row, column);
         if (x) {
             cout << "It is a fixed cell! ";
         }
         if (game[row][column] == 0) {
             game[row][column] = solution[row][column];
             cout << "Hint prvided! ";
         }
         else {
             cout << "Cell is already filled! ";
             return 0;
         }
         count2++;

     }
     int calculate_score(int count1, int count2, int count3) {
         int score = (count1 * 5) - (count2 * 2) - (count3 * 2);
         if (score < 0) {
             score = 0;
         }
         return score;
     }

