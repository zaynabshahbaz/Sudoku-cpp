 
#include<iostream>
#include<random>//for generating random num by mt19937
#include<algorithm>//required for shuffle
#include<ctime>//for generating the seed value
#include<fstream>//for storing highest score valur in text file
#include <SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include<optional>


using namespace std;
using namespace sf;
mt19937 gen(static_cast<unsigned int>(time(0)));//to make code lines smaller and efficient

//some global variables
int menu = 0;
int board[9][9] = { 0 };
int solution[9][9] = { 0 };
int game[9][9] = { 0 }; // temp, only when connecting sfml with the CLI
int selected_r = -1;
int selected_c = -1;
int count = 0;//global varoiable used in count_solutions functions


//member 1 module
void copy_board(int source[9][9], int result[9][9]);
bool validR( int n, int row);
bool validC(int n, int col);
bool validB( int n, int row, int col);
bool safe(int n, int row, int col);
bool validInput(int n);
void print(int game[9][9]);
 void is_valid_input();
 //member 2 module:
 bool find_empty_cell(int &row,int &col);//calling by reference so that the solver knows the coordinates on which candidate innput value can be put
bool solve_sudoku();//solve sudoku grid recursively by backtracking
 void count_solutions(int &count);//counts valid solution so exactly one solution exists
 bool is_puzzle_solvable();//checks if copy board is solvable without changing the original board
 void fill_diagnol_boxes();//randomly sill the main diagnol
 bool fill_remaining(int row,int col);//fills cells remaining after diagnols are filled
 void generate_full_board();
void remove_numbers(int remove_cells);
int get_and_save_high_score(int current_score);//reads previos high score from high score txt
 //member 3 module:
 void place_number(int board[9][9], int game[9][9], int row, int column, int number,int &count1,int &count3);   //takes input and check its validation and whether it is with in the domain
 void undo_number(int board[9][9], int game[9][9], int row, int column);                //helps to remove the input you gave
 bool is_fixed_cell(int board[9][9], int row, int column);                //checks whether the cell in which user is giving input is fixed or not
 bool check_mistake(int game[9][9],int row, int column, int number);                  //calls the abov esafe function to determine whether the input is correct or not
int set_difficulty(int level);                      //suggests the number of cell that will remain empty in order set the difficulty
 bool check_win(int game[9][9], int solution[9][9]);            //It will compare the user board with the solution to check whether he won or not
 void reset_game(int board[9][9], int game[9][9]);                 
 void get_hint(int board[9][9], int game[9][9], int solution[9][9], int row, int column,int &count2);
 int calculate_score(int count1, int count2, int count3);
 void new_game(int level);

 string feedback_msg = "Select a cell,then press 1-9 or Backspace.";

 //some more global variables
 int count1 = 0;//correct answers
 int count3 = 0;//mistakes
 int count2 = 0;//hints
 int current_level = -1;  //-1 is for easy
 bool game_over = false;
 string game_status = "Playing Game";
 int final_score = 0;
 int high_score = 0;
 //function using file handling concept for high score
 int get_and_save_high_score(int current_score) {
     int best = 0;

     ifstream infile("highestscore.txt");
     if (infile.is_open()) {
         infile >> best;
         infile.close();
     }
     if (current_score > best) {
         best = current_score;
         ofstream outfile("highestscore.txt");
         if (outfile.is_open()) {
             outfile << best;
             outfile.close();

         }
     }return best;
 }
 
 //member 1 functions code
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
 bool validR(int n, int row) //n is the number that user entered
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
 bool validC(int n, int col) 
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
 bool validB(int n, int row, int col)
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
 bool safe(int n, int row, int col)
 {
     if (validR(n, row) && validC(n, col) && validB(n, row, col))
     {
         return true;
     }
     return false;
 }
bool validInput(int n)
 {     if (n < 1 || n>9)
     {
         return false;
    }
    return true;
 }


//member 2
 bool find_empty_cell(int& row, int& col) {
     // calling by reference so that the bool check is applied directly on original variable
         for (row = 0;row < 9;row++) {
             for (col = 0;col < 9;col++) {
                 if (board[row][col] == 0) { return 1; }
            }

         }return 0;//outside all loops meaning if it returns false that means all the locations are filled
 }
 //this function will be used at two events,1. at start for puzzle generation to make sure exactly one solvable puzzle exist,2. when hint is to be required
  //solve sudoku by backtracking, bool is false if invalidation causes backtracking and true if grid is solved

 bool solve_sudoku(){  //its backtraking checks if the active board is valid and slvabke
     int r;
     int c;
    // traversal order is row by row
    if (!find_empty_cell(r, c)) { return true; }
    for (int n = 1;n <= 9;n++) {
        if (safe(n, r, c)) {
             //temporary assignment
             board[r][c] = n;
             //recursion
             if (solve_sudoku()) {
                 return true;

            }
             // bacjtracking(removed n from this cell back to 0)

             board[r][c] = 0;
         }
     }//returning false(wrong path)
     return 0;
 }
 //this backtrack forces the loop to keep searching for other valid answers after finding one valid answer

 void count_solutions(int& count) {
     if (count > 1) {
         return;//if exactly one solution exist(succes) then it will stop
    }
     int r, c;
     if (!find_empty_cell(r, c)) {
         count++;//all cells are filled so it increment from zero to exactly one
         return;
     }
     for (int n = 1;n <= 9;n++) {
         if (safe(n, r, c)) {
             //temporary assignment
             board[r][c] = n;
             //recursion
            count_solutions(count);
             //even after finding one valid sol we will continue the search to find secondary solutions
                          // This forces the loop to try the next digits and scan for alternative solutions.

            board[r][c] = 0;

        }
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
         return solvable;
     }


     void fill_diagnol_boxes() {
         
         //loop for subgrids main diagnol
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

     bool fill_remaining(int row = 0, int col = 3) {

         if (col >= 9) {
             row += 1;
             col = 0;
         }

         if (row >= 9) { return true; }

         if (row < 3 && col < 3) {
             col = 3;
         }

         else if (row >= 3 && row < 6 && col == 3) {
             col = 6;
         }

         else if (row >= 6 && col == 6) {

             row += 1;
             col = 0;

             if (row >= 9) {
                 return true;
             }
         }
        
         for (int num = 1;num <= 9;++num) {
             if (safe(num, row, col)) {
                 board[row][col] = num;

                 if (fill_remaining(row, col + 1)) {
                     return true;
                 }
                     board[row][col] = 0;

                 }
             }
                 return false;
             
         }
     
     

     void generate_full_board() 
     {
         for (int r = 0;r < 9;r++) {
             for (int c = 0;c < 9;c++) {
                 board[r][c] = 0;
             }
         }
         fill_diagnol_boxes();
         fill_remaining(0, 3);
     }

//it will give player empty numbers to solve
     void remove_numbers(int remove_cells) {
         int attempts = 200;
         while (remove_cells > 0 && attempts > 0) {

             int cell_id;
             cell_id = gen() % 81;
             int r, c;
             r = cell_id / 9;
             c = cell_id % 9;
             if (board[r][c] != 0) {
                 int backup = board[r][c];
                 board[r][c] = 0;
                 int count = 0;
                 count_solutions(count);
                 if (count != 1) {
                     board[r][c] = backup;
                 }
                 else{remove_cells--;

             }
         }attempts--;
     }}
     //helper function
     void handle_win(sf::Text& win_stats_text, sf::Text& win_current_score_text, sf::Text& win_high_score_text)
     {
         game_over = true;
         game_status = "Won!";
         final_score = calculate_score(count1, count2, count3);
         high_score = get_and_save_high_score(final_score);

             win_stats_text.setString("Correct: " + to_string(count1) + "Hints: " + to_string(count2) + " Mistakes: " + to_string(count3));
         win_current_score_text.setString("Your Score: " + to_string(final_score));
         win_high_score_text.setString("High Score: " + to_string(high_score));
         menu = 3;
     }
    
    //MEMBER 3

     void place_number(int board[9][9], int game[9][9], int row, int column, int number, int& count1, int& count3) {

         if (row < 0 || row>8 || column < 0 || column>8) {
             cout << "Invalid cell coordinates!";
             return;
         }
         if (is_fixed_cell(board, row, column)) {
             cout << "It is a fixed cell!" << endl;
             return;
         }
         if (!validInput(number)) {
             cout << "invalid number!";
                 return;
         }
         if (check_mistake(game, row, column, number)) {
             cout << "wrong move! :(" << endl;
             count3++;
             return;
         }
         int temp_board[9][9];
         copy_board(::board, temp_board);
         copy_board(game, ::board);
         ::board[row][column] = number;
         bool still_solvable = is_puzzle_solvable();
         copy_board(temp_board, ::board);
         if (!still_solvable) {
             cout << "wrong move! :(" << endl;
             count3++;
             return;
         }
         game[row][column] = number;
         cout << "Number Placed!" << endl;
         count1++;
        }
     void new_game(int level) {
         int empty_cells = set_difficulty(level);
         if (empty_cells == 0)
             return;
         current_level = level;
         generate_full_board();
         copy_board(board, solution);
         remove_numbers(empty_cells);
         copy_board(board, game);

         count1 = 0;
         count2 = 0;
         count3 = 0;
         game_over = false;
         game_status = "Playing_Game";

         selected_r = -1;
         selected_c = -1;

     }
     bool is_fixed_cell(int board[9][9],int row, int column) {
         if (board[row][column] == 0)
             return false;

         else
             return true;

     }
    bool check_mistake(int game[9][9],int row, int column, int number)
     {
      for (int i = 0;i < 9;i++) {            //row check
			 if (i != column && game[row][i] == number) {        //fixes the row and navigates through column
				 return true;
			 }
        }
         for (int j = 0;j < 9;j++) {
             if (j != row && game[j][column] == number) {              //fix the column and then navigates through the rows
                 return true;
            }
         }
         //to find the starting position of the 3*3 box
      int start_row = (row / 3) * 3;                               //from the current row and column it finds the starting point of box
         int start_column = (column / 3) * 3;           

         //Check for box
        for (int i = start_row;i < start_row + 3;i++) {
                          for (int j = start_column;j < start_column + 3;j++) {   //Navigates through the box
               if(!(i==row&& j==column)&& game[i][j]== number){
                     return true;
                 }
             }
         }
         return false;

     }
     void undo_number(int board[9][9],int game[9][9], int row, int column){
         if (row < 0 || row>8 || column < 0 || column>8) {
             cout << "Invalid cell coordinates" << endl;
             
         }
         if (game[row][column] == 0) {
             cout << "Cell is alreday empty" << endl;
            
         }
         game[row][column] = 0;
         cout << "Number removed Successfully!" << endl;
         }
     bool check_win(int game[9][9], int solution[9][9]) {
        for (int i = 0;i < 9;i++){
             for (int j = 0;j < 9;j++){
                 
                if(game[i][j]==0){
                    cout<<"There is still an empty cell!";
                     return false;

                 }
                 if (game[i][j] != solution[i][j]) {
                    cout << "Error somewhere! ";
                     return false;
                 }

            }
        

        }
        return true;
    }
     void reset_game(int board[9][9],int game[9][9]) {
         copy_board(board,game);
         cout << "Game reset! ";
      count1=0;
      count2=0;
      count3=0;
      game_over=false;
      game_status="Playing_Game";


     }
     void get_hint(int board[9][9], int game[9][9], int solution[9][9], int row, int column,int &count2) {
         if (row < 0 || row>8 || column < 0 || column>8)
             return;
         int x = is_fixed_cell(board, row, column);
         if (x) {
             cout << "It is a fixed cell! ";
             return;
         }
         if (game[row][column] == 0) {
             game[row][column] = solution[row][column];
             cout << "Hint prvided! ";
             count2++;
         }
         else {
             cout << "Cell is already filled! ";
             return ;
         }
        

     }
     int calculate_score(int count1, int count2, int count3) {
         int score = (count1 * 5) - (count2 * 2) - (count3 * 2);
         if (score < 0) {
             score = 0;
         }
         return score;
     }
     int set_difficulty(int level) {
         if (level == -1) {
             return 30;
         }
         else if (level == 0) {
             return 40;
         }
         else if (level == 1) {
             return 50;
         }
         else {
             cout << "Invalid choice";
             return 0;
         }

     }



//main function of the game
     int main()
     {
         int game_start = 0;
         int empty_cell = 30;    //no of empty cells

         Font font;                   //loading the font into game
         if (!font.openFromFile("Poppins-Regular.ttf"))
         {
             return -1;
         }
     
         sf::RenderWindow window(sf::VideoMode({ 1100,800 }), "Sudoku");
         View view(FloatRect({ 0,0 }, { 1100,800 }));
         window.setView(view);

         Texture wood_texture;    //loading background
         wood_texture.loadFromFile("assests/wood3.jpg");

         Sprite background(wood_texture);         //Background sprite created
         background.setScale({                       //Stretch it to cover the window
             (float)window.getSize().x / wood_texture.getSize().x,
             (float)window.getSize().y / wood_texture.getSize().y
             });

        Texture icon_texture;                 //loading home icon
         icon_texture.loadFromFile("assests/home-icon.png");
         Sprite home(icon_texture);
         home.setScale({ 0.12f,0.12f });
         home.setPosition({ 855,565 });
         

         SoundBuffer correct_buffer;
         SoundBuffer wrong_buffer;
         Sound correct_sound(correct_buffer);
         Sound wrong_sound(wrong_buffer);
         SoundBuffer click_buffer;
         Sound click_sound(click_buffer);
         if (!correct_buffer.loadFromFile("audio/correct.ogg"))
         {
             return 1;
         }
         if (!wrong_buffer.loadFromFile("audio/wrong2.wav"))
         {
             return 1;
         }
         click_buffer.loadFromFile("audio/click.wav");

         //menu screen 1
         Text title(font);
         title.setString("Welcome to Sudoku!");      //text
         title.setFillColor(Color(230, 203, 168));     //beige
         title.setCharacterSize(70);
         title.setPosition({ 200,150 });
         title.setStyle(Text::Bold);

         RectangleShape play_button({ 300,80 });      //start button
         play_button.setPosition({ 400,300 });
         play_button.setFillColor(Color(75, 46, 32));

         Text play_text(font);                      //editing text of start button
         play_text.setString("Start game");
         play_text.setCharacterSize(30);
         play_text.setFillColor(Color::White);
         play_text.setPosition({ 465,320 });

         RectangleShape exit_button({ 300,80 });  //exit button
         exit_button.setPosition({ 400,430 });
         exit_button.setFillColor(Color(75, 46, 32));

         Text exit_text(font);                   //font of exit button
         exit_text.setString("Exit");
         exit_text.setCharacterSize(30);
         exit_text.setFillColor(Color::White);
         exit_text.setPosition({ 505,450 });

         //menu screen 3
         RectangleShape bottom_panel(Vector2f(500, 65));     //panel for number buttons
         bottom_panel.setPosition(Vector2f(265, 555));
         bottom_panel.setFillColor(Color(40, 45, 60));
         bottom_panel.setOutlineThickness(2);
         bottom_panel.setOutlineColor(Color::White);

         RectangleShape reset_button(Vector2f(150, 50));       //rest button
         reset_button.setPosition(Vector2f(800, 430));
         reset_button.setFillColor(Color(75, 46, 32));

         RectangleShape hint_button(Vector2f(150, 50));            //hint button
         hint_button.setPosition(Vector2f(800, 500));
         hint_button.setFillColor(Color(75, 46, 32));

         RectangleShape new_game_button(Vector2f(150, 50));         //new game button
         new_game_button.setFillColor(Color(75, 46, 32));
         new_game_button.setPosition(Vector2f(800, 360));

         Text new_game_text(font);                             //font of new game button
         new_game_text.setString("New Game");
         new_game_text.setCharacterSize(22);
         new_game_text.setFillColor(Color::White);
         new_game_text.setPosition(Vector2f(815, 370));

         Text hint_text(font);                   //font of hint button
         hint_text.setString("Hint");
         hint_text.setCharacterSize(24);
         hint_text.setFillColor(Color::White);
         hint_text.setPosition(Vector2f(855, 510));


         Text reset_text(font);                     //font of reset button
         reset_text.setString("Reset");
         reset_text.setCharacterSize(24);
         reset_text.setFillColor(Color::White);
         reset_text.setPosition(Vector2f(845, 440));
         //menu screen 2
         Text level(font);
         level.setString("Select difficulty level:");    //text
         level.setCharacterSize(60);
         level.setFillColor(Color(230, 203, 168));
         level.setPosition({ 250, 180 });

         CircleShape easy(1);
         easy.setPointCount(100);                //easy button
         easy.setScale(Vector2f(175, 37.5));      //scale to make it oval
         easy.setFillColor(Color(75, 46, 32));
         easy.setPosition(Vector2f(380, 320));

         Text easy_text(font);
         easy_text.setString("Easy");
         easy_text.setCharacterSize(25);
         easy_text.setFillColor(Color::White);
         FloatRect easy_bounds = easy_text.getLocalBounds(); 

         easy_text.setOrigin({   //set origin to centre
             easy_bounds.position.x + easy_bounds.size.x / 2,
             easy_bounds.position.y+easy_bounds.size.y/2
             });
         easy_text.setPosition(Vector2f(550, 357.5));   //setting position to centre

         CircleShape medium(1);       //medium button
         medium.setPointCount(100);
         medium.setScale(Vector2f(175, 37.5));
         medium.setFillColor(Color(75, 46, 32));
         medium.setPosition(Vector2f(380, 425));

         Text medium_text(font);         //font of medium button
         medium_text.setString("Medium");
         medium_text.setCharacterSize(25);
         medium_text.setFillColor(Color::White);
         FloatRect medium_bounds = medium_text.getLocalBounds();   //calculate dimensions to centre it
         medium_text.setOrigin({
             medium_bounds.position.x + medium_bounds.size.x / 2,
             medium_bounds.position.y + medium_bounds.size.y / 2
             });
         medium_text.setPosition(Vector2f(550, 462.5));

         CircleShape hard(1);              //hard button
         hard.setPointCount(100);
         hard.setScale(Vector2f(175, 37.5));
         hard.setFillColor(Color(75, 46, 32));
         hard.setPosition(Vector2f(380, 530));

         Text hard_text(font);
         hard_text.setString("Hard"); //font of hard button
         hard_text.setCharacterSize(25);
         hard_text.setFillColor(Color::White);
         FloatRect hard_bounds = hard_text.getLocalBounds();  //Calculate dimensins to centre it
         hard_text.setOrigin({
             hard_bounds.position.x+hard_bounds.size.x/2,
             hard_bounds.position.y+hard_bounds.size.y/2

             });
         hard_text.setPosition(Vector2f(550, 567.5));
         //menu 3 screen
         RectangleShape number_buttons[9];
         Text number_text(font);
         number_text.setCharacterSize(24);
         number_text.setFillColor(Color(255, 243, 223));
         for (int i = 0;i < 9;i++) {
             number_buttons[i].setSize(Vector2f(52, 52));
             number_buttons[i].setPosition(Vector2f(145 + i * 52, 565));
             number_buttons[i].setFillColor(Color(101, 64, 40));
             number_buttons[i].setOutlineColor(Color(220, 190, 150));
             number_buttons[i].setOutlineThickness(1);
         }

         Text number(font);
         number.setCharacterSize(30);
         number.setFillColor(Color::Black);

         Text feedback(font);
         feedback.setCharacterSize(26);
         feedback.setFillColor(Color::Red);
         feedback.setPosition({ 290,40 });
         feedback.setStyle(Text::Bold);

         Text status_text(font);
         status_text.setCharacterSize(30);
         status_text.setFillColor(Color(230, 203, 168));
         status_text.setPosition(Vector2f(700, 150));
         status_text.setStyle(Text::Bold);

         Text score_text(font);
         score_text.setCharacterSize(30);
         score_text.setFillColor(Color(230, 203, 168));
         score_text.setPosition(Vector2f(700, 200));
         score_text.setStyle(Text::Bold);

         Text mistakes_text(font);
         mistakes_text.setCharacterSize(30);
         mistakes_text.setFillColor(Color(230, 203, 168));
         mistakes_text.setPosition(Vector2f(700, 250));
         mistakes_text.setStyle(Text::Bold);


         //code for menu screen 4
         Text win_title(font);
         win_title.setString("You Won! ");
         win_title.setCharacterSize(65);
         win_title.setFillColor(Color(230,203,168)); //warm beige color
         win_title.setStyle(Text::Bold);
         win_title.setPosition({ 380,120 });

         Text win_stats_text(font);
         win_stats_text.setCharacterSize(26);
         win_stats_text.setFillColor(Color(230,203,168));
         win_stats_text.setPosition({ 320,215});

         Text win_current_score_text(font);
         win_current_score_text.setCharacterSize(32);
         win_current_score_text.setFillColor(Color::White);
         win_current_score_text.setStyle(Text::Bold);
         win_current_score_text.setPosition({ 420,270});

         Text win_high_score_text(font);
         win_high_score_text.setCharacterSize(32);
         win_high_score_text.setFillColor(Color(230,203,168));
         win_high_score_text.setStyle(Text::Bold);
         win_high_score_text.setPosition({ 415,325 });

         RectangleShape play_again_button({ 300,80 });
         play_again_button.setPosition({ 400,410 });
         play_again_button.setFillColor(Color(75,46,32));

         Text play_again_text(font);
         play_again_text.setString("Play Again");
         play_again_text.setCharacterSize(30);
         play_again_text.setFillColor(Color::White);
         play_again_text.setPosition({ 475,430 });

         while (window.isOpen())
         {

             while (const optional event = window.pollEvent())
             {
                 if (const auto* resized = event->getIf<Event::Resized>()) {
                     float window_ratio = (float)resized->size.x / resized->size.y;
                     float view_ratio = 1100.0f / 800.0f;
                     float width = 1.0f;
                     float height = 1.0f;
                     float x = 0.0f;
                     float y = 0.0f;

                     if (window_ratio > view_ratio) {
                         width = view_ratio / window_ratio;
                         x = (1.0f - width) / 2.0f;
                     }
                     else {
                         height = window_ratio / view_ratio;
                         y = (1.0f - height) / 2.0f;

                     }
                     view.setViewport(FloatRect({ x,y }, { width,height }));
                     window.setView(view);

                 }

                 if (event->is<Event::Closed>())
                 {
                     window.close();
                 }
                 if (event->is<Event::MouseButtonPressed>()) //mouse event
                 {
                     bool special_sound = false;
                     Vector2i mouse_coordinates = Mouse::getPosition(window);

                     Vector2f mouse_position = window.mapPixelToCoords(mouse_coordinates);

                     int hori = static_cast<int>(mouse_position.x);
                     int vert = static_cast<int>(mouse_position.y);

                     if (menu == 2)
                     {
                         if (hori >= 150 && hori < 600 && vert >= 80 && vert < 530)
                         {
                             selected_c = (hori - 150) / 50;
                             selected_r = (vert - 80) / 50;
                         }
                     }
                     if (menu == 2) {
                         if (game_over) {
                             feedback.setFillColor(Color::Red);
                             feedback_msg = "GAme is already completed!";
                         }
                         else {

                             for (int i = 0;i < 9;i++) {

                                 if (number_buttons[i].getGlobalBounds().contains(Vector2f(hori, vert))) {
                                     int num = i + 1;
                                     if (selected_r == -1 || selected_c == -1) {
                                         feedback.setFillColor(Color(190, 70, 60));
                                         feedback_msg = "Select a cell!";

                                     }
                                     else if (is_fixed_cell(board, selected_r, selected_c)) {
                                         feedback.setFillColor(Color(190, 70, 60));
                                         feedback_msg = "Fixed Cell!";
                                     }
                                     else {

                                         int prev_mistakes = count3;
                                         place_number(board, game, selected_r, selected_c, num, count1, count3);
                                         if (count3 > prev_mistakes) {
                                             feedback.setFillColor(Color(190, 70, 60));
                                             feedback_msg = "Wrong Move! :(";
                                             wrong_sound.play();
                                             special_sound = true;
                                         }
                                         else {
                                             feedback.setFillColor(Color(0, 128, 0));
                                             feedback_msg = "Number Placed!";
                                             correct_sound.play();
                                             special_sound = true;
                                             if (check_win(game, solution)) {
                                                 handle_win(win_stats_text, win_current_score_text, win_high_score_text);
                                             }
                                         }

                                     }
                                 }
                             }
                         }

                     }
                     if (menu == 2 && reset_button.getGlobalBounds().contains(Vector2f(hori, vert))) {
                         reset_game(board, game);
                         feedback.setFillColor(Color(230, 190, 100));
                         feedback_msg = "Game Reset!";
                     }
                     if (menu == 2 && hint_button.getGlobalBounds().contains(Vector2f(hori, vert))) {
                         if (selected_r == -1 || selected_c == -1) {
                             feedback.setFillColor(Color(190, 70, 60));
                             feedback_msg = "First select a cell!";
                         }
                         else {
                             int previous_hints = count2;
                             get_hint(board, game, solution, selected_r, selected_c, count2);


                             if (count2 > previous_hints) {
                                 feedback.setFillColor(Color(0, 128, 0));
                                 feedback_msg = "Hint provided!";
                                 if (check_win(game, solution)) {
                                     handle_win(win_stats_text, win_current_score_text, win_high_score_text);

                                 }
                             }
                             else {
                                 feedback.setFillColor(Color(190, 70, 60));
                                 feedback_msg = "Cell is fixed/filled!";
                             }
                         }
                     }
                     if (menu == 2 && home.getGlobalBounds().contains(Vector2f(hori, vert)))
                     {
                         menu = 0;
                     }
                         if (menu == 2 && new_game_button.getGlobalBounds().contains(Vector2f(hori, vert))) {
                             new_game(current_level);

                             feedback.setFillColor(Color(230,190,100));
                             feedback_msg = "New Game!";
                         }
                         if (menu == 0 && play_button.getGlobalBounds().contains(Vector2f(hori, vert)))
                         {
                             menu = 1;
                             continue;
                         }
                         if (menu == 0 && exit_button.getGlobalBounds().contains(Vector2f(hori, vert)))
                         {
                             window.close();
                         }
                         if (menu == 1 && easy.getGlobalBounds().contains(Vector2f(hori, vert)))
                         {
                             new_game(-1);
                             //set_difficulty(-1);
                             menu = 2; // sudkuko grid
                         }
                         if (menu == 1 && medium.getGlobalBounds().contains(Vector2f(hori, vert)))
                         {
                             new_game(0);
                             // set_difficulty(0);
                             menu = 2;
                         }
                         if (menu == 1 && hard.getGlobalBounds().contains(Vector2f(hori, vert)))
                         {
                             new_game(1);
                             // set_difficulty(1);
                             menu = 2;
                         }


                         //just checking might deletre it later on
                         if (menu == 3 && play_again_button.getGlobalBounds().contains(Vector2f(hori, vert)))
                         {
                             feedback_msg = "Select a cell then press 1-9 or Backspace";
                             menu = 1;
                         }
                         if (!special_sound)
                         {
                             click_sound.play();
                         }
                     }




                     //member2(keyboard event
                     if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {
                         if (menu == 2) {
                             if (game_over) {
                                 feedback.setFillColor(Color::Red);
                                 feedback_msg = "Game is already over!";
                             }
                             else {
                                 int num = 0;
                                 bool erase = false;
                                 if (keyPressed->code >= Keyboard::Key::Num1 && keyPressed->code <= Keyboard::Key::Num9) {
                                     num = static_cast<int>(keyPressed->code) - static_cast<int>(Keyboard::Key::Num1) + 1;
                                 }
                                 else if (keyPressed->code >= Keyboard::Key::Numpad1 && keyPressed->code <= Keyboard::Key::Numpad9) {
                                     num = static_cast<int>(keyPressed->code) - static_cast<int>(Keyboard::Key::Numpad1) + 1;
                                 }
                                 else if (keyPressed->code == Keyboard::Key::Backspace || keyPressed->code == Keyboard::Key::Delete) {
                                     erase = true;
                                 }

                                 if (num != 0 || erase) {
                                     if (selected_r == -1 || selected_c == -1) {
                                         feedback.setFillColor(Color(190, 70, 60));
                                         feedback_msg = "Please select a cell First!:)";
                                     }
                                     else if (is_fixed_cell(board, selected_r, selected_c)) {
                                         feedback.setFillColor(Color(190, 70, 60));
                                         feedback_msg = "It is a fixed cell :/";
                                     }
                                     else if (erase) {
                                         undo_number(board, game, selected_r, selected_c);
                                         feedback.setFillColor(Color(0, 128, 0));
                                         feedback_msg = "Number Removed successfully ^-^!";
                                     }
                                     else {
                                         int prev_mistakes = count3;
                                         place_number(board, game, selected_r, selected_c, num, count1, count3);
                                         if (count3 > prev_mistakes) {
                                             feedback.setFillColor(Color::Red);
                                             feedback_msg = "Wrong Move! :(";
                                         }
                                         else {
                                             feedback.setFillColor(Color(0, 128, 0));
                                             feedback_msg = "Number Placed!...";
                                             if (check_win(game, solution)) {
                                                 handle_win(win_stats_text, win_current_score_text, win_high_score_text);
                                             }

                                         }


                                     }


                                 }


                             }

                         }
                     }

                 }


                 window.clear();
                 window.draw(background);

                 if (menu == 0) // main screen
                 {
                     window.draw(title);
                     window.draw(play_button);
                     window.draw(play_text);
                     window.draw(exit_button);
                     window.draw(exit_text);
                 }

                 else if (menu == 1) // level screen
                 {
                     window.draw(level);

                     window.draw(easy);
                     window.draw(easy_text);
                     window.draw(medium);
                     window.draw(medium_text);
                     window.draw(hard);
                     window.draw(hard_text);
                 }
                 else if (menu == 2) // soduko screen
                 {
                     for (int r = 0;r < 9;r++)
                     {
                         for (int c = 0;c < 9;c++)
                         {
                             RectangleShape cell(Vector2f(50, 50));
                             if (r == selected_r && c == selected_c)
                             {
                                 cell.setFillColor(Color(173, 216, 230));
                             }
                             else
                             {
                                 cell.setFillColor(Color(210, 190, 160));
                             }
                             cell.setOutlineColor(Color::Black);
                             cell.setOutlineThickness(1);
                             cell.setPosition(Vector2f(150 + c * 50, 80 + r * 50));

                             window.draw(cell);
                         }
                     }
                     for (int i = 0;i <= 3;i++)
                     {
                         RectangleShape vertical_line(Vector2f(4, 9 * 50));
                         vertical_line.setFillColor(Color::Black);
                         vertical_line.setPosition(Vector2f(150 + i * 3 * 50, 80));
                         window.draw(vertical_line);

                         RectangleShape horizontal_line(Vector2f(9 * 50, 4));
                         horizontal_line.setFillColor(Color::Black);
                         horizontal_line.setPosition(Vector2f(150, 80 + i * 3 * 50));
                         window.draw(horizontal_line);


                     }
                     for (int r = 0;r < 9;r++)
                     {
                         for (int c = 0;c < 9;c++)
                         {
                             if (game[r][c] != 0)
                             {
                                 number.setString(to_string(game[r][c]));
                                 number.setPosition(Vector2f(158 + c * 50, 88 + r * 50));

                                 if (is_fixed_cell(board, r, c))
                                 {
                                     number.setFillColor(Color::Black);
                                 }
                                 else
                                 {
                                     number.setFillColor(Color::Blue);
                                 }
                                 window.draw(number);
                             }
                         }
                     }
                     score_text.setString("Score: " + to_string(calculate_score(count1, count2, count3)));
                     mistakes_text.setString("Mistakes: " + to_string(count3));
                     status_text.setString("Status: " + game_status);

                     window.draw(score_text);
                     window.draw(mistakes_text);
                     window.draw(status_text);

                     for (int i = 0;i < 9;i++) {
                         window.draw(number_buttons[i]);
                         number_text.setString(to_string(i + 1));
                         number_text.setPosition(Vector2f(164 + i * 52, 570));
                         window.draw(number_text);


                     }
                     window.draw(reset_button);
                     window.draw(reset_text);

                     window.draw(new_game_button);
                     window.draw(new_game_text);

                     window.draw(hint_button);
                     window.draw(hint_text);

                     window.draw(home);

                     feedback.setString(feedback_msg);
                     window.draw(feedback);
                 }
                 else if (menu == 3)
                 {
                     window.draw(win_title);
                     window.draw(win_stats_text);
                     window.draw(win_current_score_text);
                     window.draw(win_high_score_text);
                     window.draw(play_again_button);
                     window.draw(play_again_text);


                 }
                 window.display();
             }
         }
     