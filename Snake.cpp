#include<iostream>
#include<conio.h>
#include<windows.h>//For SetConsoleCursorPosition function
#include<string>
using namespace std;
int width=167,height=40;//The height and the width of the game itself,20x20 grid
bool gameRunning;//checks if the game is running, if false game ends
int headX1,headY1,headX2,headY2;//coordinates of each snake
int foodX,foodY;//coordinate of food
int score1,score2;//score of each player
int length1,length2;//length of each tail
int tailX1[200],tailY1[200],tailX2[200],tailY2[200];//coordinates of each tail
char direction1,direction2;//direction of each snake
void resetCursor()//refreshes the screen by reseting the cursor to the start of the screen
{
    HANDLE hOut=GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord={0,0};//tells where to put the cursor at
    SetConsoleCursorPosition(hOut,coord);
}
void draw()
{
    resetCursor();
    string board="";//string to store the board
    for(int y=0;y<height;y++)
    {
        for(int x=0;x<width;x++)
        {
            bool printed=false;
            if(x==headX1 && y==headY1)//Check for Snake Heads
			{
                board+="X"; 
                printed=true;
            }
            else if(x==headX2 && y==headY2)
			{
                board+="O"; 
                printed=true;
            }
            if(!printed)//Check for Player 1 Tail
			{
                for(int i=0;i<length1;i++)
				{
                    if(tailX1[i]==x && tailY1[i]==y)
					{
                        board+="o"; 
                        printed=true;
                        break;
                    }
                }
            }
            if(!printed)//Check for Player 2 Tail
			{
                for(int i=0;i<length2;i++)
				{
                    if(tailX2[i]==x && tailY2[i]==y)
					{
                        board+="x"; 
                        printed=true;
                        break;
                    }
                }
            }
            if(!printed)//Check for Food or Background
			{
                if(x==foodX&&y==foodY)
                    board += "F";
                else
                    board+=".";
            }
        }
        board+="\n";// New line after each row
    }
    // Add player stats to the string
    board+="Player1: "+to_string(score1)+" Length: "+to_string(length1)+"\n";
    board+="Player2: "+to_string(score2)+" Length: "+to_string(length2)+"\n";
    cout<<board;//Output the entire board
}
void moveTails()//for tail movement
{
    for(int i=length1-1;i>0;i--)
	{
        tailX1[i]=tailX1[i-1];
        tailY1[i]=tailY1[i-1];
    }
    tailX1[0]=headX1;
    tailY1[0]=headY1;
    for(int i=length2-1;i>0;i--)
	{
        tailX2[i]=tailX2[i-1];
        tailY2[i]=tailY2[i-1];
    }
    tailX2[0]=headX2;
    tailY2[0]=headY2;
}
void moveHeads()//for head movement
{
    if(direction1=='w') headY1--;//Player 1 controls
    if(direction1=='s') headY1++;
    if(direction1=='a') headX1--;
    if(direction1=='d') headX1++;
    if(direction2=='i') headY2--;//Player 2 controls
    if(direction2=='k') headY2++;
    if(direction2=='j') headX2--;
    if(direction2=='l') headX2++;
    if(headX1<0) headX1=width-1;//if player goes out of the boundary, appear on the opposite side
    if(headX1>=width) headX1=0;
    if(headY1<0) headY1=height-1;
    if(headY1>=height) headY1=0;
    if(headX2<0) headX2=width-1;
    if(headX2>=width) headX2=0;
    if(headY2<0) headY2=height-1;
    if(headY2>=height) headY2=0;
}
void checkFood()//checks the foods and spawns it
{
    bool foodCaught=false;
    if(headX1==foodX && headY1==foodY)
	{
        score1+=10;
        if(length1<199)length1++;//Array safety check for player 1
        foodCaught=true;
    }
    if(headX2==foodX && headY2==foodY)
	{
        score2+=10;
        if(length2<199)length2++;//Array safety check for player 2
        foodCaught = true;
    }
    if(foodCaught)//checks if the any player caught the food
	{
        bool onSnake;//to check if the food is on any snake
        do
		{
            onSnake=false;
            foodX=rand()%width;
            foodY=rand()%height;
            if((foodX==headX1 && foodY==headY1) || (foodX==headX2 && foodY==headY2)) onSnake=true;//Check if food spawned on Player 1 or Player 2 heads
            for(int i=0;i<length1;i++)//Check if food spawned on Player 1 tail
                if(tailX1[i]==foodX&&tailY1[i]==foodY) onSnake=true;
            for(int i=0;i<length2;i++)//Check if food spawned on Player 2 tail
                if(tailX2[i]==foodX && tailY2[i]==foodY) onSnake=true;
        }
		while(onSnake);//Keep generating until food is in a clear spot
    }
}
void checkCollision()
{
    if(headX1>=width)headX1=0; else if(headX1<0) headX1=width-1;//for wrap around walls
    if(headY1>=height)headY1=0; else if(headY1<0) headY1=height-1;
    if(headX2>=width)headX2=0; else if(headX2<0) headX2=width-1;
    if(headY2>=height)headY2=0; else if(headY2<0) headY2=height-1;
    if(headX1==headX2 && headY1==headY2) gameRunning=false;//Head to Head Collision
    for(int i=0;i<length1;i++)//for Self/Opponent Tail Collisions
	{
        if(headX1==tailX1[i] && headY1==tailY1[i]) gameRunning=false;//The game is stopped when collission is detected
        if(headX2==tailX1[i] && headY2==tailY1[i]) gameRunning=false;
    }
    for (int i=0;i<length2;i++)
	{
        if(headX1==tailX2[i] && headY1==tailY2[i]) gameRunning=false;
        if(headX2==tailX2[i] && headY2==tailY2[i]) gameRunning=false;
    }
}
void getInput()//for input from user
{
    if(_kbhit())//for checking if a key is pressed without stopping the game
	{
        char key=_getch();
        if (key=='w' && direction1!='s') direction1='w';//for player 1 direction
        else if(key=='s' && direction1!='w') direction1='s';//also doesnt allow 180 degree movements
        else if(key=='a' && direction1!='d') direction1='a';
        else if(key=='d' && direction1!='a') direction1='d';
        if (key=='i' && direction2!='k') direction2='i';//for player 2 direction, same as above
        else if(key=='k' && direction2!='i') direction2='k';
        else if(key=='j' && direction2!='l') direction2='j';
        else if(key=='l' && direction2!='j') direction2='l';
    }//updates the direction of the players
}
void game()//the game itself
{
    headX1=5;headY1=5;//Starting positions of both players
    headX2=15;headY2=15;
    direction1='d';//Starting directions of both players
    direction2='j';
    score1=0;score2=0;//Starting scores of both players
    length1=1;length2=1;
    foodX=10;foodY=10;//Starting positions of food
    gameRunning=true;
    while(gameRunning)//main game loop
	{
        draw();
        getInput();
        moveTails();
        moveHeads();
        checkFood();
        checkCollision();
        Sleep(100);
    }
    system("cls");
    cout<<"GAME OVER!"<<endl;
    cout<<"Player1 Score: "<<score1<<endl;//after game over displays both players scores
    cout<<"Player2 Score: "<<score2<<endl;
    if(score1>score2) cout<<"Player 1 won"<<endl;
    else if(score2>score1) cout<<"Player 2 won"<<endl;
    else cout<<"It is a draw"<<endl;
    cout<<"Press any key to return...";//waits for user enter any key to return to menu
    _getch();
}
void menu()//Menu of the game
{
    while(true)
	{
        HANDLE hConsole=GetStdHandle(STD_OUTPUT_HANDLE);//Hides the cursor
		CONSOLE_CURSOR_INFO cursorInfo;
		GetConsoleCursorInfo(hConsole ,&cursorInfo);
		cursorInfo.bVisible = false;//set the cursor visibility to false
		SetConsoleCursorInfo(hConsole, &cursorInfo);
        cout<<"\n=== SNAKE GAME ==="<<endl;
        cout<<"1. Start Game"<<endl;//starts the game
        cout<<"2. Quit"<<endl;//quits the game
        cout<<"Select: ";
        char c=_getch();
        if(c=='1') game();
        else if(c=='2') return;
    }
}
int main()
{
    menu();
	return 0;
}
