#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;

enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
Direction dir;

bool gameOver;

const int width = 30;
const int height = 20;

int headX, headY;
int fruitX, fruitY;
int score;

int tailX[100], tailY[100];
int tailLength;

void Setup();
void Draw();
void Input();
void Logic();

int main()
{
    char start;

    cout << "\n\n";
    cout << "\t=====================================\n";
    cout << "\t           S N A K E   K I N G\n";
    cout << "\t=====================================\n\n";

    cout << "\tControls:\n";
    cout << "\tW = UP\n";
    cout << "\tS = DOWN\n";
    cout << "\tA = LEFT\n";
    cout << "\tD = RIGHT\n\n";

    cout << "\tPress S to Start the Game: ";
    cin >> start;

    if (start == 's' || start == 'S')
    {
        Setup();

        while (!gameOver)
        {
            Draw();
            Input();
            Logic();
            Sleep(80);
        }

        cout << "\n\n\tGame Over!\n";
        cout << "\tFinal Score: " << score << endl;
    }

    return 0;
}

void Setup()
{
    gameOver = false;
    dir = STOP;

    headX = width / 2;
    headY = height / 2;

    fruitX = rand() % width;
    fruitY = rand() % height;

    score = 0;
    tailLength = 0;
}

void Draw()
{
    system("cls");

    cout << "\n\tScore: " << score << "\n\n";

    // Top Border
    cout << "\t";
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++)
    {
        cout << "\t#";

        for (int j = 0; j < width; j++)
        {
            if (i == headY && j == headX)
                cout << "O";

            else if (i == fruitY && j == fruitX)
                cout << "*";

            else
            {
                bool print = false;

                for (int k = 0; k < tailLength; k++)
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        cout << "o";
                        print = true;
                    }
                }

                if (!print)
                    cout << " ";
            }
        }

        cout << "#\n";
    }

    // Bottom Border
    cout << "\t";
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;
}

void Input()
{
    if (_kbhit())
    {
        switch (_getch())
        {
        case 'a':
            dir = LEFT;
            break;

        case 'd':
            dir = RIGHT;
            break;

        case 'w':
            dir = UP;
            break;

        case 's':
            dir = DOWN;
            break;

        case 'x':
            gameOver = true;
            break;
        }
    }
}

void Logic()
{
    // Tail movement
    int prevX = tailX[0];
    int prevY = tailY[0];

    int prev2X, prev2Y;

    tailX[0] = headX;
    tailY[0] = headY;

    for (int i = 1; i < tailLength; i++)
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];

        tailX[i] = prevX;
        tailY[i] = prevY;

        prevX = prev2X;
        prevY = prev2Y;
    }

    // Movement
    switch (dir)
    {
    case LEFT:
        headX--;
        break;

    case RIGHT:
        headX++;
        break;

    case UP:
        headY--;
        break;

    case DOWN:
        headY++;
        break;
    }

    // Wall Collision (Wrap around)
    if (headX >= width) headX = 0;
    else if (headX < 0) headX = width - 1;

    if (headY >= height) headY = 0;
    else if (headY < 0) headY = height - 1;

    // Self collision
    for (int i = 0; i < tailLength; i++)
    {
        if (tailX[i] == headX && tailY[i] == headY)
            gameOver = true;
    }

    // Eat fruit
    if (headX == fruitX && headY == fruitY)
    {
        score += 10;

        fruitX = rand() % width;
        fruitY = rand() % height;

        tailLength++;
    }
}