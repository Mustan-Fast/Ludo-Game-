
#include <algorithm>
#include <vector>
#include <random>
#include <iostream>
#include <time.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
// #include<algorithm>
#include <sys/wait.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

#define RESET "\u001B[0m"
#define RED "\u001B[31m"
#define GREEN "\u001B[32m"
#define YELLOW "\u001B[33m"
#define BLUE "\u001B[34m"
#define CYAN "\u001B[36m"


void *Thread_player(void *attr);
void display_frame();
void *MasterThread(void *attr);




// structure for token
struct token
{
    int value, x, y; // shows the x,y position and it's respective value
    bool open;       // shows the state of token
    bool home;
    bool stop;
    bool win;
    char sym;
    token()
    {
        value = -1;
        x = 0;
        y = 0;
        stop = 0;
        win = 0;
        open = 0;
        sym = '!';
    }
    token(int v, int x1, int y1, bool o, bool s, bool w, char sy)
    {
        value = v;
        x = x1;
        y = y1;
        stop = s;
        win = w;
        open = o;
        sym = sy;
    }
};

///
// structure of player
//	each pla_fun will have tokens ranging from 1-4
///
struct pla_fun
{

    // attributes
    token *tok;
    int hitRate;
    int withoutsixturns;
    bool is_win;
    bool inGame;
    // constructor
    pla_fun()
    {

        hitRate = 1;
        is_win = 0;
        inGame = 1;
        withoutsixturns = 0;
    }
    // parameterised constructor
    pla_fun(char symbol, int noOftokens)
    {

        tok = new token[noOftokens];
        for (int i = 0; i < noOftokens; i++)
        {
            tok[i].sym = symbol;
        }

        hitRate = 1;
        is_win = 0;
        inGame = 1;
        withoutsixturns = 0;
    }
};

sem_t sem;
sem_t sem1;
sem_t sem2;
pthread_t gtid2;
pthread_t tid3;
int tokens = 4;

pla_fun p1;
pla_fun p2;
pla_fun p3;
pla_fun p4;

int rolling_dice()
{
    srand(time(NULL));
    return rand() % 6 + 1;
}

int x[4][3];





void *kill_victimthread(void *attr)
{
    int temp = (*(int *)attr);
    pla_fun *temppla_fun;
    if (temp == 1)
    {
        temppla_fun = &p1;
    }
    else if (temp == 2)
    {
        temppla_fun = &p2;
    }
    else if (temp == 3)
    {
        temppla_fun = &p3;
    }
    else if (temp == 4)
    {
        temppla_fun = &p4;
    }
    if (temppla_fun->inGame && !temppla_fun->is_win)
    {
        sem_wait(&sem1);
        for (int i = 0; i < tokens; i++)
        {
            if (temppla_fun->tok[i].sym == '&')
            {
                for (int j = 0; j < tokens; j++)
                {
                    if (temppla_fun->tok[i].x == p3.tok[j].x && temppla_fun->tok[i].y == p3.tok[j].y && p3.tok[j].open == 1 && p3.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 1 KILLED pla_fun 3***\033[0m" << endl;
                        p3.tok[j].value = -1;
                        p3.tok[j].open = 0;
                        p3.tok[j].home = 0;
                        p3.tok[j].x = 8;
                        p3.tok[j].y = 1;
                        temppla_fun->hitRate++;
                    }
                    if (temppla_fun->tok[i].x == p4.tok[j].x && temppla_fun->tok[i].y == p4.tok[j].y && p4.tok[j].open == 1 && p4.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 1 KILLED pla_fun 4***\033[0m" << endl;
                        p4.tok[j].value = -1;
                        p4.tok[j].open = 0;
                        p4.tok[j].home = 0;
                        p4.tok[j].x = 13;
                        temppla_fun->hitRate++;
                        p4.tok[j].y = 8;
                    }
                    if (temppla_fun->tok[i].x == p2.tok[j].x && temppla_fun->tok[i].y == p2.tok[j].y && p2.tok[j].open == 1 && p2.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 1 KILLED pla_fun 2***\033[0m" << endl;
                        p2.tok[j].home = 0;

                        p2.tok[j].value = -1;
                        p2.tok[j].open = 0;
                        p2.tok[j].x = 6;
                        temppla_fun->hitRate++;
                        p2.tok[j].y = 13;
                    }
                }
            }
            else if (temppla_fun->tok[i].sym == '%')
            {
                for (int j = 0; j < tokens; j++)
                {
                    if (temppla_fun->tok[i].x == p1.tok[j].x && temppla_fun->tok[i].y == p1.tok[j].y && p1.tok[j].open == 1 && p1.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 2 KILLED pla_fun 1***\033[0m" << endl;
                        p1.tok[j].value = -1;
                        temppla_fun->hitRate++;
                        p1.tok[j].home = 0;
                        p1.tok[j].open = 0;
                        p1.tok[j].x = 1;
                        p1.tok[j].y = 6;
                    }
                    if (temppla_fun->tok[i].x == p3.tok[j].x && temppla_fun->tok[i].y == p3.tok[j].y && p3.tok[j].open == 1 && p3.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 2 KILLED pla_fun 3***\033[0m" << endl;
                        p3.tok[j].value = -1;
                        p3.tok[j].home = 0;
                        p3.tok[j].open = 0;
                        temppla_fun->hitRate++;
                        p3.tok[j].x = 8;
                        p3.tok[j].y = 1;
                    }
                    if (temppla_fun->tok[i].x == p4.tok[j].x && temppla_fun->tok[i].y == p4.tok[j].y && p4.tok[j].open == 1 && p4.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 2 KILLED pla_fun 4***\033[0m" << endl;
                        p4.tok[j].value = -1;
                        p4.tok[j].open = 0;
                        temppla_fun->hitRate++;
                        p4.tok[j].home = 0;
                        p4.tok[j].x = 13;
                        p4.tok[j].y = 8;
                    }
                }
            }
            else if (temppla_fun->tok[i].sym == '#')
            {
                for (int j = 0; j < tokens; j++)
                {
                    if (temppla_fun->tok[i].x == p4.tok[j].x && temppla_fun->tok[i].y == p4.tok[j].y && p4.tok[j].open == 1 && p4.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 3 KILLED pla_fun 4***\033[0m" << endl;
                        p4.tok[j].value = -1;
                        p4.tok[j].open = 0;
                        p4.tok[j].home = 0;
                        p4.tok[j].x = 13;
                        temppla_fun->hitRate++;
                        p4.tok[j].y = 8;
                    }
                    if (temppla_fun->tok[i].x == p2.tok[j].x && temppla_fun->tok[i].y == p2.tok[j].y && p2.tok[j].open == 1 && p2.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 3 KILLED pla_fun 2***\033[0m" << endl;
                        p2.tok[j].value = -1;
                        p2.tok[j].open = 0;
                        temppla_fun->hitRate++;
                        p2.tok[j].home = 0;
                        p2.tok[j].x = 6;
                        p2.tok[j].y = 13;
                    }
                    if (temppla_fun->tok[i].x == p1.tok[j].x && temppla_fun->tok[i].y == p1.tok[j].y && p1.tok[j].open == 1 && p1.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 3 KILLED pla_fun 1***\033[0m" << endl;
                        p1.tok[j].value = -1;
                        temppla_fun->hitRate++;
                        p1.tok[j].home = 0;
                        p1.tok[j].open = 0;
                        p1.tok[j].x = 1;
                        p1.tok[j].y = 6;
                    }
                }
            }
            else if (temppla_fun->tok[i].sym == '@')
            {
                for (int j = 0; j < tokens; j++)
                {
                    if (temppla_fun->tok[i].x == p2.tok[j].x && temppla_fun->tok[i].y == p2.tok[j].y && p2.tok[j].open == 1 && p2.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 4 KILLED pla_fun 2***\033[0m" << endl;
                        p2.tok[j].value = -1;
                        p2.tok[j].open = 0;
                        p2.tok[j].x = 6;
                        temppla_fun->hitRate++;
                        p2.tok[j].home = 0;
                        p2.tok[j].y = 13;
                    }
                    if (temppla_fun->tok[i].x == p1.tok[j].x && temppla_fun->tok[i].y == p1.tok[j].y && p1.tok[j].open == 1 && p1.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 4 KILLED pla_fun 1***\033[0m" << endl;
                        p1.tok[j].value = -1;
                        temppla_fun->hitRate++;
                        p1.tok[j].home = 0;
                        p1.tok[j].open = 0;
                        p1.tok[j].x = 1;
                        p1.tok[j].y = 6;
                    }
                    if (temppla_fun->tok[i].x == p3.tok[j].x && temppla_fun->tok[i].y == p3.tok[j].y && p3.tok[j].open == 1 && p3.tok[j].stop != 1)
                    {
                        cout << "\t\034[1;34m ***pla_fun 4 KILLED pla_fun 3***\033[0m" << endl;
                        p3.tok[j].value = -1;
                        temppla_fun->hitRate++;
                        p3.tok[j].open = 0;
                        p3.tok[j].home = 0;
                        p3.tok[j].x = 8;
                        p3.tok[j].y = 1;
                    }
                }
            }
        }
        sem_post(&sem1);
    }
    pthread_exit(NULL);
}
void path1(int distance, token *t)
{
    int attr;
    // checking players tokens
    if (t->sym == '&')
    {
        attr = 1;
    }
    else if (t->sym == '%')
    {
        attr = 2;
    }
    else if (t->sym == '#')
    {
        attr = 3;
    }
    else if (t->sym == '@')
    {
        attr = 4;
    }

    for (int i = 0; i < distance; i++)
    {
        sem_init(&sem2, 0, 1);
        // ceating master thread
        pthread_create(&tid3, NULL, &MasterThread, &attr);
        pthread_join(tid3, NULL);
        t->value++;
        // checking if not home and then assingning respective positions to tokens
        if (!t->home)
        {
            if (t->y > 9 && t->x == 6)
            {
                t->y--;
            }
            else if (t->y == 9 && t->x == 6)
            {
                t->y = 8;
                t->x = 5;
            }
            else if (t->y == 8 && t->x > 0 && t->x <= 5)
            {
                t->x--;
            }
            else if (t->x == 0 && t->y > 6)
            {
                t->y--;
            }
            else if (t->y == 6 && t->x < 5)
            {
                t->x++;
            }
            else if (t->x == 5 && t->y == 6)
            {
                t->y = 5;
                t->x = 6;
            }
            else if (t->y > 0 && t->x == 6)
            {
                t->y--;
            }
            else if (t->y == 0 && t->x < 8)
            {
                t->x++;
            }
            else if (t->y < 5 && t->x == 8)
            {
                t->y++;
            }
            else if (t->x == 8 && t->y == 5)
            {
                t->y = 6;
                t->x = 9;
            }
            else if (t->x < 14 && t->y == 6)
            {
                t->x++;
            }
            else if (t->x == 14 && t->y < 8)
            {
                t->y++;
            }
            else if (t->x > 9 && t->y == 8)
            {
                t->x--;
            }
            else if (t->x == 9 && t->y == 8)
            {
                t->y = 9;
                t->x = 8;
            }
            else if (t->x == 8 && t->y < 14)
            {
                t->y++;
            }
            else if (t->x > 6 && t->y == 14)
            {
                t->x--;
            }
            if (t->value > 51)
            {
                t->value = (t->value % 52);
            }
        }
        else
        {
            if (t->sym == '&')
            {
                t->x++;
            }
            else if (t->sym == '#')
            {
                t->y++;
            }
            else if (t->sym == '%')
            {
                t->y--;
            }
            else if (t->sym == '@')
            {
                t->x--;
            }
        }
    }
}

///
// draw the whole game scenarion or grid as well as tokens
///




int main(void)
{
    cout << endl
         << endl;
    cout << RED << "Welcome To the War of Games " << RESET << endl;
    cout << " __________________________________________________________" << endl;
    cout << "|" << RED << "     ***          " << GREEN << "***    ***   " << CYAN << "****" << YELLOW << "      ********" << RESET << "         |" << endl;
    cout << "|" << RED << "    * *       " << GREEN << "    ***    ***" << CYAN << "   **** " << YELLOW << "     *      *  " << RESET << "       |" << endl;
    cout << "|" << RED << "   * *   *****" << GREEN << "    ***    ***" << CYAN << " ****** " << YELLOW << "     *      * " << RESET << "        |" << endl;
    cout << "|" << RED << "  * *****   *" << GREEN << "     ***    ***" << CYAN << " **   *  " << YELLOW << "    *      *  " << RESET << "       |" << endl;
    cout << "|" << RED << " **********" << GREEN << "       **********" << CYAN << " *******" << YELLOW << "     ********" << RESET << "         |" << endl;
    cout << "|__________________________________________________________|" << endl;

    // asking about the number of tokens
    do
    {
        cout << "\033[1;95m =>To PLay theEnter token numbers (1 - 4): \033[0m";
        cin >> tokens;
    } while (tokens < 1 || tokens > 4);

    // creating four players
    pla_fun temp('&', tokens);
    pla_fun temp1('%', tokens);
    pla_fun temp2('#', tokens);
    pla_fun temp3('@', tokens);

    p1 = temp;
    p2 = temp1;
    p3 = temp2;
    p4 = temp3;

    // creating an array for random turns
    //  int arr[4]={1,2,3,4};
    vector<int> arr;
    for (int i = 0; i < 4; i++)
        arr.push_back(i + 1);

    while (1)
    {
        mt19937 g((random_device())());

        sem_init(&sem, 0, 1);
        shuffle(arr.begin(), arr.begin() + 4, g); // random values for different pla_fun selection
        pthread_t tid[4];
        system("clear");

        // creating 4 threads each for one player
        for (int i = 0; i < 4; i++)
        {
            pthread_create(&tid[i], NULL, &Thread_player, &arr[i]);
        }
        // joing 4 threads
        for (int i = 0; i < 4; i++)
        {
            pthread_join(tid[i], NULL);
        }
    }
    return 0;
}



//Main thread that control the threading process

void *Thread_player(void *attr)
{

    int temp = (*(int *)attr);

    // checking players
    pla_fun *temppla_fun;
    if (temp == 1)
    {
        temppla_fun = &p1;
    }
    else if (temp == 2)
    {
        temppla_fun = &p2;
    }
    else if (temp == 3)
    {
        temppla_fun = &p3;
    }
    else if (temp == 4)
    {
        temppla_fun = &p4;
    }
    sem_wait(&sem);
    // initializing dice value for all the players to 0
    for (int i = 0; i < 3; i++)
    {
        x[temp - 1][i] = 0;
    }
    bool threesix = true;
    int tempdice = 0;
    for (int i = 0; i < 3; i++)
    {

        x[temp - 1][i] = rolling_dice(); // assiging dice value
        printf("***pla_fun (%d) ROLLED DICE...", temp);
        printf("~DICE VALUE IS: %d\n", x[temp - 1][i]); // printing dice value

        sleep(1);
        // checking without six turns condition and incrementing value of variable withoutsixturns
        if (x[temp - 1][i] != 6)
        {
            temppla_fun->withoutsixturns++;
            threesix = false;
            break;
        }
        else
        {
            temppla_fun->withoutsixturns = 0;
        }
    }
    if (threesix)
    { // checking 3 consective sixes condition
        for (int i = 0; i < 3; i++)
        {
            x[temp - 1][i] = 0; // assigning zero on 3 consective sixes
        }
    }

    for (int j = 0; j < 3 && x[temp - 1][j] > 0; j++)
    {
        int n = 1;
        bool flag = false;
        for (int i = 0; i < tokens; i++)
        {
            if (temppla_fun->tok[i].open == 1)
            {
                flag = true;
            }
        }
        if (flag || x[temp - 1][j] == 6)
        {
            printf("Enter which token you want to move for player: %d :", temp);
            cin >> n;

            while (n > tokens || n < 1)
            {
                printf("Enter value between 1 to 4: ");
                cin >> n;
            }
            while (((!temppla_fun->tok[n - 1].open) && x[temp - 1][j] != 6) || (temppla_fun->tok[n - 1].win))
            {
                printf("Please Enter value of opened tokens: ");
                cin >> n;
            }
            bool winflag = 0;
            bool notmoveflag = 0;
            while (temppla_fun->tok[n - 1].value + x[temp - 1][j] > 56)
            {
                printf("***ENTERED TOKEN MOVEMENT NOT POSSIBLE***");

                for (int k = 0; k < tokens; k++)
                {
                    if (k != n - 1)
                    {
                        if (!temppla_fun->tok[k].win && temppla_fun->tok[k].open)
                        {
                            winflag = 1;
                        }
                        if (x[temp - 1][j] == 6 && !temppla_fun->tok[k].open)
                        {
                            winflag = 1;
                        }
                    }
                }
                if (winflag)
                {
                    printf("***ENTER ANOTHER TOKEN***");
                    cin >> n;
                }
                else
                {
                    notmoveflag = 1;
                    break;
                }
            }

            if (temppla_fun->tok[n - 1].open && !notmoveflag)
            {
                path1(x[temp - 1][j], &temppla_fun->tok[n - 1]);
            }
            else if (x[temp - 1][j] == 6)
            {

                temppla_fun->tok[n - 1].value = 0;
                temppla_fun->tok[n - 1].open = 1;
                if (temppla_fun->tok[n - 1].sym == '&')
                {
                    temppla_fun->tok[n - 1].x = 1;
                    temppla_fun->tok[n - 1].y = 6;
                }
                else if (temppla_fun->tok[n - 1].sym == '%')
                {
                    temppla_fun->tok[n - 1].x = 6;
                    temppla_fun->tok[n - 1].y = 13;
                }
                else if (temppla_fun->tok[n - 1].sym == '#')
                {
                    temppla_fun->tok[n - 1].x = 8;
                    temppla_fun->tok[n - 1].y = 1;
                }
                else if (temppla_fun->tok[n - 1].sym == '@')
                {
                    temppla_fun->tok[n - 1].x = 13;
                    temppla_fun->tok[n - 1].y = 8;
                }
            }
            // safe points conditions
            if (temppla_fun->tok[n - 1].value == 0 || temppla_fun->tok[n - 1].value == 8 || temppla_fun->tok[n - 1].value == 13 || temppla_fun->tok[n - 1].value == 21 || temppla_fun->tok[n - 1].value == 26 || temppla_fun->tok[n - 1].value == 34 || temppla_fun->tok[n - 1].value == 39 || temppla_fun->tok[n - 1].value == 47)
            {
                temppla_fun->tok[n - 1].stop = 1;
            }
            else
            {
                temppla_fun->tok[n - 1].stop = 0;
            }
        }

        sem_init(&sem1, 0, 1);
        pthread_create(&gtid2, NULL, &kill_victimthread, &temp);
        pthread_join(gtid2, NULL);

        display_frame();
    }
    sem_post(&sem);
    pthread_exit(NULL);
}

void display_frame()
{
    cout << endl;
    cout << endl;

    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 15; j++)
        {

            // grid for four tokens
            if (tokens == 4)
            {
                if (i == 4 && j == 1 && !p1.tok[0].open)
                    cout << RED << "  &  " << RESET;
                else if (i == 4 && j == 4 && !p1.tok[1].open)
                    cout << RED << "  &  " << RESET;
                else if (i == 1 && j == 4 && !p1.tok[2].open)
                    cout << RED << "  &  " << RESET;
                else if (i == 1 && j == 1 && !p1.tok[3].open)
                    cout << RED << "  &  " << RESET;
                else if (i == 10 && j == 1 && !p2.tok[0].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == 10 && j == 4 && !p2.tok[1].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == 13 && j == 1 && !p2.tok[2].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == 13 && j == 4 && !p2.tok[3].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == 1 && j == 10 && !p3.tok[0].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == 1 && j == 13 && !p3.tok[1].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == 4 && j == 10 && !p3.tok[2].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == 4 && j == 13 && !p3.tok[3].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == 10 && j == 10 && !p4.tok[0].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == 10 && j == 13 && !p4.tok[1].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == 13 && j == 10 && !p4.tok[2].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == 13 && j == 13 && !p4.tok[3].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == p1.tok[0].y && j == p1.tok[0].x && p1.tok[0].open)
                    cout << RED << "  &  " << RESET;
                else if (i == p1.tok[1].y && j == p1.tok[1].x && p1.tok[1].open)
                    cout << RED << "  &  " << RESET;
                else if (i == p1.tok[2].y && j == p1.tok[2].x && p1.tok[2].open)
                    cout << RED << "  &  " << RESET;
                else if (i == p1.tok[3].y && j == p1.tok[3].x && p1.tok[3].open)
                    cout << RED << "  &  " << RESET;
                else if (i == p2.tok[0].y && j == p2.tok[0].x && p2.tok[0].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == p2.tok[1].y && j == p2.tok[1].x && p2.tok[1].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == p2.tok[2].y && j == p2.tok[2].x && p2.tok[2].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == p2.tok[3].y && j == p2.tok[3].x && p2.tok[3].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == p3.tok[0].y && j == p3.tok[0].x && p3.tok[0].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == p3.tok[1].y && j == p3.tok[1].x && p3.tok[1].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == p3.tok[2].y && j == p3.tok[2].x && p3.tok[2].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == p3.tok[3].y && j == p3.tok[3].x && p3.tok[3].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == p4.tok[0].y && j == p4.tok[0].x && p4.tok[0].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == p4.tok[1].y && j == p4.tok[1].x && p4.tok[1].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == p4.tok[2].y && j == p4.tok[2].x && p4.tok[2].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == p4.tok[3].y && j == p4.tok[3].x && p4.tok[3].open)
                    cout << YELLOW << "  @  " << RESET;

                else if (j < 5 && i < 5)
                    printf("     ");
                else if (j < 6 && i == 5)
                    printf("-----");
                else if (j == 5 && i < 6)
                    printf("    |");
                else if (j < 5 && i > 9)
                    printf("     ");
                else if (j < 6 && i == 9)
                    printf("-----");
                else if (j == 5 && i > 8)
                    printf("    |");
                else if (j > 9 && i < 5)
                    printf("     ");
                else if (j > 8 && i == 5)
                    printf("-----");
                else if (j == 9 && i < 6)
                    printf("|     ");
                else if (j > 9 && i > 9)
                    printf("     ");
                else if (j > 8 && i == 9)
                    printf("-----");
                else if (j == 9 && i > 8)
                    printf("|    ");
                else if (j == 1 && i == 6)
                    cout << RED << "  P  " << RESET;
                else if (j == 2 && i == 8)
                    cout << RED << "  P  " << RESET;
                else if (i == 7 && j > 0 && j < 6)
                    cout << RED << "  P  " << RESET;
                else if (j == 6 && i == 2)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 8 && i == 1)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 7 && i > 0 && i < 6)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 6 && i == 13)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 8 && i == 12)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 7 && i > 8 && i < 14)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 13 && i == 8)
                    cout << YELLOW << "  C  " << RESET;
                else if (j == 12 && i == 6)
                    cout << YELLOW << "  C  " << RESET;
                else if (i == 7 && j > 8 && j < 14)
                    cout << YELLOW << "  C  " << RESET;
                else if (i > 5 && j > 5 && j < 9 && i < 9)

                    cout << CYAN << "      " << RESET;

                else

                    printf("  .  ");
            }
            else if (tokens == 3) // grid for 3 tokens
            {
                if (i == 4 && j == 1 && !p1.tok[0].open)

                    cout << RED << "  &  " << RESET;
                else if (i == 4 && j == 4 && !p1.tok[1].open)
                    cout << RED << "  &  " << RESET;
                else if (i == 1 && j == 4 && !p1.tok[2].open)
                    cout << RED << "  &  " << RESET;
                else if (i == 10 && j == 1 && !p2.tok[0].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == 10 && j == 4 && !p2.tok[1].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == 13 && j == 1 && !p2.tok[2].open)
                    cout << BLUE << "  %  " << RESET;

                else if (i == 1 && j == 10 && !p3.tok[0].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == 1 && j == 13 && !p3.tok[1].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == 4 && j == 10 && !p3.tok[2].open)
                    cout << GREEN << "  #  " << RESET;

                else if (i == 10 && j == 10 && !p4.tok[0].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == 10 && j == 13 && !p4.tok[1].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == 13 && j == 10 && !p4.tok[2].open)
                    cout << YELLOW << "  @  " << RESET;

                else if (i == p1.tok[0].y && j == p1.tok[0].x && p1.tok[0].open)
                    cout << RED << "  &  " << RESET;
                else if (i == p1.tok[1].y && j == p1.tok[1].x && p1.tok[1].open)
                    cout << RED << "  &  " << RESET;
                else if (i == p1.tok[2].y && j == p1.tok[2].x && p1.tok[2].open)
                    cout << RED << "  &  " << RESET;

                else if (i == p2.tok[0].y && j == p2.tok[0].x && p2.tok[0].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == p2.tok[1].y && j == p2.tok[1].x && p2.tok[1].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == p2.tok[2].y && j == p2.tok[2].x && p2.tok[2].open)
                    cout << BLUE << "  %  " << RESET;

                else if (i == p3.tok[0].y && j == p3.tok[0].x && p3.tok[0].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == p3.tok[1].y && j == p3.tok[1].x && p3.tok[1].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == p3.tok[2].y && j == p3.tok[2].x && p3.tok[2].open)
                    cout << GREEN << "  #  " << RESET;

                else if (i == p4.tok[0].y && j == p4.tok[0].x && p4.tok[0].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == p4.tok[1].y && j == p4.tok[1].x && p4.tok[1].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == p4.tok[2].y && j == p4.tok[2].x && p4.tok[2].open)
                    cout << YELLOW << "  @  " << RESET;

                else if (j < 5 && i < 5)
                    cout << "     ";
                else if (j < 6 && i == 5)
                    printf("-----");
                else if (j == 5 && i < 6)
                    printf("    |");
                else if (j < 5 && i > 9)
                    cout << "     ";
                else if (j < 6 && i == 9)
                    printf("-----");
                else if (j == 5 && i > 8)
                    printf("    |");
                else if (j > 9 && i < 5)
                    cout << "     ";
                else if (j > 8 && i == 5)
                    printf("-----");
                else if (j == 9 && i < 6)
                    printf("|     ");
                else if (j > 9 && i > 9)
                    printf("     ");
                else if (j > 8 && i == 9)
                    printf("-----");
                else if (j == 9 && i > 8)
                    printf("|    ");
                else if (j == 1 && i == 6)
                    cout << RED << "  P  " << RESET;
                else if (j == 2 && i == 8)
                    cout << RED << "  P  " << RESET;
                else if (i == 7 && j > 0 && j < 6)
                    cout << RED << "  P  " << RESET;
                else if (j == 6 && i == 2)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 8 && i == 1)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 7 && i > 0 && i < 6)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 6 && i == 13)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 8 && i == 12)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 7 && i > 8 && i < 14)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 13 && i == 8)
                    cout << YELLOW << "  C  " << RESET;
                else if (j == 12 && i == 6)
                    cout << YELLOW << "  C  " << RESET;
                else if (i == 7 && j > 8 && j < 14)
                    cout << YELLOW << "  C  " << RESET;
                else if (i > 5 && j > 5 && j < 9 && i < 9)
                    cout << CYAN << "      " << RESET;

                else
                    printf("  .  ");
            }
            else if (tokens == 2) // grid for 2 tokens
            {
                if (i == 4 && j == 1 && !p1.tok[0].open)
                    cout << RED << "  &  " << RESET;
                else if (i == 4 && j == 4 && !p1.tok[1].open)
                    cout << RED << "  &  " << RESET;

                else if (i == 10 && j == 1 && !p2.tok[0].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == 10 && j == 4 && !p2.tok[1].open)
                    cout << BLUE << "  %  " << RESET;

                else if (i == 1 && j == 10 && !p3.tok[0].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == 1 && j == 13 && !p3.tok[1].open)
                    cout << GREEN << "  #  " << RESET;

                else if (i == 10 && j == 10 && !p4.tok[0].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == 10 && j == 13 && !p4.tok[1].open)
                    cout << YELLOW << "  @  " << RESET;

                else if (i == p1.tok[0].y && j == p1.tok[0].x && p1.tok[0].open)
                    cout << RED << "  &  " << RESET;
                else if (i == p1.tok[1].y && j == p1.tok[1].x && p1.tok[1].open)
                    cout << RED << "  &  " << RESET;

                else if (i == p2.tok[0].y && j == p2.tok[0].x && p2.tok[0].open)
                    cout << BLUE << "  %  " << RESET;
                else if (i == p2.tok[1].y && j == p2.tok[1].x && p2.tok[1].open)
                    cout << BLUE << "  %  " << RESET;

                else if (i == p3.tok[0].y && j == p3.tok[0].x && p3.tok[0].open)
                    cout << GREEN << "  #  " << RESET;
                else if (i == p3.tok[1].y && j == p3.tok[1].x && p3.tok[1].open)
                    cout << GREEN << "  #  " << RESET;

                else if (i == p4.tok[0].y && j == p4.tok[0].x && p4.tok[0].open)
                    cout << YELLOW << "  @  " << RESET;
                else if (i == p4.tok[1].y && j == p4.tok[1].x && p4.tok[1].open)
                    cout << YELLOW << "  @  " << RESET;

                else if (j < 5 && i < 5)
                    cout << "     ";
                else if (j < 6 && i == 5)
                    printf("-----");
                else if (j == 5 && i < 6)
                    printf("    |");
                else if (j < 5 && i > 9)
                    cout << "     ";
                else if (j < 6 && i == 9)
                    printf("-----");
                else if (j == 5 && i > 8)
                    printf("    |");
                else if (j > 9 && i < 5)
                    cout << "     ";
                else if (j > 8 && i == 5)
                    printf("-----");
                else if (j == 9 && i < 6)
                    printf("|     ");
                else if (j > 9 && i > 9)
                    cout << "     ";
                else if (j > 8 && i == 9)
                    printf("-----");
                else if (j == 9 && i > 8)
                    printf("|    ");
                else if (j == 1 && i == 6)
                    cout << RED << "  P  " << RESET;
                else if (j == 2 && i == 8)
                    cout << RED << "  P  " << RESET;
                else if (i == 7 && j > 0 && j < 6)
                    cout << RED << "  P  " << RESET;
                else if (j == 6 && i == 2)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 8 && i == 1)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 7 && i > 0 && i < 6)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 6 && i == 13)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 8 && i == 12)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 7 && i > 8 && i < 14)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 13 && i == 8)
                    cout << YELLOW << "  C  " << RESET;
                else if (j == 12 && i == 6)
                    cout << YELLOW << "  C  " << RESET;
                else if (i == 7 && j > 8 && j < 14)
                    cout << YELLOW << "  C  " << RESET;
                else if (i > 5 && j > 5 && j < 9 && i < 9)
                    cout << CYAN << "      " << RESET;

                else
                    printf("  .  ");
            }
            else if (tokens == 1) // grid for 1 token
            {
                if (i == 4 && j == 1 && !p1.tok[0].open)
                    cout << RED << "  &  " << RESET;
                else if (i == 10 && j == 1 && !p2.tok[0].open)
                    cout << BLUE << "  %  " << RESET;

                else if (i == 1 && j == 10 && !p3.tok[0].open)
                    cout << GREEN << "  #  " << RESET;

                else if (i == 10 && j == 10 && !p4.tok[0].open)
                    cout << YELLOW << "  @  " << RESET;

                else if (i == p1.tok[0].y && j == p1.tok[0].x && p1.tok[0].open)
                    cout << RED << "  &  " << RESET;

                else if (i == p2.tok[0].y && j == p2.tok[0].x && p2.tok[0].open)
                    cout << BLUE << "  %  " << RESET;

                else if (i == p3.tok[0].y && j == p3.tok[0].x && p3.tok[0].open)
                    cout << GREEN << "  #  " << RESET;

                else if (i == p4.tok[0].y && j == p4.tok[0].x && p4.tok[0].open)
                    cout << YELLOW << "  @  " << RESET;

                else if (j < 5 && i < 5)
                    cout << "     ";
                else if (j < 6 && i == 5)
                    printf("-----");
                else if (j == 5 && i < 6)
                    printf("    |");
                else if (j < 5 && i > 9)
                    cout << "     ";
                else if (j < 6 && i == 9)
                    printf("-----");
                else if (j == 5 && i > 8)
                    printf("    |");
                else if (j > 9 && i < 5)
                    cout << "     ";
                else if (j > 8 && i == 5)
                    printf("-----");
                else if (j == 9 && i < 6)
                    printf("|     ");
                else if (j > 9 && i > 9)
                    printf("     ");
                else if (j > 8 && i == 9)
                    printf("-----");
                else if (j == 9 && i > 8)
                    printf("|    ");
                else if (j == 1 && i == 6)
                    cout << RED << "  P  " << RESET;
                else if (j == 2 && i == 8)
                    cout << RED << "  P  " << RESET;
                else if (i == 7 && j > 0 && j < 6)
                    cout << RED << "  P  " << RESET;
                else if (j == 6 && i == 2)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 8 && i == 1)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 7 && i > 0 && i < 6)
                    cout << GREEN << "  D  " << RESET;
                else if (j == 6 && i == 13)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 8 && i == 12)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 7 && i > 8 && i < 14)
                    cout << BLUE << "  T  " << RESET;
                else if (j == 13 && i == 8)
                    cout << YELLOW << "  C  " << RESET;
                else if (j == 12 && i == 6)
                    cout << YELLOW << "  C  " << RESET;
                else if (i == 7 && j > 8 && j < 14)
                    cout << YELLOW << "  C  " << RESET;
                else if (i > 5 && j > 5 && j < 9 && i < 9)
                    cout << CYAN << "      " << RESET;

                else
                    printf("  .  ");
            }
        }
        cout << endl
             << endl;
    }
    cout << endl;
    cout << endl;
}


void *MasterThread(void *attr)
{

    int temp = (*(int *)attr);
    pla_fun *temppla_fun;
    // checking player
    if (temp == 1)
    {
        temppla_fun = &p1;
    }
    else if (temp == 2)
    {
        temppla_fun = &p2;
    }
    else if (temp == 3)
    {
        temppla_fun = &p3;
    }
    else if (temp == 4)
    {
        temppla_fun = &p4;
    }
    sem_wait(&sem2);
    for (int i = 0; i < tokens; i++)
    {
        // checing home path condition and hit rate
        if (temppla_fun->hitRate > 0 && temppla_fun->tok[i].value >= 50)
        {
            temppla_fun->tok[i].home = 1;
        }
        else
        {
            temppla_fun->tok[i].home = 0;
        }
    }
    // checking without sixes ( i.e if a pla_fun plays 20 turns without sixes he will be removed from game )
    if (temppla_fun->withoutsixturns >= 20)
    {
        temppla_fun->inGame = 0;
    }
    bool notwinflag = 0;
    for (int i = 0; i < tokens; i++)
    {
        if (!temppla_fun->tok[i].win)
        {
            notwinflag = 1;
        }
    }

    if (notwinflag == 0)
    {
        temppla_fun->is_win = 1;
    }

    sem_post(&sem2);

    pthread_exit(NULL);
}