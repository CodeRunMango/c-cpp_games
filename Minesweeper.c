// This program was made for practice, so the code may be messy.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main(){
    srand(time(NULL));
    int randomY = 0;
    int randomX = 0;
    int mine;
    int size;
    int MineCount = 0;
    int **map;

    printf("Enter the map size. (1~50)\n");
    scanf("%d",&size);

    printf("Enter the number of mines.\n");
    scanf("%d",&mine);

    printf("--Description--\n");
    printf("9 means a mine.\n");
    printf("You must place ALL flags to finish the game.\n");
    printf("----------------\n");

    if(size*size < mine){
        printf("Error: Too many mines.\n");
        return 0;
    }

    map = (int**)malloc(sizeof(int*)*size);
    for(int i=0; i<size; i++){
        map[i] = (int*)malloc(sizeof(int)*size);
    }
    for(int i=0; i<size; i++){
        memset(map[i],0,sizeof(int)*size);
    }

    while(MineCount != mine){
        randomY = rand()%size;
        randomX = rand()%size;
        if(map[randomY][randomX] != 9){
            map[randomY][randomX] = 9;
            MineCount += 1;
        }
    }

    MineCount = 0;

    for(int i=0; i<size; i++){
        for(int j=0; j<size; j++){
            if(map[i][j]!=9){
                for(int k=-1; k<2; k++){
                    for(int o=-1; o<2; o++){
                        if(i+k >= 0 && i+k < size){
                            if(j+o >= 0 && j+o < size){
                                if(map[i+k][j+o] == 9){
                                    map[i][j] += 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    int game = 0;
    int found = 0;
    char ans;
    int ansX;
    int ansY;
    char findmap[51][51];
    int flagerror = 0;

    for(int i=0; i<51; i++){
        for(int j=0; j<51; j++){
            findmap[i][j] = '#';
        }
    }

    while(game != 1){
        for(int i=0; i<size; i++){
            for(int j=0; j<size; j++){
                printf("%c ",findmap[i][j]);
            }
            printf("\n");
        }

        printf("%d %d\n", flagerror, found);
        printf("Flag: f / Open: o / Remove flag: d\n");

        scanf(" %c",&ans);

        printf("Coordinates (row col):\n");
        scanf("%d %d", &ansY, &ansX);
        ansX--;
        ansY--;

        if(ans == 'f'){
            findmap[ansY][ansX] = 'f';
            if(map[ansY][ansX] == 9){
                found +=1;
                if(found == mine && flagerror == 0){
                    printf("CLEAR!!\n");
                    game=1;
                    break;
                }
            }
            else{
                flagerror += 1;
            }
        }

        if(ans == 'o'){
            if(map[ansY][ansX] == 9){
                printf("FAILED\n");
                for(int i=0; i<size; i++){
                    for(int j=0; j<size; j++){
                        printf("%d ",map[i][j]);
                    }
                    printf("\n");
                }
                game = 1;
                break;
            }
            else{
                findmap[ansY][ansX] = map[ansY][ansX] + '0';
            }
        }

        if(ans == 'd'){
            if(findmap[ansY][ansX] == 'f'){
                findmap[ansY][ansX] = '#';
                if(map[ansY][ansX] == 9){
                    found -= 1;
                }
                else{
                    flagerror -= 1;
                    if(found == mine && flagerror == 0){
                        printf("CLEAR!!\n");
                        game=1;
                        break;
                    }
                }
            }
        }
    }
}
