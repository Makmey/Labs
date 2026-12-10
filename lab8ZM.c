#include<stdio.h>
#include<stdlib.h>
#include<time.h>


static double now_s(void) {
struct timespec ts;
clock_gettime(CLOCK_MONOTONIC, &ts);
return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}


int main(){

int l = 4;
int n = 10;
int m = 15;

int field[n][m];
int snake[l][2];
int score = 0;
int food[2];
char wasd = 'd';//начальное направление движения змейки

//начальные координаты змейки
for(int i = 0; i < l; i++){
    snake[i][0] = n/2;
    snake[i][1] = m/2 - i;
}

srand(time(NULL));

//еда
food[0] = 1 + rand() % (n-2);
food[1] = m/2 + 1 + rand() % (m / 2 - 2); //координаты взяты для второй половины поля, чтобы не было вероятности, что еда будет в змейке в начале

//поле 
for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
        if(i == 0 && j == 0 || i == 0 && j == m - 1 || i == n-1 && j == 0 || i == n-1 && j == m - 1){
            field[i][j] = '+';
        }
        else if (i == 0 || i == n - 1){
            field[i][j] = '-'; 
        }
        else if (j == 0 || j == m - 1){
            field[i][j] = '|';
        }
        else if (i == food[0] && j == food[1])
        {
            field[i][j] = '*';
        }
        
        else{
            field[i][j] = ' ';
        }
        
        for(int x = 0; x < l; x++){
        if (i == snake[x][0] && j == snake[x][1] && x == 0)//если координаты головы
        {
            field[i][j] = '#';
        }
        else if (i == snake[x][0] && j == snake[x][1] && x != 0)//если координаты туловища
        {
            field[i][j] = 'o';
        }
        }


        printf("%c", field[i][j]);       
    }
    printf("\n");
}
printf("Усправление: WASD \nСчёт:  %d \n", score);

//делаем логику движений, условия поедания роста и тд

//printf("\033[H\033[J");



//вариант сделать повороты через ncurses библиотеку, если одобрят её использование

//иначе 


}
