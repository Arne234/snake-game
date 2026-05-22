#include <iostream>
#include <vector>
#include <ctime>
#include <conio.h>
#include <windows.h>


const int height = 20;
const int width = 20;


bool gameRunning = false;
bool hasEaten = false;
char lastkey = 'd';


struct Food {
    int x,y;
};

struct Player {
    int x,y;
};

std::vector<Food> foods;
std::vector<Player> playerParts;

void DrawBoard();
void UserInput();
void logik();
void spawnFood();


int main() {

    Player start;
    start.x = 5;
    start.y = 5;


    gameRunning = true;
    playerParts.push_back(start);
    srand(time(NULL));

    while (gameRunning) {
        UserInput();
        logik();
        spawnFood();
        DrawBoard();

        Sleep(1000);
    }

    std::cout << "You lost";

    return 0;
}


void DrawBoard() {

    system("cls");
    
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {


            bool printed = false;
            char symbol = ' ';
            
            for (auto& p : playerParts) {
                if (y == p.y && x == p.x) {
                    symbol = 'P';
                    printed = true;
                    break;
                }
            }

            if (!printed) {

                for (auto& f : foods) {
                    if (x == f.x && y == f.y) {
                        symbol = 'F';
                        printed = true;
                        break;
                    }
                }                
            }

            if (!printed) {

                if (y == 0 || y == height - 1) symbol = '-';
                else if (x == 0 || x == width - 1) symbol = '|';
                else symbol = ' ';
            }

            std::cout << symbol;

        }
        std::cout << std::endl;
    }
}


void UserInput() {

    if (kbhit()) {

        char key = _getch();

        if (key == 'd' && lastkey != 'a') lastkey = key;
        if (key == 'a' && lastkey != 'd') lastkey = key;
        if (key == 'w' && lastkey != 's') lastkey = key;
        if (key == 's' && lastkey != 'w') lastkey = key;
    }
}


void logik() {


    Player head = playerParts[0];

    switch(lastkey) {
        case 'd': head.x++; break;

        case 'a': head.x--; break;

        case 'w': head.y--; break;

        case 's': head.y++; break;
    }


    if (head.x >= width - 1     || head.x <= 0 ||
        head.y >= height - 1    || head.y <= 0) {
        gameRunning = false;
        return;
    }

    

    for (int i = 1; i < playerParts.size(); i++) {
        if (head.x == playerParts[i].x && head.y == playerParts[i].y) {
            gameRunning = false;
            return;
        } 
    }

    playerParts.insert(playerParts.begin(), head);

    hasEaten = false;

    for (int i = 0; i < foods.size(); i++) {
        if (foods[i].x == head.x && foods[i].y == head.y) {
            hasEaten = true;
            foods.erase(foods.begin() + i);
            break;
        }
    }

    if (!hasEaten) {
        playerParts.pop_back();
    }
}

void spawnFood() {

    if (rand() % 100 <= 10) {

        bool valid = false;
        Food food;

        while (!valid) {
            valid = true;

            food.x = rand() % (width - 2) + 1;
            food.y = rand() % (height - 2) + 1;

            for (auto& p : playerParts) {
                if (p.x == food.x && p.y == food.y) {
                    valid = false;
                    break;
                }
            }

            for (auto& f : foods) {
                if (f.x == food.x && f.y == food.y) {
                    valid = false;
                    break;
                }
            }
            
        }
        foods.push_back(food);

    }
}



