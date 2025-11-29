#include <iostream>
#include <windows.h>
#include <conio.h>
#include <random>

using namespace std;

int main(){

    //-----Variables
    char map[101][101] = {0,};
    int endtime = 50;
    int gametime = 500;
    int mapsizex = 9;
    int mapsizey = 9;
    int time = 0;
    char dir = 'w';
    int snake_length = 5;
    int body_x[100] = {0,};
    int body_y[100] = {0,};
    int score = 0;

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); // Used to prevent screen flickering

    //-----User input
    cout << "Enter map size (x y): ";
    cin >> mapsizex >> mapsizey;
    cout << "Enter game speed (1000 = 1 second): ";
    cin >> gametime;
    if(mapsizex > 100) mapsizex = 100;
    if(mapsizey > 100) mapsizey = 100;
    body_x[0] = mapsizex / 2;
    body_y[0] = mapsizey / 2;

    //-----Reset map
    for(int i = 0; i < mapsizey; i++){
        for(int j = 0; j < mapsizex; j++){
            map[i][j] = '-';
        }
    }

    //-----Place first apple
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> appleX(0, mapsizex - 1);
    uniform_int_distribution<int> appleY(0, mapsizey - 1);
    map[appleY(gen)][appleX(gen)] = 'A';

    //-----Game loop
    while(true){

        //-----Update snake body positions
        for(int i = 0; i < snake_length; i++){
            map[body_y[i]][body_x[i]] = 'O';
        }

        //-----Move cursor to top-left to prevent flickering
        COORD pos = {0, 0};
        SetConsoleCursorPosition(hConsole, pos);

        //-----Print map with border
        for(int i = -1; i <= mapsizey; i++){
            for(int j = -1; j <= mapsizex; j++){
                if(i == -1 || i == mapsizey || j == -1 || j == mapsizex) cout << '#';
                else cout << map[i][j];
            }
            cout << "\n";
        }
        cout << "Score: " << score << endl;
        time++;

        //-----Input handling
        int inputcheck = 0;
        while(inputcheck < gametime){
            if(_kbhit()){
                dir = _getch();
            }
            Sleep(10);
            inputcheck += 10;
        }

        //-----Clear tail position
        map[body_y[snake_length - 1]][body_x[snake_length - 1]] = '-';

        //-----Move snake body
        for(int i = snake_length - 1; i > 0; i--){
            body_x[i] = body_x[i - 1];
            body_y[i] = body_y[i - 1];
        }

        //-----Move snake head
        if(dir == 'w') body_y[0] -= 1;
        else if(dir == 's') body_y[0] += 1;
        else if(dir == 'a') body_x[0] -= 1;
        else if(dir == 'd') body_x[0] += 1;

        //-----Wall collision
        if(body_y[0] == -1 || body_x[0] == -1 || body_y[0] == mapsizey || body_x[0] == mapsizex){
            cout << "\nGame Over\nScore: " << score << endl;
            break;
        }

        //-----Apple collision
        if(map[body_y[0]][body_x[0]] == 'A'){
            snake_length += 1;
            score += 1;
            map[appleY(gen)][appleX(gen)] = 'A';
        }

        //-----Ensure at least one apple exists
        int count = 0;
        for(int i = 0; i < mapsizey; i++){
            for(int j = 0; j < mapsizex; j++){
                if(map[i][j] == 'A'){
                    count += 1;
                }
            }
        }
        if(count == 0) map[appleY(gen)][appleX(gen)] = 'A';

        //-----Self-collision
        if(map[body_y[0]][body_x[0]] == 'O'){
            cout << "\nGame Over\nScore: " << score << endl;
            break;
        }
    }
}
