//-----------------------------------------------------------------------------------------------------------------------------------------
// PRE-PROCESSING:
//-----------------------------------------------------------------------------------------------------------------------------------------

// The necessary libraries are included here.
#include "FEHImages.h"
#include "FEHLCD.h"
#include "FEHUtility.h"
#include "FEHKeyboard.h"
#include "FEHSound.h"
#include "time.h"

// This was included becuase of a bug with LiveShare that would not let the file build without it. 
using namespace std;

// The images for the sprites are called from the native folder. 
FEHImage M("MichiganM.png"); // Reference: https://brand.umich.edu/logos/
FEHImage OSU("BlockO.png"); // Drawn on Pixilart.com

// Load music for menu and gameplay. (PROGRESSING)
FEHSound MenuMusic("MenuMusicSloopyEdit.wav"); // Reference: https://www.youtube.com/watch?v=9BcmcFYhlkU&list=RD9BcmcFYhlkU&start_radio=1
// FEHSound GameMusic("GameMusic.wav"); // Was Considering

// Constants for music times
float music_start = 0.0;
const float MENU_MUSIC_DURATION = 73.7; // Duration of the menu music in seconds
bool menu_music_playing = false;

//-----------------------------------------------------------------------------------------------------------------------------------------
// (ROWAN) STAT CLASS:
//-----------------------------------------------------------------------------------------------------------------------------------------

// The 'statsc' class type is used to store the number of wins and the fastest time out for each player.
class statsc
{
    // 'Owins' and 'Otime' are Ohio State's wins and times.
    // 'Mwins' and 'Mtime' are Michigan's wins and times.
    public:
    int Owins;
    int Mwins;
    float Otime;
    float Mtime;
    // The 'statsc' builder function initializes the variables for the statistics
    // on the menu page.
    statsc()
    {
        Owins = 0;
        Mwins = 0;
        Otime = 20.0;
        Mtime = 20.0;
    }
};

//-----------------------------------------------------------------------------------------------------------------------------------------
// (SHAUN) SPRITE CLASS FOR OHIO STATE:
//-----------------------------------------------------------------------------------------------------------------------------------------

// This class is used to generate the OSU avatar at the indicated coordinates on the screen. 
class Buckeye
{
    private:
    int x;
    int y;

    public:
    Buckeye(int x = 0, int y = 0);
    void GenerateOhio(int x1, int y1);
};

Buckeye::Buckeye(int x1, int y1)
{
    x = x1;
    y = y1;
}

void Buckeye::GenerateOhio(int x1, int y1)
{
    // The OSU sprite image is drawn to the screen. 
    // For reference, the image also has a radius of 10 pixels.  
    OSU.Draw(x1 - 10, y1 - 10);
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (SHAUN) SPRITE CLASS FOR MICHIGAN:
//-----------------------------------------------------------------------------------------------------------------------------------------

// This class is used to generate the Michigan avatar at the indicated coordinates on the screen. 
// Unlike the OSU sprite, the Michigan sprite consists of multiple layers of circles and an 'm' drawn in on top. 
// The variable 'r' is used to define the radius of the circles. 
class TTUN
{
    private:
    int x;
    int y;
    int r;

    public:
    TTUN(int x = 0, int y = 0, int r = 10);
    void GenerateTTUN(int x2, int y2, int r2);
};

TTUN::TTUN(int x2, int y2, int r2)
{
    x = x2;
    y = y2;
    r = r2;
}

void TTUN::GenerateTTUN(int x2, int y2, int r) {
    
    // This block generates the shapes for the Michigan sprite. 
    LCD.SetFontColor(BLUE);
    LCD.FillCircle(x2, y2, r);
    LCD.SetFontColor(WHITE);
    LCD.DrawCircle(x2, y2, r);
    LCD.SetFontColor(DARKBLUE);
    LCD.FillCircle(x2, y2, r - 2);
    
    // The 'm' is drawn in on top of the circles. 
    M.Draw(x2 - 7, y2 - 5);
}


// The function prototypes are given here. For an overview of each function, see the function definition section.
// (Rowan) Functions
int Menu();
int game(int turn, statsc *stats);
void quit();
void statsf(statsc *stats);
void instructions();
void credits();
void exit_button();

// (Shaun) Functions
void DrawMaze();
bool clockCollision (int x1, int y1);
bool hitsRect(int x1, int y1, int left, int top, int right, int bottom);
bool WallCollision(int x1, int y1);
float GameClock(float);
void DispClock(float);
void startMenuMusic(); 
void updateMenuMusic();

//-----------------------------------------------------------------------------------------------------------------------------------------
// MAIN FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// The main program is initialized.
int main()
{
    // The variables 'choice' and 'turn' are used to keep track of the user's menu selection and which team's turn it is to be 'it'.
    // 'Turn' is initialized to 1 so that Ohio State starts by default. (This is on purpose, go Bucks!)
    int choice, turn=1;
    
    // A version of the 'statsc' class called 'stats' is declared to save the information from each round.
    statsc stats;
    
    // The main 'while' loop runs indefinitely until the user selects 'quit'.
    while(true)
    {
        // The main menu is displayed using the 'menu' function. 
        choice = Menu();

        // This 'switch-case' structure determines what to do with the returned value from 'menu'. 
        switch (choice) 
        {
            case 0: quit(); return 0; // Quit.
            case 1: turn = game(turn, &stats); break; // Run the game.
            case 2: statsf(&stats); break; // Display 'stats' screen. 
            case 3: instructions(); break; // Display 'How to Play' screen.
            case 4: credits(); break; // Display 'Credits' screen.
        }   
    }
}


//-----------------------------------------------------------------------------------------------------------------------------------------
// FUNCTION DEFINITIONS:
//-----------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------
// (SHAUN + ROWAN) MAIN GAME FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// Inputs: 'turn' recorder variable, pointer to the 'statsc' class type 'stats'.
int game(int turn, statsc *stats)
{
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();

    // This 'if - else if' structure reads the 'turn' variable in order to determine whose turn it is to be 'it'.
    if (turn ==1)
    {
        // Ohio chases Michigan.
        // Brief instructions are printed to the screen.
        LCD.SetFontColor(RED);
        LCD.SetFontScale(1);
        LCD.WriteAt("Ohio's Turn! Tag Michigan!", 5, 110);
        Sleep(3000);
        LCD.Clear();
    }
    else if (turn ==2)
    {
        // Michigan chases Ohio.
        // Brief instructions are printed to the screen.
        LCD.SetFontColor(BLUE);
        LCD.SetFontScale(1);
        LCD.WriteAt("Michigan's Turn! Tag Ohio!", 5, 110);
        Sleep(3000);
        LCD.Clear();
    }

    // The following variables are declared to record the x and y coordinates of the players.
    // Ohio starts at (50,120).
    int x1 = 50, y1 = 120;

    // Michigan starts at (270,120)
    int x2 = 270, y2 = 120;

    // The radius of the circles is defined.
    const int r = 10;

    // The background for the game is called and drawn. 
    FEHImage field("Playingfield.png"); // Drawn on Pixilart.com
    field.Draw(0, 0);

    // The rectangular obstacles are drawn to the screen with this funciton. 
    DrawMaze();

    // Lines marking the borders are drawn in the simulator.
    LCD.SetFontColor(WHITE);
    LCD.DrawHorizontalLine( 0, 1, 319 );
    LCD.DrawHorizontalLine( 239, 1, 319 );
    LCD.DrawVerticalLine(0, 1, 239);
    LCD.DrawVerticalLine(319, 1, 239);

    // The players' characters are drawn in the simulator with their respective functions.
    Buckeye Buckeye1(x1, y1);
    Buckeye1.GenerateOhio(x1, y1);

    TTUN TTUN1(x2, y2, r);
    TTUN1.GenerateTTUN(x2, y2, r);
    LCD.Update();
    
    // The variable 'start_time' records the time that the round began.
    float start_time = TimeNow();

    // The following 'while' structure is the heart of the game.
    // This structure allows for character movement, records when a player is tagged, and sets the time limit.
    while (true) {

        // The countdown timer is displayed on the screen. 
        DispClock(start_time);

        // OHIO MOVEMENT
        // The program waits until W,A,S, or D is pressed and moves the avatar accordingly.
        // The 'if' statements in the middle of the movement mechanic set the borders of the game.
        // The 'if' statements also 'snap' the avatar to the borders when they get close to improve the collision mechanics. 
        // The 'else if' statement is included to erase a buffer between the sprites and the walls of the obstacles. 

        // 'moved' is used to record whether or not a movement was completed. 
        bool moved = false;

        // Ohio movement: W, A, S, D
        if (Keyboard.isPressed(KEY_W))
        {
            if (y1 > 11 && !clockCollision(x1, y1 - 2) && !WallCollision(x1, y1 - 2))
            {
                y1 -= 2;
                if (y1 < 11) y1 = 11;
                moved = true;
            }
            else if (y1 > 11 && !clockCollision(x1, y1 - 1) && !WallCollision(x1, y1 - 1))
            {
                y1 -= 1;
                moved = true;
            }
        }

        if (Keyboard.isPressed(KEY_A))
        {
            if (x1 > 11 && !clockCollision(x1 - 2, y1) && !WallCollision(x1 - 2, y1))
            {
                x1 -= 2;
                if (x1 < 11) x1 = 11;
                moved = true;
            }
            else if (x1 > 11 && !clockCollision(x1 - 1, y1) && !WallCollision(x1 - 1, y1))
            {
                x1 -= 1;
                moved = true;
            }
        }

        if (Keyboard.isPressed(KEY_D))
        {
            if (x1 < 308 && !clockCollision(x1 + 2, y1) && !WallCollision(x1 + 2, y1))
            {
                x1 += 2;
                if (x1 > 308) x1 = 308;
                moved = true;
            }
            else if (x1 < 308 && !clockCollision(x1 + 1, y1) && !WallCollision(x1 + 1, y1))
            {
                x1 += 1;
                moved = true;
            }
        }

        if (Keyboard.isPressed(KEY_S))
        {
            if (y1 < 228 && !clockCollision(x1, y1 + 2) && !WallCollision(x1, y1 + 2))
            {
                y1 += 2;
                if (y1 > 228) y1 = 228;
                moved = true;
            }
            else if (y1 < 228 && !clockCollision(x1, y1 + 1) && !WallCollision(x1, y1 + 1))
            {
                y1 += 1;
                moved = true;
            }
        }

        // MICHIGAN MOVEMENT
        // Arrow Keys
        if (Keyboard.isPressed(KEY_UP))
        {
            if (y2 > 11 && !clockCollision(x2, y2 - 2) && !WallCollision(x2, y2 - 2))
            {
                y2 -= 2;
                if (y2 < 11) y2 = 11;
                moved = true;
            }
            else if (y2 > 11 && !clockCollision(x2, y2 - 1) && !WallCollision(x2, y2 - 1))
            {
                y2 -= 1;
                moved = true;
            }
        }

        if (Keyboard.isPressed(KEY_LEFT))
        {
            if (x2 > 11 && !clockCollision(x2 - 2, y2) && !WallCollision(x2 - 2, y2))
            {
                x2 -= 2;
                if (x2 < 11) x2 = 11;
                moved = true;
            }
            else if (x2 > 11 && !clockCollision(x2 - 1, y2) && !WallCollision(x2 - 1, y2))
            {
                x2 -= 1;
                moved = true;
            }
        }

        if (Keyboard.isPressed(KEY_RIGHT))
        {
            if (x2 < 308 && !clockCollision(x2 + 2, y2) && !WallCollision(x2 + 2, y2))
            {
                x2 += 2;
                if (x2 > 308) x2 = 308;
                moved = true;
            }
            else if (x2 < 308 && !clockCollision(x2 + 1, y2) && !WallCollision(x2 + 1, y2))
            {
                x2 += 1;
                moved = true;
            }
        }

        if (Keyboard.isPressed(KEY_DOWN))
        {
            if (y2 < 228 && !clockCollision(x2, y2 + 2) && !WallCollision(x2, y2 + 2))
            {
                y2 += 2;
                if (y2 > 228) y2 = 228;
                moved = true;
            }
            else if (y2 < 228 && !clockCollision(x2, y2 + 1) && !WallCollision(x2, y2 + 1))
            {
                y2 += 1;
                moved = true;
            }
        }

        // If a movement is performed, the entire screen is cleared and everything is drawn in again. 
        // This was done so that a background could be implemented without having to worry about the avatars drawing black over the screen.  
        if (moved)
        {
            LCD.Clear();
            field.Draw(0, 0);
            DrawMaze();
            LCD.SetFontColor(WHITE);
            LCD.DrawHorizontalLine(0, 1, 319);
            LCD.DrawHorizontalLine(239, 1, 319);
            LCD.DrawVerticalLine(0, 1, 239);
            LCD.DrawVerticalLine(319, 1, 239);
            DispClock(start_time);
            Buckeye1.GenerateOhio(x1, y1);
            TTUN1.GenerateTTUN(x2, y2, r);
        }

        // The 'GameClock' function takes the variable 'start_time' as an input and returns the amount of elapsed time for a round.
        float timeAlive = GameClock(start_time);
    
        // TIMER
        // If the elapsed time reaches 20 seconds..
        if(timeAlive >= 20)
        {
            // If it is currently Ohio's turn...
            if (turn ==1)
            {
                // Michigan scores a point and a 'game over' message is printed to the screen.
                stats->Mwins++;
                LCD.Clear();
                LCD.SetFontColor(WHITE);
                LCD.SetFontScale(1);
                LCD.WriteAt("Time's Up! Michigan Won!", 20, 110);
                LCD.Update();
                Sleep(2000);

                // The 'game' function returns 2 so that the next round starts with Michigan.
                return 2;
            }
        
            // If it is currently Michigan's turn...
            if (turn ==2)
            {
                // Ohio scores a point and a 'game over' message is printed to the screen.
                stats->Owins++;
                LCD.Clear();
                LCD.SetFontColor(WHITE);
                LCD.SetFontScale(1);
                LCD.WriteAt("Time's Up! Ohio Won!", 35, 110);
                LCD.Update();
                Sleep(2000);
            
                // The 'game' function returns 1 so that the next round starts with Ohio.
                return 1;
            }
        }

        // TAG MECHANIC
        // The following logic checks if the players have collided.
        // The program achieves this by using the equation:
        // sqrt((x1-x2)^2 + (y1-y2)^2) <= 2r or (x1-x2)^2 + (y1-y2)^2 <= (2r)^2
        // This equation was derived from the pythagorean theorem and solves for the straight line distance between the two circles.
        // If the distance is less than 20 (2x the radius), then the program considers the players to have collided.
        
        // This block solves for the distance between the coordinates. 
        int dx = x1 - x2;
        int dy = y1 - y2;

        // If the avatars collide...
        if ((dx * dx) + (dy * dy) <= (2 * r) * (2 * r))
        {
            // A 'game over' message is printed to the screen.
            LCD.SetFontColor(WHITE);
            LCD.SetFontScale(1);
            LCD.WriteAt("TAGGED!", 120, 60);
            LCD.Update();
            Sleep(2000);
            
            // If it is currently Ohio's turn...
            if (turn ==1)
            {
                // Ohio scores a point.
                stats->Owins++;
                
                // This 'if' statement determines whether Michigan has experienced its quickest 'out' so far.
                if (timeAlive < stats->Mtime)
                {
                    // The time is recorded to 'stats'.
                    stats->Mtime = timeAlive;
                }

                // The 'game' function returns 2 so that the next round starts with Michigan.
                return 2;
            }

            // If it is currently Michigan's turn...
            if (turn ==2)
            {
                // Michigan scores a point.
                stats->Mwins++;
                // This 'if' statement determines whether Ohio has experienced its quickest 'out' so far.
                if (timeAlive < stats->Otime)
                {
                    // The time is recorded to 'stats'.
                    stats->Otime = timeAlive;
                }
                // The 'game' function returns 1 so that the next round starts with Ohio.
                return 1;
            }
        }
        LCD.Update();
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (ROWAN) GAMECLOCK FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// Inputs: 'start_time'.
float GameClock(float start_time)
{
    // The elapsed time is determined by subtracting the starting time from the current time.
    float t_elapsed = TimeNow()-start_time;
    // The elapsed time is returned as a float point variable.
    return t_elapsed;
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (ROWAN) MENU FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// This function is used to display the main menu to the screen. 
int Menu()
{
    LCD.Clear();
    LCD.SetFontScale(1);

    if (!menu_music_playing)
    {
        startMenuMusic();
    }

    // An image is called as a background for the menu screen.
    FEHImage helmets("stadium.png"); // Created using Google's Gemini
    helmets.Draw(0, 0);

    // 'PLAY' button is created.
    FEHIcon::Icon play_button;
    play_button.SetProperties("PLAY", 70, 80, 80, 40, GREEN, WHITE);
    play_button.Draw();

    // 'QUIT' button is created.
    FEHIcon::Icon quit_button;
    quit_button.SetProperties("QUIT", 170, 80, 80, 40, RED, WHITE);
    quit_button.Draw();

    // 'STATS' button is created.
    FEHIcon::Icon stats_button;
    stats_button.SetProperties("STATS", 70, 130, 180, 30, WHITE, WHITE);
    stats_button.Draw();

    // 'How To Play' button is created.
    FEHIcon::Icon instructions_button;
    instructions_button.SetProperties("How To Play", 70, 170, 180, 30, WHITE, WHITE);
    instructions_button.Draw();

    // 'Credits' button is created.
    FEHIcon::Icon credits_button;
    credits_button.SetProperties("Credits", 70, 210, 180, 30, GRAY, GRAY);
    credits_button.Draw();

    // The title is printed to the screen.
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(2);
    LCD.WriteAt("THE Game", 60, 20);
    
    // The 'm' in 'Game' is crossed out.
    LCD.SetFontColor(RED);
    LCD.WriteAt("X", 204,23);
    LCD.Update();
    
    // The variables 'x' and 'y' are initialized to track the cursor.
    float x, y;


    // This 'while' loop determines whether any of the icons on the menu page have been selected.
    while (true)
    {
        LCD.Update();
        updateMenuMusic();
        
        // This 'if' structure detects when the user clicks on the screen.
        if (LCD.Touch(&x, &y))
        {
            // This 'if' structure detects where the user has clicked.
            if (play_button.Pressed(x, y, 0))
            {
                // 'menu' returns 1 for PLAY.
                
                MenuMusic.pause(); // Stop Menu Music
                menu_music_playing = false; // Stop menu music
                
                return 1;
            }

            else if (quit_button.Pressed(x, y, 0))
            {
                // 'menu' returns 0 for QUIT.
                
                MenuMusic.pause(); // Stop Menu Music
                menu_music_playing = false; // Stop menu music

                return 0;
            }

            else if (stats_button.Pressed(x, y, 0))
            {
                // 'menu' returns 2 for STATS.
                return 2;

            }

            else if (instructions_button.Pressed(x, y, 0))
            {
                // 'menu' returns 3 for How To Play.
                return 3;

            }

            else if (credits_button.Pressed(x, y, 0))
            {
                // 'menu' returns 4 for Credits.
                return 4;
            }
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (ROWAN) STATS FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// The statistics for each round are printed to the screen. 
// Inputs: Pointer to the class 'stats'.
void statsf(statsc *stats)
{
    // The categories are displayed. 
    // 'stats' tracks the number of wins and the fastest time out for each user.
    LCD.Clear();
    LCD.SetFontScale(0.5);
    LCD.SetFontColor(WHITE);
    LCD.WriteRC("Michigan Wins:",2,0);
    LCD.WriteRC("Michigan Fastest Loss:",4,0);
    LCD.WriteRC("Ohio Wins:",9,0);
    LCD.WriteRC("Ohio Fastest Loss:",11,0);

    // The variables from 'stats' are called to fill in the page.
    // The 'if' structure determines whether or not a time has been set. If not, the slot is initialized to "--.---".
    LCD.WriteRC(stats->Mwins,2,30);
    if (stats-> Mtime == 20.000)
    {
        LCD.WriteRC("--.---",4,30);
    } 
    else 
    {
        LCD.WriteRC(stats->Mtime,4,30);
    }

    LCD.WriteRC(stats->Owins,9,30);
    if (stats-> Otime == 20.000)
    {
        LCD.WriteRC("--.---",11,30);
    } 
    else 
    {
        LCD.WriteRC(stats->Otime,11,30);
    }

    // The following block sets up the different achievements that the players can earn.
    // The achievements are printed under stats in gray and turn green once the conditions for each have been met.
    
    // Achivement for getting tagged in less than 5 seconds.
    LCD.SetFontColor(GRAY);
    if (stats->Mtime < 5 || stats-> Otime<5)
    {
        LCD.SetFontColor(GREEN);
    }

    LCD.WriteRC("Achievement Unlocked: Make it Quick",15,0);
    LCD.WriteRC("(Get tagged in under 5 seconds)",16,0);
    
    // Achivement for leading by 10 wins or more.
    LCD.SetFontColor(GRAY);
    if (stats-> Mwins - stats-> Owins >= 10 || stats-> Owins - stats-> Mwins >= 10)
    {
        LCD.SetFontColor(GREEN);
    }
    
    LCD.WriteRC("Achievement Unlocked: Stop the Bleeding",18,0);
    LCD.WriteRC("(Lead by 10 wins)",19,0);
    
    // Achivement for playing 50 rounds or more.
    LCD.SetFontColor(GRAY);
    if (stats-> Mwins+stats-> Owins >= 50)
    {
        LCD.SetFontColor(GREEN);
    }

    LCD.WriteRC("Achievement Unlocked: You're still here?",21,0);
    LCD.WriteRC("(Play 50 games or more in one session)",22,0);

    // The 'exit_button' function is called to give the user the option to return to the menu screen.
    exit_button();
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (ROWAN) CREDITS FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// The credits and references page is written to the screen. 
void credits()
{
    // Print the credits page. 
    LCD.Clear();
    LCD.SetFontScale(1);
    LCD.SetFontColor(DARKSEAGREEN);
    LCD.WriteAt("DOOMSDAY GAMES",70,0);
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(0.5);
    LCD.WriteAt("Developed by Rowan Downie and Shaun Thomas", 30, 40);
    LCD.WriteAt("References / Sources:", 30, 80);
    LCD.WriteAt("- OSU FEH 1281.01 SDP Simulator Tutorials", 30, 100);
    LCD.WriteAt("- VSCode Copilot", 30, 120);
    LCD.WriteAt("- Field and OSU sprite drawn using Pixilart.com", 30, 140);
    LCD.WriteAt("- Menu image created using Google's Gemini", 30, 160);
    LCD.WriteAt("- Michigan M sourced from:", 30, 180);
    LCD.WriteAt("  https://brand.umich.edu/logos/", 30, 190);
    LCD.WriteAt("- \"Hang on Sloopy\" sourced from:", 30, 210);
    LCD.WriteAt("  https://www.youtube.com/watch?v=9BcmcFYh", 30, 220);
    LCD.WriteAt("  lkU&list=RD9BcmcFYhlkU&start_radio=1", 30, 230);
    
    // The 'exit_button' function is called to give the user the option to return to the menu screen.
    exit_button();
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (ROWAN) INSTRUCTIONS FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// The instructions and keybinds for 'THE Game' are printed to the screen. 
void instructions()
{
    // The rules and keybinds are displayed. 
    LCD.Clear();
    LCD.SetFontScale(0.5);
    LCD.SetFontColor(WHITE);
    LCD.Write("\n");
    LCD.Write("Keybinds:\n\nOhio State - WASD to move.\n\n\nMichigan - Arrow Keys to move.\n\n\n");
    LCD.Write("Rules:\n\nTHE Game is a turn-based tag game where each player will be given the opportunity to tag the other.\n\n\nThe chaser has 20 seconds to tag their opponent. If the opponent is not tagged within that time, the    opponent wins a point.\n\n\nIf the chaser catches the other user before the     time is up, the chaser wins a point.\n\n\nThe amount of wins and the quickest time tagged by  each player is recorded under 'stats'.\n\n\n(Also check out the achievements under 'stats'!)");

    // The 'exit_button' function is called to give the user the option to return to the menu screen.
    exit_button();
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (ROWAN) QUIT FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// The program terminates after writing a closing message. 
void quit()
{
    // A closing message is printed to the screen. 
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(1);
    LCD.WriteAt("Thanks for Playing!",48,111);
    Sleep(3000);
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (ROWAN) EXIT BUTTON FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// This function is used on multiple menu pages to allow the user to return to the main menu. 
void exit_button()
{
    // This function sets up a universal exit button that quits the current page and sends the user back to the main menu.
    // 'x' and 'y' are initialized to track the mouse coordinates.
    int x, y;
    
    // The button is drawn to the screen in the upper right-hand corner.
    FEHIcon::Icon Exit;
    LCD.SetFontScale(1);
    Exit.SetProperties("X", 306, 2, 12, 12, BLACK, RED);
    Exit.Draw();
    LCD.Update();
    
    // This 'while' loop and 'if' statement structure checks to see if the button has been clicked.
    while (true)
    {
        LCD.Update();
        if (LCD.Touch(&x, &y))
        {
            if (Exit.Pressed(x, y, 0))
            {
                // If the icon has been pressed, go back to the main menu.
                break;
            }
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (SHAUN) CLOCK DISPLAY FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// The countdown timer is displayed in the center of the screen so the users know how much time is left in the round. 
void DispClock(float start_time)
{
    // 'time_remaining' calculates the amount of time left by subtracting the elapsed time from 20. 
    float time_remaining = 20.0 - GameClock(start_time);

    // The box containing the timer is drawn to the screen. 
    LCD.SetFontColor(WHITE);
    LCD.DrawRectangle(120, 110, 80, 30);
    LCD.SetFontColor(BLACK);
    LCD.FillRectangle(121, 111, 78, 28);
        
    // The timer changes color based on the time remaining.
    if (time_remaining < 5.0)
    {
        LCD.SetFontColor(RED); 
    }
    else if (time_remaining < 10.0)
    {
        LCD.SetFontColor(YELLOW);
    }
    else
    {
        LCD.SetFontColor(GREEN);
    }
    
    // The time is displayed to the screen. 
    LCD.WriteAt(time_remaining, 125, 115);
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (SHAUN) CLOCK COLLISION FUNCTION:
//-----------------------------------------------------------------------------------------------------------------------------------------

// A seperate collision function for the clock was created for debugging purposes. 
bool clockCollision (int x1, int y1)
{
    // 'hitsRect' was used to determine the collision boundaries. 
    return hitsRect(x1, y1, 120, 110, 200, 140);
}

//-----------------------------------------------------------------------------------------------------------------------------------------
// (SHAUN) MAZE / COLLISION FUNCTIONS:
//-----------------------------------------------------------------------------------------------------------------------------------------

// This function creates a maze to make the game more engaging. 
void DrawMaze()
{
    // Draw L-Shape in the Top Left.
        // Side Rectangle
        LCD.SetFontColor(WHITE);
        LCD.DrawRectangle(65, 25, 100, 30);
        LCD.SetFontColor(DARKSEAGREEN);
        LCD.FillRectangle(66, 26, 98, 28);

        // Top Rectangle
        LCD.SetFontColor(WHITE);
        LCD.DrawRectangle(65, 25, 30, 100);
        LCD.SetFontColor(DARKSEAGREEN);
        LCD.FillRectangle(66, 26, 28, 98);

    // Cover up the overlap
    LCD.FillRectangle(66, 26, 42, 28);

    // Draw Square in the Bottom Left
    LCD.SetFontColor(WHITE);
    LCD.DrawRectangle(65, 165, 80, 50);
    LCD.SetFontColor(DARKSEAGREEN);
    LCD.FillRectangle(66, 166, 78, 48);

    // Draw Rectangle on the Right Side (NOTE: Difference to create tight space is 25 px)
    LCD.SetFontColor(WHITE);
    LCD.DrawRectangle(235, 25, 20, 190);
    LCD.SetFontColor(DARKSEAGREEN); 
    LCD.FillRectangle(236, 26, 18, 188);

    // Draw Upside Down T shape in the bottom center
        // Bottom Horizontal Rectangle
        LCD.SetFontColor(WHITE);
        LCD.DrawRectangle(170, 205, 40, 10);
        LCD.SetFontColor(DARKSEAGREEN);
        LCD.FillRectangle(171, 206, 38, 8);

        // Top Vertical Rectangle
        LCD.SetFontColor(WHITE);
        LCD.DrawRectangle(185, 175, 10, 40);
        LCD.SetFontColor(DARKSEAGREEN);
        LCD.FillRectangle(186, 176, 8, 38);

    // Erase the Overlap
    LCD.SetFontColor(DARKSEAGREEN);
    LCD.FillRectangle(180, 206, 20, 8);

}

// Coordinate Ranges for the maze:
    // Top Left L-Shape: x 65-95 for y 25-125, x 65-165 for y 25-55
    // Bottom Left Square: x 65-145 for y 165-215
    // Right Side Rectangle: x 235-255 for y 25-215
    // Bottom Center Upside Down T: x 170-210 for y 205-215, x 185-195 for y 175-215


// Checks if a rectangle (left, top, right, bottom) grown by the sprite radius on every side contains the point (x1, y1).
// 'buffer' means the whole circle is checked, not just its center.
bool hitsRect(int x1, int y1, int left, int top, int right, int bottom)
{
    const int buffer = 10; // sprite radius
    return x1 >= left - buffer && x1 <= (right-1) + buffer && y1 >= top - buffer && y1 <= (bottom-1) + buffer;
}

// Returns true if a player centred at (x1, y1) overlaps any maze wall.
bool WallCollision(int x1, int y1) {

    // Top Left L-Shape
    if (hitsRect(x1, y1, 65, 25, 95, 125) || hitsRect(x1, y1, 65, 25, 165, 55)){
        return true;
    }

    // Bottom Left Square
    if (hitsRect(x1, y1, 65, 165, 145, 215)) {
        return true;
    }

    // Right Side Rectangle
    if (hitsRect(x1, y1, 235, 25, 255, 215)) {
        return true;
    }

    // Bottom Center Upside Down T
    if (hitsRect(x1, y1, 170, 205, 210, 215) || hitsRect(x1, y1, 185, 175, 195, 215)) {
        return true;
    }

    return false;
}


//-----------------------------------------------------------------------------------------------------------------------------------------
// (SHAUN) MUSIC FUNCTIONS:
//-----------------------------------------------------------------------------------------------------------------------------------------

// Menu Music is played when the menu opens
void startMenuMusic()
{
    MenuMusic.restart();
    MenuMusic.play();
    music_start = TimeNow();

    menu_music_playing = true;

}

// Call on every pass of a waiting loop: restarts the track when it has finished.
void updateMenuMusic()
{
    if (TimeNow() - music_start >= MENU_MUSIC_DURATION)
    {
        startMenuMusic();         // play it again and reset the start time
    }
}
