/* Student 1: Muhammad Abdullah Malik (25I-3006)
   Student 2: Ayesha Malik (25I-3002)
   
   Section: SE-D */

#include<iostream>
#include<string>
#include<iomanip>
#include<windows.h>
#include<conio.h>
#include<cstdlib>
#include<ctime>
#include<fstream>
using namespace std;

int player1score=0, computerscore=0, player2score=0; // Keeps track of scores of all contestants
char colour;  // The colour number in the menu
int shipcolor;  // Colour of ship as we declared after setcolor function
char player1[10][10];
char A1[10][10], B1[10][10], C1[10][10], D1[10][10], E1[10][10], A2[10][10], B2[10][10], C2[10][10], D2[10][10], E2[10][10];  /* Stores the cells of a specific ship. '1' means player1 ships and '2' means
                                                                                                                                 player2 or computer ships. A for Airceaft, B for Battleship, 
																																 C for Destroyer, D for Submarine, E for Patrol Boat */
int callcustom=1;   // Used in setting ships manually function
int callrandom=1;   // Used in setting ships randomly function
int shotsplayer1=6, shotsplayer2=6, shotscomputer=6;  // Keeps a track of shots of player
int attack=1;    // Used in playerattack function to check whose ship is being attacked
string player1name, player2name;

void clearScreen() {
	system("CLS"); //For Windows
}

// Set text and background color in Windows console
void setColor(int textColor, int bgColor)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), bgColor * 16 + textColor);
}
const int BLACK = 0;
const int BLUE = 1;
const int GREEN = 2;
const int CYAN = 3;
const int RED = 4;
const int MAGENTA = 5;
const int YELLOW = 6;
const int WHITE = 7;

void initializeBoard(char board[10][10]);
void printBoard(char board[10][10]);
void clearScreen();
void printGameBoard(char playerboard[10][10], char computerboard[10][10], int &score1, int &score2);
void setCustomShips(char board[10][10]);
void setRandomShips(char board[10][10]);
void vsComputer(char playerBoard[10][10], char computerBoard[10][10]);
void vsPlayer(char board1[10][10], char board2[10][10]);
void playerAttack(char opponetBoard[10][10], int &playerScore);
void computerAttack(char playerBoard[10][10], int &computerScore);
void updateScore(int &score);
void showGameMenu();
void displayResult(int player1Score, int player2Score);
void clearBoard(char board[10][10]);
void printBoard(char board[10][10]);
void leaderBoard();
void resetLeaderBoard();
void showLeaderboard(const string playerNames[], const int scores[], int totalPlayers);
void updateLeaderBoard(string playerName, int score);
  
void displayResult (int player1Score, int player2Score)  // Determines the winner when all the ships of a player are sinked
{
	// When the shots of one player become 1, the other player wins
	if (shotsplayer2==1 || shotscomputer==1)
	{
		clearScreen();
	    cout<<player1name<<" wins with a score of "<<player1Score<<"!"<<endl;
	    updateLeaderBoard(player1name, player1Score);
	    cout<<"(Press any key to end the game...)"<<endl;
	    getch();
	    clearScreen();
	}
	else if (shotsplayer1==1)
	{
	    clearScreen();
		cout<<player2name<<" wins with a score of "<<player2Score<<"!"<<endl;
		updateLeaderBoard(player2name, player2Score);
	    cout<<"(Press any key to end the game...)"<<endl;
	    getch();
	    clearScreen();
    }
}

void updateLeaderBoard(string playerName, int score)
{
    if (playerName == "" || playerName == "0")
        return;

    // NOW open for writing
    ofstream ViewScore("highscorers.txt", ios::app);
    if (!ViewScore)
    {
        cout << "Error opening LeaderBoard.txt\n";
        return;
    }

    // WRITE SCORE
    ViewScore << playerName << " " << score << endl;
    ViewScore.close();
}


void leaderBoard()
{
    string names[100];
    int scores[100];
    int count = 0;
    
    ifstream ViewScore("highscorers.txt");

    if (!ViewScore)
    {
        cout << "No scores have been saved yet." << endl;
        return;
    }
    // NOW read the scores (file is still open!)
    while (ViewScore >> names[count] >> scores[count])
    {
        count++;
        if (count >= 100) break;
    }

    ViewScore.close();

    if (count == 0)
    {
        cout << "No scores have been saved yet." << endl;
        return;
    }

    // sorting highest to lowest
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (scores[j] > scores[i])
            {
                int tempScore=scores[i];
                scores[i]=scores[j];
                scores[j]=tempScore;

                string tempName = names[i];
                names[i] = names[j];
                names[j] = tempName;

            }
        }
    }

    int total;
    if (count < 10)
        total = count;
    else
        total = 10;
		
		  
    // Rewrite the FILE with sorted content
    ofstream outFile("highscorers.txt", ios::trunc);
    int line=1;
    for (int i = 0; i < count; i++)
    {
        outFile<<names[i]<< " "<< scores[i] << endl;
        line++;
        if (line==11)
        {
        	break;
		}
    }
    outFile.close();

    showLeaderboard(names, scores, total);
}


void showLeaderboard(const string playerNames[], const int scores[], int totalPlayers)
{
    for (int i = 0; i < totalPlayers; i++)
    {
        cout << i + 1 << ". " << playerNames[i] << "   " << scores[i] << endl;
    }

   
}

void resetLeaderBoard()
{
	char choice;
    cout << "\nAre you sure you want to reset the leaderboard? (Y/N): ";
    cin >> choice;
    
    if(choice == 'Y' || choice == 'y')
    {
        ofstream ViewScore("highscorers.txt", ios::trunc); // trunc clears the file
        ViewScore.close();
        cout << "Leaderboard has been reset successfully!" << endl;
    }
    else
    {
        cout << "Reset cancelled." << endl;
    }
}

void updateScore(int &score)
{
	score+=10;
}

void setCustomShips(char board[10][10])
{
    if (callcustom==1)   // Used for setting ships of player1 manually
    {
    	if (colour=='1')
	    {
		    shipcolor=6;
	    }
	    else if (colour=='2')
	    {
		    shipcolor=2;
	    }
	    else if (colour=='3')
 	    {
		    shipcolor=5;
	    }
	    else if (colour=='4')
        {
    	    shipcolor=3;
	    }
	    else if (colour=='5')
        {
    	    shipcolor=7;
	    }
	    
	    int i=1;
	    while (i<=5)   // Every time the loop runs, a ship is placed
	    {
		    int startrow, startcol, size;
	        char placement;
	        string name;
	        bool overlap=false;
	    
		    if (i==1)
		    {
			    name="Aircraft";
			    size=5;
		    }
		    else if (i==2)
		    {
			    name="Battleship";
			    size=4;
		    }
		    else if (i==3)
		    {
		        name="Destroyer";
			    size=3;
		    }
		    else if (i==4)
		    {
			   name="Submarine";
			   size=3;
		    }
		    else if (i==5)
		    {
			   name="Patrol Boat";
			   size=2;
		    }
		    cout<<"Place "<<name<<" of size "<<size<<endl;
		
		    cout<<"Enter starting row (0-9): ";
		    cin>>startrow;
		    while (startrow<0 || startrow>9)    // Our board is of 10x10 grid
		    {
			    cout<<"Invalid row. Enter again: ";
			    cin>>startrow;
		    }
		    cout<<"Enter starting column (0-9): ";
		    cin>>startcol;
		    while (startcol<0 || startcol>9)    // Our board is of 10x10 grid
		    {
			   cout<<"Invalid column. Enter again: ";
			   cin>>startcol;
		    }
		    
		    cout<<"Enter 'H' to place the ship horizontally OR 'V' to place the ship vertically: ";
		    cin>>placement;
		    while (placement!='H' && placement!='V' && placement!='h' && placement!='v')
		    {
			    cout<<"Invalid placement. Enter again: ";
			    cin>>placement;
		    }
		    
		    if (placement=='H' || placement=='h')
	        {
	    	    if (startcol+size>10)
	    	    {
	    		    cout<<"Ship is going out of bound. Enter data again "<<endl;
	    		    continue;
			    }
		    }
		    else if (placement=='V' || placement=='v')
		    {
			    if (startrow+size>10)
			    {
				    cout<<"Ship is going out of bound. Enter data again "<<endl;
	    		    continue;
			    }
		    }
		
		    // Checking if a ship is overlapping with another already placed ship
		    if (placement=='H' || placement=='h')
		    {
			    for (int j=startcol; j<startcol+size; j++)
			    {
				    if (board[startrow][j]=='S')
				    {
					    overlap=true;                       
					    break;
				    }   
			    }
		    }
		    else if (placement=='V' || placement=='v')
		    {
			    for (int j=startrow; j<startrow+size; j++)
			    {
				    if (board[j][startcol]=='S')
				    { 
				    	overlap=true;
					    break;
				    }
			    }
		    }
		
		    if (overlap)
		    {
			    cout<<"Ships are overlaping. Enter data again"<<endl;
			    continue;
		    }
		
		    /* Now here the ships are palced and the specific cells of ships are saved in their own arrays like A1 for Airceaft, B1 for Battleship, C1 for Destroyer, D1 for Submarine, 
		       E1 for Patrol Boat. This is done so because it is needed to check the condition for the sinking of the ships later in the game*/
		       
		    if (placement=='H' || placement=='h')
		    {
			    for (int j=startcol; j<startcol+size; j++)
			    {
				    board[startrow][j]='S';
				    if (i==1)
				    {
					    A1[startrow][j]='S';
				    }
				    else if (i==2)
				    {
					    B1[startrow][j]='S';
				    }
				    else if (i==3)
				    {
					    C1[startrow][j]='S';
				    }
				    else if (i==4)
				    {
					    D1[startrow][j]='S';
				    }
				    else if (i==5)
				    {
					    E1[startrow][j]='S';
				    }
			    }
		    }
		    else if (placement=='V' || placement=='v')
		    {
			    for (int j=startrow; j<startrow+size; j++)
			    {
				    board[j][startcol]='S';
				    if (i==1)
				    {
					    A1[j][startcol]='S';
				    }
				    else if (i==2)
				    {
					    B1[j][startcol]='S';
				    }
				    else if (i==3)
				    {
					    C1[j][startcol]='S';
				    }
				    else if (i==4)
				    {
					    D1[j][startcol]='S';
				    }
				    else if (i==5)
				    {
					    E1[j][startcol]='S';
				    }
			    }
		   } 
		   clearScreen();
		   printBoard(board);
		   i++;
	    }
	}
	
	
	else if (callcustom==2)   // Used for setting ships of player2 manually
    {
    	if (colour=='1')
	    {
		    shipcolor=6;
	    }
	    else if (colour=='2')
	    {
		    shipcolor=2;
	    }
	    else if (colour=='3')
 	    {
		    shipcolor=5;
	    }
	    else if (colour=='4')
        {
    	    shipcolor=3;
	    }
	    else if (colour=='5')
        {
    	    shipcolor=7;
	    }
	
	    int i=1;
	    while (i<=5)    // Every time the loop runs, a ship is placed
	    {
		    int startrow, startcol, size;
	        char placement;
	        string name;
	        bool overlap=false;
	    
		    if (i==1)
		    {
			    name="Aircraft";
			    size=5;
		    }
		    else if (i==2)
		    {
			    name="Battleship";
			    size=4;
		    }
		    else if (i==3)
		    {
		        name="Destroyer";
			    size=3;
		    }
		    else if (i==4)
		    {
			   name="Submarine";
			   size=3;
		    }
		    else if (i==5)
		    {
			   name="Patrol Boat";
			   size=2;
		    }
		    cout<<"Place "<<name<<" of size "<<size<<endl;
		
		    cout<<"Enter starting row (0-9): ";
		    cin>>startrow;
		    while (startrow<0 || startrow>9)    // Our board is of 10x10 grid
		    {
			    cout<<"Invalid row. Enter again: ";
			    cin>>startrow;
		    }
		    cout<<"Enter starting column (0-9): ";
		    cin>>startcol;
		    while (startcol<0 || startcol>9)    // Our board is of 10x10 grid
		    {
			   cout<<"Invalid column. Enter again: ";
			   cin>>startcol;
		    }
		    
		    cout<<"Enter 'H' to place the ship horizontally OR 'V' to place the ship vertically: ";
		    cin>>placement;
		    while (placement!='H' && placement!='V' && placement!='h' && placement!='v')
		    {
			    cout<<"Invalid placement. Enter again: ";
			    cin>>placement;
		    }
		
		    if (placement=='H' || placement=='h')
	        {
	    	    if (startcol+size>10)
	    	    {
	    		    cout<<"Ship is going out of bound. Enter data again "<<endl;
	    		    continue;
			    }
		    }
		    else if (placement=='V' || placement=='v')
		    {
			    if (startrow+size>10)
			    {
				    cout<<"Ship is going out of bound. Enter data again "<<endl;
	    		    continue;
			    }
		    }

		    // Checking if a ship is overlapping with another already placed ship
		    if (placement=='H' || placement=='h')
		    {
			    for (int j=startcol; j<startcol+size; j++)
			    {
				    if (board[startrow][j]=='S')
				    {
					    overlap=true;
					    break;
				    }   
			    }
		    }
		    else if (placement=='V' || placement=='v')
		    {
			    for (int j=startrow; j<startrow+size; j++)
			    {
				    if (board[j][startcol]=='S')
				    { 
				    	overlap=true;
					    break;
				    }
			    }
		    }
		
		    if (overlap)
		    {
			    cout<<"Ships are overlaping. Enter data again"<<endl;
			    continue;
		    }
		
		    /* Now here the ships are palced and the specific cells of ships are saved in their own arrays like A2 for Airceaft, B2 for Battleship, C2 for Destroyer, D2 for Submarine, 
		       E2 for Patrol Boat. This is done so because it is needed to check the condition for the sinking of the ships later in the game*/
		       
		    if (placement=='H' || placement=='h')
		    {
			    for (int j=startcol; j<startcol+size; j++)
			    {
				    board[startrow][j]='S';
				    if (i==1)
				    {
					    A2[startrow][j]='S';
				    }
				    else if (i==2)
				    {
					    B2[startrow][j]='S';
				    }
				    else if (i==3)
				    {
					    C2[startrow][j]='S';
				    }
				    else if (i==4)
				    {
					    D2[startrow][j]='S';
				    }
				    else if (i==5)
				    {
					    E2[startrow][j]='S';
				    }
			    }
		    }
		    else if (placement=='V' || placement=='v')
		    {
			    for (int j=startrow; j<startrow+size; j++)
			    {
				    board[j][startcol]='S';
				    if (i==1)
				    {
					    A2[j][startcol]='S';
				    }
				    else if (i==2)
				    {
					    B2[j][startcol]='S';
				    }
				    else if (i==3)
				    {
					    C2[j][startcol]='S';
				    }
				    else if (i==4)
				    {
					    D2[j][startcol]='S';
				    }
				    else if (i==5)
				    {
					    E2[j][startcol]='S';
				    }
			    }
		   } 
		   clearScreen();
		   printBoard(board);
		   i++;
	    }
    }
     
}


void setRandomShips(char board[10][10])
{
    if (callrandom==1)   // Used for setting ships of player1 manually
    {
    	if (colour=='1')
	    {
		    shipcolor=6;
	    }
	    else if (colour=='2')
	    {
		    shipcolor=2;
	    }
	    else if (colour=='3')
 	    {
		    shipcolor=5;
	    }
	    else if (colour=='4')
        {
    	    shipcolor=3;
	    }
	    else if (colour=='5')
        {
    	    shipcolor=7;
	    }
	
	    int i=1;
	    while (i<=5)   // Every time the loop runs, a ship is placed
	    {
		    int startrow=rand()%10, startcol=rand()%10, size;
	        int placement=rand()%2;  // 0 for horizontal, 1 for vertical
	        string name;
	        bool overlap=false;
	    
		    if (i==1)
		    {
			    name="Aircraft";
			    size=5;
		    }
		    else if (i==2)
		    {
			    name="Battleship";
			    size=4;
		    }
		    else if (i==3)
		    {
			    name="Destroyer";
			    size=3;
		    }
		    else if (i==4)
		    {
			    name="Submarine";
			    size=3;
		    }
		    else if (i==5)
		    {
			    name="Patrol Boat";
			    size=2;
		    }
		
		    if (placement==0)
	        {   
	    	    if (startcol+size>10)   // Our board is of 10x10 grid
	    	    {
	    		    continue;
			    }
		    }
		    else if (placement==1)
		    {
			    if (startrow+size>10)   // Our board is of 10x10 grid
			    {
	    		    continue;
			    }
		    }
	        
	        // Checking if a ship is overlaping with an already placed ship
		    if (placement==0)
		    {
			    for (int j=startcol; j<startcol+size; j++)
			    {
				    if (board[startrow][j]=='S')
				    {
					    overlap=true;
					    break;
				    }
			    }
		    }
		    else if (placement==1)
		    {
			    for (int j=startrow; j<startrow+size; j++)
			    {
				    if (board[j][startcol]=='S')
				    {
					   overlap=true;
					   break;
				    } 
			    }
		    }
		
		    if (overlap)
		    {
			    continue;
		    }
		
		    /* Now here the ships are palced and the specific cells of ships are saved in their own arrays like A1 for Airceaft, B1 for Battleship, C1 for Destroyer, D1 for Submarine, 
		       E1 for Patrol Boat. This is done so because it is needed to check the condition for the sinking of the ships later in the game*/
		       
		    if (placement==0)
		    {
			    for (int j=startcol; j<startcol+size; j++)
			    {
				    board[startrow][j]='S';
				    if (i==1)
				    {
					    A1[startrow][j]='S';
				    }
				    else if (i==2)
				    {
					    B1[startrow][j]='S';
				    }
				    else if (i==3)
				    {
					    C1[startrow][j]='S';
				    }
				    else if (i==4)
				    {
		        		D1[startrow][j]='S';
				    }
				    else if (i==5)
				    {
					    E1[startrow][j]='S';
				    }
			    }
		    }
		    else if (placement==1)
		    {
			    for (int j=startrow; j<startrow+size; j++)
			    {
				    board[j][startcol]='S';
				    if (i==1)
				    {
					    A1[j][startcol]='S';
				    }
				    else if (i==2)
				    {
					    B1[j][startcol]='S';
				    }
				    else if (i==3)
				    {
					    C1[j][startcol]='S';
				    }
				    else if (i==4)
				    {
					    D1[j][startcol]='S';
				    }
				    else if (i==5)
				    {
					    E1[j][startcol]='S';
				    }
		 	    }   
		    }
		    i++;
        }
	}
	
	
	else if (callrandom==2)  // Used for placing the ships of computer or player2 randomly
    {
    	if (colour=='1')
	    {
		    shipcolor=6;
	    }
	    else if (colour=='2')
	    {
		    shipcolor=2;
	    }
	    else if (colour=='3')
 	    {
		    shipcolor=5;
	    }
	    else if (colour=='4')
        {
    	    shipcolor=3;
	    }
	    else if (colour=='5')
        {
    	    shipcolor=7;
	    }
	    
	    int i=1;
	    while (i<=5)   // Every time it runs a ship is placed
	    {
		    int startrow=rand()%10, startcol=rand()%10, size;
	        int placement=rand()%2;  // 0 for horizontal, 1 for vertical
	        string name;
	        bool overlap=false;
	    
		    if (i==1)
		    {
			    name="Aircraft";
			    size=5;
		    }
		    else if (i==2)
		    {
			    name="Battleship";
			    size=4;
		    }
		    else if (i==3)
		    {
			    name="Destroyer";
			    size=3;
		    }
		    else if (i==4)
		    {
			    name="Submarine";
			    size=3;
		    }
		    else if (i==5)
		    {
			    name="Patrol Boat";
			    size=2;
		    }
		
		    if (placement==0)
	        {   
	    	    if (startcol+size>10)
	    	    {
	    		    continue;
			    }
		    }
		    else if (placement==1)
		    {
			    if (startrow+size>10)
			    {
	    		    continue;
			    }
		    }
		
		    // Checking if a ship is overlaping with an already placed ship
		    if (placement==0)
		    {
			    for (int j=startcol; j<startcol+size; j++)
			    {
				    if (board[startrow][j]=='S')
				    {
					    overlap=true;
					    break;
				    }
			    }
		    }
		    else if (placement==1)
		    {
			    for (int j=startrow; j<startrow+size; j++)
			    {
				    if (board[j][startcol]=='S')
				    {
					   overlap=true;
					   break;
				    } 
			    }
		    }
		
		    if (overlap)
		    {
			    continue;
		    }
		
		    /* Now here the ships are palced and the specific cells of ships are saved in their own arrays like A2 for Airceaft, B2 for Battleship, C2 for Destroyer, D2 for Submarine, 
		       E2 for Patrol Boat. This is done so because it is needed to check the condition for the sinking of the ships later in the game*/
		       
		    if (placement==0)
		    {
			    for (int j=startcol; j<startcol+size; j++)
			    {
				    board[startrow][j]='S';
				    if (i==1)
				    {
					    A2[startrow][j]='S';
				    }
				    else if (i==2)
				    {
					    B2[startrow][j]='S';
				    }
				    else if (i==3)
				    {
					    C2[startrow][j]='S';
				    }
				    else if (i==4)
				    {
		        		D2[startrow][j]='S';
				    }
				    else if (i==5)
				    {
					    E2[startrow][j]='S';
				    }
			    }
		    }
		    else if (placement==1)
		    {
			    for (int j=startrow; j<startrow+size; j++)
			    {
				    board[j][startcol]='S';
				    if (i==1)
				    {
					    A2[j][startcol]='S';
				    }
				    else if (i==2)
				    {
					    B2[j][startcol]='S';
				    }
				    else if (i==3)
				    {
					    C2[j][startcol]='S';
				    }
				    else if (i==4)
				    {
					    D2[j][startcol]='S';
				    }
				    else if (i==5)
				    {
					    E2[j][startcol]='S';
				    }
		 	    }   
		    }
		    i++;
        }
	}
}


void vsComputer(char playerBoard[10][10], char computerBoard[10][10])   // Handles the logic of player vs computer mode
{
	cout<<"--------------------------------------------------------"<<endl;
	cout<<"                    START NEW GAME"<<endl;
	cout<<"--------------------------------------------------------"<<endl;
	cout<<"Enter your name: ";
	cin.ignore();
	getline(cin, player1name);
	player2name="Computer";
	cout<<endl<<"Chose the colour of your ship:"<<endl;
	setColor(6,0);
	cout<<"1. Yellow"<<endl;
	setColor(2,0);
	cout<<"2. Green"<<endl;
	setColor(5,0);
	cout<<"3. Purple"<<endl;
	setColor(3,0);
	cout<<"4. Cyan"<<endl;
	setColor(7,0);
	cout<<"5. White"<<endl;
	cin>>colour;
	while (colour<'1' || colour>'5')
	{
		cout<<"Invalid colour! Enter again: ";
		cin>>colour;
	}
	clearScreen();
	setColor(7,0);
	initializeBoard(playerBoard);   // Initializes the board of player1 with ~ in every cell at start
	cout<<endl;
	char placement;
	cout<<"Chose placement option (1=Manual and 2=Random): ";
	cin>>placement;
	while (placement<'1' || placement>'2')
	{
		cout<<"Invalid Placement. Enter again: ";
		cin>>placement;
	}
	
	if (placement=='2')
	{
		clearScreen();
		callrandom=1;  // Because currently we are dealing with player1 (or simply player as there is no player2)
		setRandomShips(playerBoard);
		printBoard(playerBoard);
		cout<<"(Press any key to start the attack...)";
		getch();
	}
	else
	{
		clearScreen();
		printBoard(playerBoard);
		cout<<endl<<"You have 5 ships of different sizes to place"<<endl<<endl;
		cout<<"Aircraft Carrier - 5 blocks"<<endl;
        cout<<"Battleship - 4 blocks"<<endl;
        cout<<"Destroyer - 3 blocks"<<endl;
        cout<<"Submarine - 3 blocks"<<endl;
        cout<<"Patrol Boat - 2 blocks"<<endl<<endl; 
		callcustom=1;  // Because currently we are dealing with player1 (or simply player as there is no player2---there is computer playing)
        setCustomShips(playerBoard);
        cout<<"(Press any key to start the attack...)";
		getch();
	}
	clearBoard(computerBoard);   // Clears the board of computer with ~ to set new ships
	clearScreen();
	callrandom=2;  // Because we are now setting ships for computer
	setRandomShips(computerBoard);
	
	int i=0;
	while (true) // Runs until the game ends and switches turns between player and computer
	{
		if (i%2==0)   // Runs when it's player turn
		{
			clearScreen();
			printGameBoard(playerBoard, computerBoard, player1score, computerscore);  // Prints the attack board
			cout<<endl;
			attack=1;  // Currently player1 is attacking
			playerAttack(computerBoard, player1score);
			clearScreen();
			printGameBoard(playerBoard, computerBoard, player1score, computerscore);  // Displays the resultant board after all the shots
			cout<<endl<<"(Press any key to get to computer turn ...)";
			getch();
		    
		    // Checks the winning condition after every turn 
			if (shotscomputer==1)    
		    {
		    	clearScreen();
			    displayResult (player1score, computerscore);
			    break;
		    }
		    else if (shotsplayer1==1)
		    {
		    	clearScreen();
			    displayResult (player1score, computerscore);
			    break;
		    }   
		    
		}
		
		else   // Runs when it's computer turn
		{
			clearScreen();
//			printGameBoard(computerBoard, playerBoard, computerscore, player1score);  // Prints the attack board
			cout<<endl;
			computerAttack(playerBoard, computerscore);
			clearScreen();
			printGameBoard(computerBoard, playerBoard, computerscore, player1score);
			// Printing computer board here, showing the scenario after the computer has done attacking the player's ships
			cout<<endl<<"Computer has successfully attacked! Your turn now"<<endl;
			cout<<"(Press any key to get to your turn ...)";
			getch();
			
			// Checks the winning condition after every turn 
			if (shotscomputer==1)
		    {
		    	clearScreen();
			    displayResult (player1score, computerscore);
			    break;
		    }
		    else if (shotsplayer1==1)
		    {
		    	clearScreen();
			    displayResult (player1score, computerscore);
			    break;
		    }   
		}
		
		i++;
	}
}


void vsPlayer(char board1[10][10], char board2[10][10])   // Handles the logic of player vs computer mode
{
	cout<<"--------------------------------------------------------"<<endl;
	cout<<"                    START NEW GAME"<<endl;
	cout<<"--------------------------------------------------------"<<endl;
	cout<<"Enter Player 1 name: ";
	cin.ignore();
	getline(cin, player1name);
	cout<<endl<<"Enter Player 2 name: ";
	getline(cin, player2name);
	clearScreen();
	
	// PLAYER 1
	cout<<endl<<player1name<<endl;
	cout<<"Chose the colour of your ship:"<<endl;
	setColor(6,0);
	cout<<"1. Yellow"<<endl;
	setColor(2,0);
	cout<<"2. Green"<<endl;
	setColor(5,0);
	cout<<"3. Purple"<<endl;
	setColor(3,0);
	cout<<"4. Cyan"<<endl;
	setColor(7,0);
	cout<<"5. White"<<endl;
	cin>>colour;
	while (colour<'1' || colour>'5')
	{
		cout<<"Invalid colour! Enter again: ";
		cin>>colour;
	}
	clearScreen();
	setColor(7,0);
	initializeBoard(board1);   // Initializes the board of player1 with ~ in every cell at start
	cout<<endl;
	
	//set ships board 1
	char placement1;
	cout<<"Chose placement option (1=Manual and 2=Random): ";
	cin>>placement1;
	while (placement1<'1' || placement1>'2')
	{
		cout<<"Invalid Placement. Enter again: ";
		cin>>placement1;
	}
	
	if (placement1=='2')
	{
		clearScreen();
		callrandom=1;   // Because currently we are dealing with player1
		setRandomShips(board1);
		printBoard(board1);
		cout<<"(Press any key to continue...)";
		getch();
	}
	else
	{
		clearScreen();
		printBoard(board1);
		cout<<endl<<"You have 5 ships of different sizes to place"<<endl<<endl;
		cout<<"Aircraft Carrier - 5 blocks"<<endl;
        cout<<"Battleship - 4 blocks"<<endl;
        cout<<"Destroyer - 3 blocks"<<endl;
        cout<<"Submarine - 3 blocks"<<endl;
        cout<<"Patrol Boat - 2 blocks"<<endl<<endl;   
        callrandom=1;  // Because currently we are dealing with player1
        setCustomShips(board1);
        cout<<"(Press any key to continue...)";
		getch();
	}
	
	clearScreen();
	
	// PLAYER 2
	cout<<endl<<player2name<<endl;
	cout<<"Chose the colour of your ship:"<<endl;
	setColor(6,0);
	cout<<"1. Yellow"<<endl;
	setColor(2,0);
	cout<<"2. Green"<<endl;
	setColor(5,0);
	cout<<"3. Purple"<<endl;
	setColor(3,0);
	cout<<"4. Cyan"<<endl;
	setColor(7,0);
	cout<<"5. White"<<endl;
	cin>>colour;
	
	while (colour<'1' || colour>'5')
	{
		cout<<"Invalid colour! Enter again: ";
		cin>>colour;
	}
	clearScreen();
	setColor(7,0);
	initializeBoard(board2);  // Initializes the board of player2 with ~ in every cell at start
	cout<<endl;
	
	//set ships board 2
	char placement2;
	cout<<"Chose placement option (1=Manual and 2=Random): ";
	cin>>placement2;
	while (placement2<'1' || placement2>'2')
	{
		cout<<"Invalid Placement. Enter again: ";
		cin>>placement2;
	}
	
	if (placement2=='2')
	{
		clearScreen();
		callrandom=2;   // Because currently we are dealing with player2
		setRandomShips(board2);
		printBoard(board2);
		cout<<"(Press any key to start the attack...)";
		getch();
	}
	else
	{
		clearScreen();
		printBoard(board2);
		cout<<endl<<"You have 5 ships of different sizes to place"<<endl<<endl;
		cout<<"Aircraft Carrier - 5 blocks"<<endl;
        cout<<"Battleship - 4 blocks"<<endl;
        cout<<"Destroyer - 3 blocks"<<endl;
        cout<<"Submarine - 3 blocks"<<endl;
        cout<<"Patrol Boat - 2 blocks"<<endl<<endl;   
        callcustom=2;   // Because currently we are dealing with player2
        setCustomShips(board2);
        cout<<"(Press any key to continue...)";
		getch();
	}
	
	int i=0;
	while (true)   // Runs until the game ends and also switches turns
	{
		if (i%2==0)  // Runs when it's player1 turn
		{
			clearScreen();
			printGameBoard(board1, board2, player1score, player2score);
			cout<<endl;
			attack=1;   // Because currently player1 is attacking
			playerAttack(board2, player1score);
			clearScreen();
			printGameBoard(board1, board2, player1score, player2score);
			cout<<endl<<player1name<<" has successfully attacked!"<<endl;
			cout<<"(Press any key to get to "<<player2name<<"'s turn...)";
			getch();
			
			// Checks the winning condition after every turn
			if (shotsplayer2==1)
		    {
		    	clearScreen();
			    displayResult (player1score, player2score);
			    break;
		    }
		    else if (shotsplayer1==1)
		    {
		    	clearScreen();
			    displayResult (player1score, player2score);
			    break;
		    } 	
		}
		else  // Runs when it's player2 turn
		{
			clearScreen();
			printGameBoard(board2, board1, player2score, player1score);
			cout<<endl;
			attack=2;   // Because currently player2 is attacking
			playerAttack(board1, player2score);
			clearScreen();
			printGameBoard(board2, board1, player2score, player1score);
			cout<<endl<<player2name<<" has successfully attacked!"<<endl;
			cout<<"(Press any key to get to "<<player1name<<"'s turn...)";
			getch();
			
			// Checks the winning condition after every turn
			if (shotsplayer2==1)
		    {
		    	clearScreen();
			    displayResult (player1score, player2score);
			    break;
		    }
		    else if (shotsplayer1==1)
		    {
		    	clearScreen();
			    displayResult (player1score, player2score);
			    break;
		    } 
		}
		i++;
	}
	
}


void computerAttack(char playerBoard[10][10], int &computerScore)
{
	int shotnum=1;  // Stores the current shot number
//	cout<<"Computer turn: I have "<<shotscomputer<<" shot(s)"<<endl<<endl;
	int i=shotscomputer;
	while (i>0)  // While shots are greater than 0
	{
		int row=rand()%10, column=rand()%10;  
		if (playerBoard[row][column]=='X' || playerBoard[row][column]=='O' || playerBoard[row][column]=='D')  // If a cell is already attacked, it moves on
		{
			continue;
		}
		
		if (playerBoard[row][column]=='S')  // Checks if there is a ship placed on that cell
		{
			playerBoard[row][column]='X';   // Hits that ship
			
			
			// It basically checks if that cell was of the first ship of player i.e Aircraft
			if (A1[row][column]=='S' || A1[row][column]=='X')
			{
				static int counter1=0;
				A1[row][column]='X';
				counter1++;
				
				// It checks if all the cells of that ship were hit 
				if (counter1==5)
				{
					
			        /* Now here program actually doesn't know what was the direction of that placed ship so it checks all possible directions one by one and if it finds that all the cells
					   of that ship in that direction are hit so it just markes them as 'D' destroyed or sinked */
					if (A1[row][column]=='X' && A1[row][column-1]=='X' && A1[row][column-2]=='X' && A1[row][column-3]=='X' && A1[row][column-4]=='X')
					{
						for (int i=0; i<5; i++)
						{
							playerBoard[row][column-i]='D';
						}
					}
					else if (A1[row][column]=='X' && A1[row][column+1]=='X' && A1[row][column+2]=='X' && A1[row][column+3]=='X' && A1[row][column+4]=='X')
					{
						for (int i=0; i<5; i++)
						{
							playerBoard[row][column+i]='D';
						}
					}
					else if (A1[row][column]=='X' && A1[row-1][column]=='X' && A1[row-2][column]=='X' && A1[row-3][column]=='X' && A1[row-4][column]=='X')
					{
						for (int i=0; i<5; i++)
						{
							playerBoard[row-i][column]='D';
						}
					}
					else if (A1[row][column]=='X' && A1[row+1][column]=='X' && A1[row+2][column]=='X' && A1[row+3][column]=='X' && A1[row+4][column]=='X')
					{
						for (int i=0; i<5; i++)
						{
							playerBoard[row+i][column]='D';
						}
					}
					
					shotsplayer1--;
				}
			}
			
			
			// Same logic is followed for all next ships
			else if (B1[row][column]=='S' || B1[row][column]=='X')
			{
				static int counter2=0;
				B1[row][column]='X';
				counter2++;
				if (counter2==4)
				{
					if (B1[row][column]=='X' && B1[row][column-1]=='X' && B1[row][column-2]=='X' && B1[row][column-3]=='X')
					{
						for (int i=0; i<4; i++)
						{
							playerBoard[row][column-i]='D';
						}
					}
					else if (B1[row][column]=='X' && B1[row][column+1]=='X' && B1[row][column+2]=='X' && B1[row][column+3]=='X')
					{
						for (int i=0; i<4; i++)
						{
							playerBoard[row][column+i]='D';
						}
					}
					else if (B1[row][column]=='X' && B1[row-1][column]=='X' && B1[row-2][column]=='X' && B1[row-3][column]=='X')
					{
						for (int i=0; i<4; i++)
						{
							playerBoard[row-i][column]='D';
						}
					}
					else if (B1[row][column]=='X' && B1[row+1][column]=='X' && B1[row+2][column]=='X' && B1[row+3][column]=='X')
					{
						for (int i=0; i<4; i++)
						{
							playerBoard[row+i][column]='D';
						}
					}
					
					shotsplayer1--;
				}
			}
			else if (C1[row][column]=='S' || C1[row][column]=='X')
			{
				static int counter3=0;
				C1[row][column]='X';
				counter3++;
				if (counter3==3)
				{
					if (C1[row][column]=='X' && C1[row][column-1]=='X' && C1[row][column-2]=='X' )
					{
						for (int i=0; i<3; i++)
						{
							playerBoard[row][column-i]='D';
						}
					}
					else if (C1[row][column]=='X' && C1[row][column+1]=='X' && C1[row][column+2]=='X' )
					{
						for (int i=0; i<3; i++)
						{
							playerBoard[row][column+i]='D';
						}
					}
					else if (C1[row][column]=='X' && C1[row-1][column]=='X' && C1[row-2][column]=='X' )
					{
						for (int i=0; i<3; i++)
						{
							playerBoard[row-i][column]='D';
						}
					}
					else if (C1[row][column]=='X' && C1[row+1][column]=='X' && C1[row+2][column]=='X')
					{
						for (int i=0; i<3; i++)
						{
							playerBoard[row+i][column]='D';
						}
					}
					
					shotsplayer1--;
				}
			}
			else if (D1[row][column]=='S' || D1[row][column]=='X')
			{
				static int counter4=0;
				D1[row][column]='X';
				counter4++;
				if (counter4==3)
				{
					if (D1[row][column]=='X' && D1[row][column-1]=='X' && D1[row][column-2]=='X' )
					{
						for (int i=0; i<3; i++)
						{
							playerBoard[row][column-i]='D';
						}
					}
					else if (D1[row][column]=='X' && D1[row][column+1]=='X' && D1[row][column+2]=='X' )
					{
						for (int i=0; i<3; i++)
						{
							playerBoard[row][column+i]='D';
						}
					}
					else if (D1[row][column]=='X' && D1[row-1][column]=='X' && D1[row-2][column]=='X' )
					{
						for (int i=0; i<3; i++)
						{
							playerBoard[row-i][column]='D';
						}
					}
					else if (D1[row][column]=='X' && D1[row+1][column]=='X' && D1[row+2][column]=='X')
					{
						for (int i=0; i<3; i++)
						{
							playerBoard[row+i][column]='D';
						}
					}
					
					shotsplayer1--;
				}
			}
			else if (E1[row][column]=='S' || E1[row][column]=='X')
			{
				static int counter5=0;
				E1[row][column]='X';
				counter5++;
				if (counter5==2)
				{
					if (E1[row][column]=='X' && E1[row][column-1]=='X')
					{
						for (int i=0; i<2; i++)
						{
							playerBoard[row][column-i]='D';
						}
					}
					else if (E1[row][column]=='X' && E1[row][column+1]=='X')
					{
						for (int i=0; i<2; i++)
						{
							playerBoard[row][column+i]='D';
						}
					}
					else if (E1[row][column]=='X' && E1[row-1][column]=='X')
					{
						for (int i=0; i<2; i++)
						{
							playerBoard[row-i][column]='D';
						}
					}
					else if (E1[row][column]=='X' && E1[row+1][column]=='X')
					{
						for (int i=0; i<2; i++)
						{
							playerBoard[row+i][column]='D';
						}
					}
					
					shotsplayer1--;
				}
			}
			updateScore (computerScore);
		}
		
		else  // If any ship was not present at that cell, it marks that as 'O'
		{
			playerBoard[row][column]='O';
			computerScore--;
			if (computerScore<0)
			{
				computerScore=0;
			}
		}
		
		i--, shotnum++;
    }
}


void playerAttack(char opponetBoard[10][10], int &playerScore)
{
    if (attack==1)   // Runs when player1 is attacking computer or player2
    {
    	cout<<player1name<<" turn: You have "<<shotsplayer1<<" shot(s)"<<endl<<endl;
	    int i=shotsplayer1;
	    int shotnum=1;
	    while (i>0)  // While shots are greater than 0
	    {
		    cout<<"Shot "<<shotnum<<endl;
		    int row, column;
		    cout<<"Enter row: ";
		    cin>>row;
		    while (row<0 || row>9)
		    {
			   cout<<"Incorrect row. Enter again: ";
			   cin>>row;
		    }
		    cout<<"Enter column: ";
		    cin>>column;
		    while (column<0 || column>9)
		    {
			    cout<<"Incorrect column. Enter again: ";
			    cin>>column;
		    }
		    
		    if (opponetBoard[row][column]=='X' || opponetBoard[row][column]=='O' || opponetBoard[row][column]=='D')  // If a cell is already attacked, it moves on
		    {
			    cout<<"Cell already attacked. Chose another one"<<endl;
			    continue;
		    }
		
		    if (opponetBoard[row][column]=='S')  // Checks if a ship is placed on that cell
		    {
			    opponetBoard[row][column]='X';   // Hits that ship
			    cout<<"\a";
			    
			    // It basically checks if that cell was of the first ship of player i.e Aircraft
				if (A2[row][column]=='S' || A2[row][column]=='X')
			    {
				    static int counter1=0;
				    A2[row][column]='X';
				    counter1++;
				    
				    // It checks if all the cells of that ship were hit
				    if (counter1==5)
				    {
				        /* Now here program actually doesn't know what was the direction of that placed ship so it checks all possible directions one by one and if it finds that all the cells
					       of that ship in that direction are hit so it just markes them as 'D' destroyed or sinked */
					    if (A2[row][column]=='X' && A2[row][column-1]=='X' && A2[row][column-2]=='X' && A2[row][column-3]=='X' && A2[row][column-4]=='X')
					    {
						    for (int i=0; i<5; i++)
						    {
							    opponetBoard[row][column-i]='D';
						    }
					    }
					    else if (A2[row][column]=='X' && A2[row][column+1]=='X' && A2[row][column+2]=='X' && A2[row][column+3]=='X' && A2[row][column+4]=='X')
					    {
						    for (int i=0; i<5; i++)
						    {
							    opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (A2[row][column]=='X' && A2[row-1][column]=='X' && A2[row-2][column]=='X' && A2[row-3][column]=='X' && A2[row-4][column]=='X')
					    {
						    for (int i=0; i<5; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (A2[row][column]=='X' && A2[row+1][column]=='X' && A2[row+2][column]=='X' && A2[row+3][column]=='X' && A2[row+4][column]=='X')
					    {
						    for (int i=0; i<5; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }
					    }
					    cout<<"\a\a\a\a";
					    shotscomputer--;
					    shotsplayer2--;
				    }
			    }
			    
			    
			    // Same logic is followed for all next ships
			    else if (B2[row][column]=='S' || B2[row][column]=='X')
			    {
				    static int counter2=0;
				    B2[row][column]='X';
				    counter2++;
				    if (counter2==4)
				    {
					    if (B2[row][column]=='X' && B2[row][column-1]=='X' && B2[row][column-2]=='X' && B2[row][column-3]=='X')
					    {
					        for (int i=0; i<4; i++)
						    {   
							    opponetBoard[row][column-i]='D';
						    }
					    }
					    else if (B2[row][column]=='X' && B2[row][column+1]=='X' && B2[row][column+2]=='X' && B2[row][column+3]=='X')
					    {
						    for (int i=0; i<4; i++)
						    {
						    	opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (B2[row][column]=='X' && B2[row-1][column]=='X' && B2[row-2][column]=='X' && B2[row-3][column]=='X')
					    {
						    for (int i=0; i<4; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (B2[row][column]=='X' && B2[row+1][column]=='X' && B2[row+2][column]=='X' && B2[row+3][column]=='X')
					    {
						    for (int i=0; i<4; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }
					    }
					    cout<<"\a\a\a";
					    shotscomputer--;
					    shotsplayer2--;
				    }
			    }
			    else if (C2[row][column]=='S' || C2[row][column]=='X')
			    {
				    static int counter3=0;
				    C2[row][column]='X';
				    counter3++;
				    if (counter3==3)
				    {
					    if (C2[row][column]=='X' && C2[row][column-1]=='X' && C2[row][column-2]=='X' )
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row][column-i]='D';
					  	    } 
					    }
					    else if (C2[row][column]=='X' && C2[row][column+1]=='X' && C2[row][column+2]=='X' )
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (C2[row][column]=='X' && C2[row-1][column]=='X' && C2[row-2][column]=='X' )
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (C2[row][column]=='X' && C2[row+1][column]=='X' && C2[row+2][column]=='X')
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }
					    }
					    cout<<"\a\a";
					    shotscomputer--;
					    shotsplayer2--;
				    }
			    }
			    else if (D2[row][column]=='S' || D2[row][column]=='X')
			    {
				    static int counter4=0;
				    D2[row][column]='X';
				    counter4++;
				    if (counter4==3)
			 	    {
					    if (D2[row][column]=='X' && D2[row][column-1]=='X' && D2[row][column-2]=='X')
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row][column-i]='D';
						    }
					    }
					    else if (D2[row][column]=='X' && D2[row][column+1]=='X' && D2[row][column+2]=='X')
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (D2[row][column]=='X' && D2[row-1][column]=='X' && D2[row-2][column]=='X')
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (D2[row][column]=='X' && D2[row+1][column]=='X' && D2[row+2][column]=='X')
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }
					    }
					    cout<<"\a\a";
					    shotscomputer--;
					    shotsplayer2--;
				    }
			    }
			    else if (E2[row][column]=='S' || E2[row][column]=='X')
			    {
				    static int counter5=0;
				    E2[row][column]='X';
				    counter5++;
				    if (counter5==2)
				    {
					    if (E2[row][column]=='X' && E2[row][column-1]=='X')
				 	    { 
						    for (int i=0; i<2; i++)
						    {
							    opponetBoard[row][column-i]='D';
						    }
					    }
					    else if (E2[row][column]=='X' && E2[row][column+1]=='X')
					    {
						    for (int i=0; i<2; i++)
						    {
							    opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (E2[row][column]=='X' && E2[row-1][column]=='X')
					    {
						    for (int i=0; i<2; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (E2[row][column]=='X' && E2[row+1][column]=='X')
					    {
						    for (int i=0; i<2; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }  
					    }
					    cout<<"\a";
					    shotscomputer--;
					    shotsplayer2--;
				    }
			    }
			    updateScore (playerScore);
		    }
		
		    else   // If any ship was not present at that cell, it marks that as 'O'
		    {
			    opponetBoard[row][column]='O';
			    playerScore--;
			    if (playerScore<0)
			    {
				    playerScore=0;
			    }
		    }
		
		    i--, shotnum++;
	    }
	}
	
	
	// Exact same logic as written for player1 attack is rewritten below here with just the names of variables switched
	if (attack==2)   // Runs when player2 is attacking player1
    {
    	cout<<player2name<<" turn: You have "<<shotsplayer2<<" shot(s)"<<endl<<endl;
	    int i=shotsplayer2;
	    int shotnum=1;
	    while (i>0)
	    {
		    cout<<"Shot "<<shotnum<<endl;
		    int row, column;
		    cout<<"Enter row: ";
		    cin>>row;
		    while (row<0 || row>9)
		    {
			   cout<<"Incorrect row. Enter again: ";
			   cin>>row;
		    }
		    cout<<"Enter column: ";
		    cin>>column;
		    while (column<0 || column>9)
		    {
			    cout<<"Incorrect column. Enter again: ";
			    cin>>column;
		    }
		
		    if (opponetBoard[row][column]=='X' || opponetBoard[row][column]=='O' || opponetBoard[row][column]=='D')
		    {
			    cout<<"Cell already attacked. Chose another one"<<endl;
			    continue;
		    }
		
		    if (opponetBoard[row][column]=='S')
		    {
			    opponetBoard[row][column]='X';
			    cout<<"\a";
			    if (A1[row][column]=='S' || A1[row][column]=='X')
			    {
				    static int counter1=0;
				    A1[row][column]='X';
				    counter1++;
				    if (counter1==5)
				    {
					    if (A1[row][column]=='X' && A1[row][column-1]=='X' && A1[row][column-2]=='X' && A1[row][column-3]=='X' && A1[row][column-4]=='X')
					    {
						    for (int i=0; i<5; i++)
						    {
							    opponetBoard[row][column-i]='D';
						    }
					    }
					    else if (A1[row][column]=='X' && A1[row][column+1]=='X' && A1[row][column+2]=='X' && A1[row][column+3]=='X' && A1[row][column+4]=='X')
					    {
						    for (int i=0; i<5; i++)
						    {
							    opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (A1[row][column]=='X' && A1[row-1][column]=='X' && A1[row-2][column]=='X' && A1[row-3][column]=='X' && A1[row-4][column]=='X')
					    {
						    for (int i=0; i<5; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (A1[row][column]=='X' && A1[row+1][column]=='X' && A1[row+2][column]=='X' && A1[row+3][column]=='X' && A1[row+4][column]=='X')
					    {
						    for (int i=0; i<5; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }
					    }
					    cout<<"\a\a\a\a";
					    shotsplayer1--;
				    }
			    }
			    else if (B1[row][column]=='S' || B1[row][column]=='X')
			    {
				    static int counter2=0;
				    B1[row][column]='X';
				    counter2++;
				    if (counter2==4)
				    {
					    if (B1[row][column]=='X' && B1[row][column-1]=='X' && B1[row][column-2]=='X' && B1[row][column-3]=='X')
					    {
					        for (int i=0; i<4; i++)
						    {   
							    opponetBoard[row][column-i]='D';
						    }
					    }
					    else if (B1[row][column]=='X' && B1[row][column+1]=='X' && B1[row][column+2]=='X' && B1[row][column+3]=='X')
					    {
						    for (int i=0; i<4; i++)
						    {
						    	opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (B1[row][column]=='X' && B1[row-1][column]=='X' && B1[row-2][column]=='X' && B1[row-3][column]=='X')
					    {
						    for (int i=0; i<4; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (B1[row][column]=='X' && B1[row+1][column]=='X' && B1[row+2][column]=='X' && B1[row+3][column]=='X')
					    {
						    for (int i=0; i<4; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }
					    }
					    cout<<"\a\a\a";
					    shotsplayer1--;
				    }
			    }
			    else if (C1[row][column]=='S' || C1[row][column]=='X')
			    {
				    static int counter3=0;
				    C1[row][column]='X';
				    counter3++;
				    if (counter3==3)
				    {
					    if (C1[row][column]=='X' && C1[row][column-1]=='X' && C1[row][column-2]=='X' )
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row][column-i]='D';
					  	    } 
					    }
					    else if (C1[row][column]=='X' && C1[row][column+1]=='X' && C1[row][column+2]=='X' )
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (C1[row][column]=='X' && C1[row-1][column]=='X' && C1[row-2][column]=='X' )
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (C1[row][column]=='X' && C1[row+1][column]=='X' && C1[row+2][column]=='X')
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }
					    }
					    cout<<"\a\a";
					    shotsplayer1--;
				    }
			    }
			    else if (D1[row][column]=='S' || D1[row][column]=='X')
			    {
				    static int counter4=0;
				    D1[row][column]='X';
				    counter4++;
				    if (counter4==3)
			 	    {
					    if (D1[row][column]=='X' && D1[row][column-1]=='X' && D1[row][column-2]=='X' )
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row][column-i]='D';
						    }
					    }
					    else if (D1[row][column]=='X' && D1[row][column+1]=='X' && D1[row][column+2]=='X' )
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (D1[row][column]=='X' && D1[row-1][column]=='X' && D1[row-2][column]=='X' )
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (D1[row][column]=='X' && D1[row+1][column]=='X' && D1[row+2][column]=='X')
					    {
						    for (int i=0; i<3; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }
					    }
					    cout<<"\a\a";
					    shotsplayer1--;
				    }
			    }
			    else if (E1[row][column]=='S' || E1[row][column]=='X')
			    {
				    static int counter5=0;
				    E1[row][column]='X';
				    counter5++;
				    if (counter5==2)
				    {
					    if (E1[row][column]=='X' && E1[row][column-1]=='X')
				 	    { 
						    for (int i=0; i<2; i++)
						    {
							    opponetBoard[row][column-i]='D';
						    }
					    }
					    else if (E1[row][column]=='X' && E1[row][column+1]=='X')
					    {
						    for (int i=0; i<2; i++)
						    {
							    opponetBoard[row][column+i]='D';
						    }
					    }
					    else if (E1[row][column]=='X' && E1[row-1][column]=='X')
					    {
						    for (int i=0; i<2; i++)
						    {
							    opponetBoard[row-i][column]='D';
						    }
					    }
					    else if (E1[row][column]=='X' && E1[row+1][column]=='X')
					    {
						    for (int i=0; i<2; i++)
						    {
							    opponetBoard[row+i][column]='D';
						    }  
					    }
					    cout<<"\a";
					    shotsplayer1--;
				    }
			    }
			    updateScore (playerScore);
		    }
		
		    else
		    {
			    opponetBoard[row][column]='O';
			    playerScore--;
			    if (playerScore<0)
			    {
				    playerScore=0;
			    }
		    }
		
		    i--, shotnum++;
	    }
	}
}


void printGameBoard(char player1board[10][10], char player2board[10][10], int &score1, int &score2)  // THIS FUNCTION PRINTS OUR MAIN ATTACK BOARD
{
	setColor(1,0);
	cout<<"       ENEMY BOARD                                        OPPONET                                      PLAYER BOARD"<<endl<<endl;
	setColor(7,0);
	cout<<"   0 1 2 3 4 5 6 7 8 9  "<<setw(8)<<0<<setw(6)<<1<<setw(6)<<2<<setw(6)<<3<<setw(6)<<4<<setw(6)<<5<<setw(6)<<6<<setw(6)<<7<<setw(6)<<8<<setw(6)<<9;cout<<"             0 1 2 3 4 5 6 7 8 9 "<<endl;
	cout << "                              +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+"<<endl;
	
	// It checks all the places where there has been a miss, hit or a ship has been completely sinked and hence prints the board accordingly
	for (int row=0; row<10; row++)
	{
		
		// Prints the LEFT (Enemy) dot board
		
		cout<<" "<<row<<" ";
		for (int col=0; col<10; col++)
		{
			if (player2board[row][col]=='D')
			{
				cout<<"D ";
			}
			else if (player2board[row][col]=='X')
			{
				cout<<"X ";
			}
			else if (player2board[row][col]=='O')
			{
				cout<<"O ";
			}
			else
			{
				cout<<". ";
			}
		}
		
		// Prints the MIDDLE (Enemy) BLUE board
		cout<<"      "<<row<<" ";
		for (int col=0; col<10; col++)
		{
			if (player2board[row][col]=='D')
			{
				setColor(15, 13);
				cout<<"  D  ";
				setColor(7,0); 
				cout << "¦";
			}
			else if (player2board[row][col]=='X')
			{
				setColor(15, 12);
				cout<<"  X  ";
				setColor(7,0); 
				cout << "¦";
			}
			else if (player2board[row][col]=='O')
			{
				setColor(0, 8);
				cout<<"  O  ";
				setColor(7,0); 
				cout << "¦";
			}
			else
			{
				setColor(7, 1); 
				cout << "  ~  "; 
				setColor(7,0); 
				cout << "¦";
			}
		}
		
		// Prints the RIGHT (Player) dot board
		cout<<"      "<<row<<" ";
		for (int col=0; col<10; col++)
		{
			if (player1board[row][col]=='D')
			{
				cout<<"D ";
			}
			else if (player1board[row][col]=='X')
			
			
			{
				cout<<"X ";
			}
			else if (player1board[row][col]=='O')
			{
				cout<<"O ";
			}
			else
			{
				cout<<". ";
			}
		}
		
		cout << endl;
        
        // Row separator for middle board
        cout<<"                              +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+         "<<endl;
	}
//	cout<<" Enemy Score: "<<score2<<"                                                                                  Player Score: "<<score1<<endl;
    cout<<" ";
    setColor(15,12);
    cout<<" Enemy Score: "<<score2<<" ";
    setColor(7,0);
    cout<<"                                                                                ";
    setColor(15,12);
	cout<<" Player Score: "<<score1<<" "<<endl;
	setColor(7,0);
}

void showGameMenu()
{
	srand(time(0));
	while (true)   // A loop is added here to facilitate the player to navigate through different options of MAIN MENU and then come back
	{
	    char player1[10][10], player2[10][10];
	    setColor(1, 0);
	    cout<<"====================================================="<<endl<<endl;
	    setColor(7, 0);
	    cout<<setw(40)<<"WELCOME TO BATTLESHIP GAME"<<endl<<endl;
	    setColor(1, 0);
	    cout<<"====================================================="<<endl<<endl;
	    setColor(7, 0);
	    cout<<setw(30)<<"MAIN MENU"<<endl<<endl;
	    setColor(1, 0);
	    cout<<"-----------------------------------------------------"<<endl;
	    setColor(7,0);
	    cout<<"1. Start New Game"<<endl;
	    cout<<"2. Instructions"<<endl;
	    cout<<"3. View Leaderboard"<<endl;
	    cout<<"4. Reset Leaderboard"<<endl;
	    cout<<"5. Exit"<<endl;
	    setColor(1, 0);
	    cout<<"-----------------------------------------------------"<<endl;
	    setColor(7,0);
	    char choice;
	    cout<<"Enter your choice (1-5): ";
//	    setColor(7,0);
	    cin>>choice;
	    cout<<"\a";
	    while (choice<'1' || choice>'5')
	    {
		    cout<<"Invalid answer! Enter again: ";
		    cin>>choice;
	    }
	    cout<<endl;
	
	    if (choice=='1')   // GAME STARTS
	    {
	        char option;
		    cout<<"Enter 1 ";
			setColor(6,0);
			cout << "(Player vs Computer)";
			setColor(7,0);
			cout << " or Enter 2 ";
			setColor(6,0);
			cout << "(Player vs Player): ";
		    setColor(7,0);
		    cin>>option;
		    cout<<"\a";
		    while (option<'1' || option>'2')
		    {
			    cout<<"Invalid option. Enter again: ";
		        cin>>option;
		        cout<<"\a";
		    }
		    if (option=='1')
		    {
	            clearScreen();
		        vsComputer(player1, player2);
		        cout<<endl<<"Thanks for playing the Battleship Game! Hope to see you again!"<<endl;    // GAME ENDS
		        break;
	        } 	
	        else
			{
		    	clearScreen();
			    vsPlayer(player1, player2);
			    cout<<endl<<"Thanks for playing the Battleship Game! Hope to see you again!"<<endl;    // GAME ENDS
			    break;
		    }
	    }   
	
	    else if (choice=='2')
	    {
		    clearScreen();
		    cout<<"-------------------------------------------------------------------------"<<endl<<endl;
		    cout<<setw(42)<<"INSTRUCTIONS"<<endl<<endl;
		    cout<<"-------------------------------------------------------------------------"<<endl<<endl;
		    cout<<"1. Place your ship on the board."<<endl;
		    cout<<"2. You and the computer or any other player take turns fighting shots."<<endl;
		    cout<<"3. 'O' means MISS, 'X' means HIT, 'D means SINKED'"<<endl;
		    cout<<"4. Sink all enemy ships to win!"<<endl;
		    cout<<"5. Your score is based on accuracy and speed."<<endl<<endl;
		    cout<<"--------------------------------------------------------------------------"<<endl<<endl;
		    cout<<"(Press any key to return to main menu...)"<<endl<<endl;
		    getch();
		    clearScreen();
		    continue;
	    }
	    
	    else if (choice=='3')
	    {
	    	clearScreen();
	    	setColor(1,0);
	    	cout<<"======================"<<endl;
	    	setColor(3,0);
			cout<<"     Leader Board"     << endl;
	    	setColor(1,0);
			cout<<"======================"<<endl;
			setColor(7,0);
	    	leaderBoard();
	    	cout<<"(Press any key to return to main menu...)"<<endl<<endl;
		    getch();
		    clearScreen();
		    continue;
		}
		
		else if (choice=='4')
		{
			clearScreen();
	    	cout<<"========================="<<endl;
	    	cout<<"    Reset Leader Board"   << endl;
	    	cout<<"========================="<<endl;
	    	resetLeaderBoard();
	    	cout<<"(Press any key to return to main menu...)"<<endl<<endl;
		    getch();
		    clearScreen();
		    continue;
	    	
		}
		
		else
		{
			cout<<"Exiting Game... Goodbye!\n";
			break;
		}
    }
}

void initializeBoard (char board[10][10])
{
	// Initialize 10x10 board with water '~'
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            board[i][j] = '~';
    // Print column headers (hardcoded)
    cout<<setw(6)<<0<<setw(6)<<1<<setw(6)<<2<<setw(6)<<3<<setw(6)<<4<<setw(6)<<5<<setw(6)<<6<<setw(6)<<7<<setw(6)<<8<<setw(6)<<9<< endl;

    // Top border
    cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;

    for (int i=0; i<10; i++)
    {
    	cout<<" "<<i<<"  ¦";
    	for (int j=0; j<10; j++)
    	{
            setColor(7, 1); cout << "  ~  "; setColor(7,0); cout << "¦";
		}
		cout<<endl;
		cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----¦" << endl;
	}
}

void clearBoard (char board[10][10])
{
	// Initialize 10x10 board with water '~'
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++)
            board[i][j] = '~';
}

void printBoard (char board[10][10])  // Prints the board after setting ships
{
    // Print column headers (hardcoded)
    cout<<setw(6)<<0<<setw(6)<<1<<setw(6)<<2<<setw(6)<<3<<setw(6)<<4<<setw(6)<<5<<setw(6)<<6<<setw(6)<<7<<setw(6)<<8<<setw(6)<<9<< endl;

    // Top border
    cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;

    for (int i=0; i<10; i++)
    {
    	cout<<" "<<i<<"  ¦";
    	for (int j=0; j<10; j++)
    	{
			if (board[i][j]=='S')
			{
				setColor(15, shipcolor);
				cout<<"  "<<board[i][j]<<"  ¦";
			    setColor(7,0);
			}
			else if (board[i][j]=='X')
			{
				setColor(15, 12);
				cout<<"  "<<board[i][j]<<"  ¦";
			    setColor(7,0);
			}
			else if (board[i][j]=='O')
			{
				setColor(0, 8);
				cout<<"  "<<board[i][j]<<"  ¦";
			    setColor(7,0);
			}
			else
			{
				setColor(7, 1);
				cout << "  "<<board[i][j]<<"  ¦";
				setColor(7,0);
			}
		}
		cout<<endl;
		cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----¦" << endl;
	}
}

int main()
{
	srand(time(0));
	showGameMenu();
    return 0;
}
