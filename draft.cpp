#include "FEHImages.h"
#include "FEHLCD.h"
#include "FEHUtility.h"
#include "FEHKeyboard.h"

class statsc
{
    public:
        int Owins;
        int Mwins;
        float Otime;
        float Mtime;
        
    statsc()
    {
        Owins = 0;
        Mwins = 0;
        Otime = 30.0;
        Mtime = 30.0;
    }
};

float GameClock(float);
int Menu();
int game(int turn, statsc *stats);
void statsf(statsc *stats);
void instructions();
void credits();
void exit_button();

int main() 
{
    int choice, turn=1;
    statsc stats;

    while(true)
    {
        choice = Menu();
        if (choice ==0)
        {
            LCD.Clear();
            LCD.SetFontColor(WHITE);
            LCD.SetFontScale(1);
            LCD.WriteAt("Thanks for Playing!",48,111);
            Sleep(3000);
            return(0);
        }
        if (choice ==1)
        {
            turn = game(turn, &stats);
        }
        if (choice ==2)
        {
            statsf(&stats);
        }
        if (choice ==3)
        {
            instructions();
        }
        if (choice ==4)
        {
            credits();
        }
    }
}

int game(int turn, statsc *stats)
{
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    if (turn ==1)
    {   
        LCD.SetFontColor(RED);
        LCD.SetFontScale(1);
        LCD.WriteAt("Ohio's Turn! Tag Michigan!", 5, 110);
        Sleep(3000);
        LCD.Clear();
    }
    else if (turn ==2)
    {
        LCD.SetFontColor(BLUE);
        LCD.SetFontScale(1);
        LCD.WriteAt("Michigan's Turn! Tag Ohio!", 5, 110);
        Sleep(3000);
        LCD.Clear();
    }
    
    int x1 = 50, y1 = 110;
    int x2 = 270, y2 = 110;
    int r = 10;

    LCD.SetFontColor(WHITE);
    LCD.DrawHorizontalLine( 1, 1, 319 );
    LCD.DrawHorizontalLine( 239, 1, 319 );
    LCD.DrawVerticalLine(1, 1, 239);
    LCD.DrawVerticalLine(319, 1, 239);

    LCD.SetFontColor(RED);
    LCD.DrawCircle(x1, y1, r);
    LCD.FillCircle(x1, y1, r);
    LCD.SetFontColor(BLUE);
    LCD.DrawCircle(x2, y2, r);
    LCD.FillCircle(x2, y2, r);
    LCD.Update();

    float start_time;
    start_time = TimeNow();

    while (true) {
        if(Keyboard.isPressed(KEY_W))
        {
            LCD.SetFontColor(BLACK);
            LCD.FillCircle(x1, y1, r);
            if (12 < y1)
            {
            y1-=2;
            }
            LCD.SetFontColor(RED);
            LCD.FillCircle(x1, y1, r);
        }
        if(Keyboard.isPressed(KEY_A))
        {
            LCD.SetFontColor(BLACK);
            LCD.FillCircle(x1, y1, r);
            if (12 < x1)
            {
            x1-=2;
            }
            LCD.SetFontColor(RED);
            LCD.FillCircle(x1, y1, r);
        }
        if(Keyboard.isPressed(KEY_D))
        {
            LCD.SetFontColor(BLACK);
            LCD.FillCircle(x1, y1, r);
            if (308 > x1)
            {
            x1+=2;
            }
            LCD.SetFontColor(RED);
            LCD.FillCircle(x1, y1, r);
        }
        if(Keyboard.isPressed(KEY_S))
        {
            LCD.SetFontColor(BLACK);
            LCD.FillCircle(x1, y1, r);
            if (228 > y1)
            {
            y1+=2;
            }
            LCD.SetFontColor(RED);
            LCD.FillCircle(x1, y1, r);
        }
        if(Keyboard.isPressed(KEY_UP))
        {
            LCD.SetFontColor(BLACK);
            LCD.FillCircle(x2, y2, r);
            if (12 < y2)
            {
            y2-=2;
            }
            LCD.SetFontColor(BLUE);
            LCD.FillCircle(x2, y2, r);
        }

        if(Keyboard.isPressed(KEY_LEFT))
        {
            LCD.SetFontColor(BLACK);
            LCD.FillCircle(x2, y2, r);
            if (12 < x2)
            {
            x2-=2;
            }
            LCD.SetFontColor(BLUE);
            LCD.FillCircle(x2, y2, r);
        }
        if(Keyboard.isPressed(KEY_RIGHT))
        {
            LCD.SetFontColor(BLACK);
            LCD.FillCircle(x2, y2, r);
            if (308 > x2)
            {
            x2+=2;
            }
            LCD.SetFontColor(BLUE);
            LCD.FillCircle(x2, y2, r);
        }

        if(Keyboard.isPressed(KEY_DOWN))
        {
            LCD.SetFontColor(BLACK);
            LCD.FillCircle(x2, y2, r);
            if (228 > y2)
            {
            y2+=2;
            }
            LCD.SetFontColor(BLUE);
            LCD.FillCircle(x2, y2, r);
        }

        float timeAlive;
        timeAlive = GameClock(start_time);

        if(timeAlive >= 20)
        {
             if (turn ==1)
            {
                stats->Mwins++;
                LCD.Clear();
                LCD.SetFontColor(WHITE);
                LCD.SetFontScale(1);
                LCD.WriteAt("Time's Up! Michigan Won!", 20, 110);
                LCD.Update();
                Sleep(2.0);
                return 2;
            }
            if (turn ==2)
            {
                stats->Owins++;
                LCD.Clear();
                LCD.SetFontColor(WHITE);
                LCD.SetFontScale(1);
                LCD.WriteAt("Time's Up! Ohio Won!", 35, 110);
                LCD.Update();
                Sleep(2.0);
                return 1;
            }
        }

        int dx = x1 - x2;
        int dy = y1 - y2;
        if ((dx * dx) + (dy * dy) <= (2 * r) * (2 * r))
        {
            LCD.SetFontColor(WHITE);
            LCD.SetFontScale(1);
            LCD.WriteAt("TAGGED!", 120, 110);
            LCD.Update();
            Sleep(2.0);

            if (turn ==1)
            {
                stats->Owins++;
                if (timeAlive < stats->Mtime)
                {
                    stats->Mtime = timeAlive;
                }
                return 2;
            }
            if (turn ==2)
            {
                stats->Mwins++;
                if (timeAlive < stats->Otime)
                {
                    stats->Otime = timeAlive;
                }
                return 1;
            }
            break;
        }
        LCD.Update();
    }
}

float GameClock(float start_time)
{
    float t_now;
    t_now=TimeNow()-start_time;
    return t_now;
}

int Menu()
{
    LCD.Clear();

    
    FEHImage helmets("OhioState.png");
    helmets.Draw(0, 0);

    FEHIcon::Icon play_button;
    FEHIcon::Icon quit_button;
    FEHIcon::Icon stats_button;
    FEHIcon::Icon instructions_button;
    FEHIcon::Icon credits_button;

    LCD.SetFontScale(1);
    play_button.SetProperties("PLAY", 70, 80, 80, 40, GREEN, WHITE);
    quit_button.SetProperties("QUIT", 170, 80, 80, 40, RED, WHITE);
    stats_button.SetProperties("STATS", 70, 130, 180, 30, WHITE, WHITE);
    instructions_button.SetProperties("How To Play", 70, 170, 180, 30, WHITE, WHITE); 
    credits_button.SetProperties("Credits", 70, 210, 180, 30, GRAY, GRAY);

    play_button.Draw();
    quit_button.Draw();
    stats_button.Draw();
    instructions_button.Draw();
    credits_button.Draw();

    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(2);
    LCD.WriteAt("THE Game", 60, 20);
    LCD.Update();

    float x, y;
    while (true)
    {
        LCD.Update();
        if (LCD.Touch(&x, &y))
        {
            if (play_button.Pressed(x, y, 0))
            {
                return 1;
            }
            else if (quit_button.Pressed(x, y, 0))
            {
                return 0;
            }
            else if (stats_button.Pressed(x, y, 0))
            {
                return 2;
            }
            else if (instructions_button.Pressed(x, y, 0))
            {
                return 3;
            }
            else if (credits_button.Pressed(x, y, 0))
            {
                return 4;
            }
        }
    }
}

void statsf(statsc *stats)
{
    LCD.Clear();
    LCD.SetFontScale(0.5);
    LCD.SetFontColor(WHITE);
    LCD.WriteRC("Michigan Wins:",2,0);
    LCD.WriteRC("Michigan Fastest Loss:",4,0);
    LCD.WriteRC("Ohio Wins:",9,0);
    LCD.WriteRC("Ohio Fastest Loss:",11,0);
    LCD.WriteRC(stats->Mwins,2,30);
    if (stats->Mtime == 30.000)
    {
        LCD.WriteRC("--.---",4,30);
    }
    else
    {
        LCD.WriteRC(stats->Mtime,4,30);
    }
    LCD.WriteRC(stats->Owins,9,30);
    if (stats->Otime == 30.000)
    {
        LCD.WriteRC("--.---",11,30);
    }
    else
    {
        LCD.WriteRC(stats->Otime,11,30);
    }
    

    LCD.SetFontColor(GRAY);
    if (stats->Mtime < 5 || stats->Otime<5)
    {
        LCD.SetFontColor(GREEN);
    }
    LCD.WriteRC("Achievement Unlocked: Make it Quick",15,0);
    LCD.WriteRC("(Get tagged in under 5 seconds)",16,0);
    LCD.SetFontColor(GRAY);
    if (stats->Mwins - stats->Owins >= 10 || stats->Owins - stats->Mwins >= 10)
    {
        LCD.SetFontColor(GREEN);
    }
    LCD.WriteRC("Achievement Unlocked: Stop the Bleeding",18,0);
    LCD.WriteRC("(Lead by 10 wins)",19,0);
    LCD.SetFontColor(GRAY);
    if (stats->Mwins+stats->Owins >= 50)
    {
        LCD.SetFontColor(GREEN);
    }
    LCD.WriteRC("Achievement Unlocked: You're still here?",21,0);
    LCD.WriteRC("(Play over 50 games in one session)",22,0);

    exit_button();
}

void credits()
{
    // print credits
    LCD.Clear();
    LCD.SetFontScale(1);
    LCD.SetFontColor(WHITE);
    LCD.WriteAt("WIP",140,111);
    exit_button();
}

void instructions()
{
    LCD.Clear();
    LCD.SetFontScale(0.5);
    LCD.SetFontColor(WHITE);
    LCD.Write("\n\n");
    LCD.Write("Keybinds:\n\nOhio State - WASD to move.\nMichigan - Arrow Keys to move.\n\n\n");
    LCD.Write("Rules:\n\nTHE Game is a turn-based tag game where each player will be given the opportunity to tag the other.\n\nThe chaser has 20 seconds to tag their opponent.    If the opponent is not tagged within that time, the opponent wins a point.\n\nThe amount of wins and the quickest time tagged by  each player is recorded under 'stats'.\n\n(Also check out the achievements under 'stats'!)");
    exit_button();
}

void exit_button()
{
    int x, y;
    FEHIcon::Icon Exit;
    LCD.SetFontScale(1);
    Exit.SetProperties("X", 306, 2, 12, 12, BLACK, RED);
    Exit.Draw();
    LCD.Update();

    while (true)
    {
        LCD.Update();
        if (LCD.Touch(&x, &y))
        {
            if (Exit.Pressed(x, y, 0))
            {
                break;
            }
        }
    }
}