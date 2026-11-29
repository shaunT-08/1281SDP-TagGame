#include "FEHLCD.h"
#include "FEHUtility.h"
#include "FEHKeyboard.h"

void GameClock(float);
int Menu();
void game();
void stats();
void instructions();
void credits();
void exit_button();

int main() 
{
    int choice;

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
            game();
        }

        if (choice ==2)
        {
            stats();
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

void game()
{
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();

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

       
            // RED PLAYER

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


            // BLUE PLAYER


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

        int dx = x1 - x2;
        int dy = y1 - y2;
        if ((dx * dx) + (dy * dy) <= (2 * r) * (2 * r))
        {
            LCD.SetFontColor(WHITE);
            LCD.SetFontScale(1);
            LCD.WriteAt("TAGGED!", 110, 110);
            LCD.Update();
            Sleep(2.0);
            break;
        }

        LCD.Update();
        GameClock(start_time);


    }

}

void GameClock(float start_time)
{
    float t_now;
    t_now=TimeNow()-start_time;
}

int Menu()
{
    LCD.Clear();
    FEHIcon::Icon play_button;
    FEHIcon::Icon quit_button;
    FEHIcon::Icon stats_button;
    FEHIcon::Icon instructions_button;
    FEHIcon::Icon credits_button;

    LCD.SetFontScale(1);
    play_button.SetProperties("PLAY", 70, 80, 80, 40, GREEN, WHITE);
    quit_button.SetProperties("QUIT", 170, 80, 80, 40, RED, WHITE);
    stats_button.SetProperties("STATS", 70, 130, 180, 30, WHITE, WHITE);
    instructions_button.SetProperties("How To Play", 70, 170, 180, 30, GRAY, GRAY); 
    credits_button.SetProperties("Credits", 70, 210, 180, 30, GRAY, GRAY);

    play_button.Draw();
    quit_button.Draw();
    stats_button.Draw();
    instructions_button.Draw();
    credits_button.Draw();

    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(2);
    LCD.WriteAt("THE GAME", 60, 20);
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

void stats()
{
    // print stats
    LCD.Clear();
    LCD.SetFontScale(1);
    LCD.SetFontColor(WHITE);
    LCD.WriteAt("WIP",140,111);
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
    // print instructions
    LCD.Clear();
    LCD.SetFontScale(1);
    LCD.SetFontColor(WHITE);
    LCD.WriteAt("WIP",140,111);
    exit_button();
}

void exit_button()
{
    int x, y;
    FEHIcon::Icon Exit;
    Exit.SetProperties("X", 306, 10, 12, 12, BLACK, RED);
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