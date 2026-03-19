#include "raylib.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define SCREEN_WIDTH 1324
#define SCREEN_HEIGHT 1024
#define BOARD_SIZE 1024

#define P1_COLOR PURPLE 
#define P2_COLOR BLUE
#define CAPTURE (Color){255,0,0,100}
#define VALID (Color){200,100,0,150}
#define BACKGROUND (Color){0, 0, 0,255}

const int Tile=BOARD_SIZE/8;

typedef struct{
    int x;
    int y;
}Vec2;
typedef struct{
    int id;
    int playerid;
    Color visual_print_parameter;
    Vec2 Pos;
    int type;
    bool moved;
}Piece;

Piece P1Pieces[16];
int P1PieceCount;

Piece P2Pieces[16];
int P2PieceCount;

int models[][256]={
                    {  0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0  },//pawn-0
                    {  0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0  },//bishop-1
                    {  0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0  },//knight-2
                    {  0 , 0 , 0 , 1 , 1 , 1 , 0 , 1 , 1 , 0 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0  },//rook-3
                    {  0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 1 , 1 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 1 , 1 , 1 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0  },//queen-4
                    {  0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 1 , 1 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 1 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 1 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0  }//king-5
                };


//global variables
int currentpiece=0;
int ScorePOne;
int ScorePTwo;
int winner=-1;
//flags
bool P1Turn=true;

//valid tiles stack
Vec2* ValidTiles;
int ValidTilesHead=-1;

//state handling variables
bool gameended=false;


//function prototyping
int Indx(int x,int y){return y*8 +x;}
void freeAllocation(int* board);
void displayBoard();
int* initPieces();
void drawPieces();
void handleMouseInput(int* board);
void addToValidTiles(int id,int* board);
void clearValidTile(){ValidTilesHead=-1;}
bool isValidTilesEmpty(){return (ValidTilesHead==-1);}
Piece* findPiece(int id,int player);
void highlightValidTiles(int* board);
bool isInValidTile(int x ,int y);
bool checkCapturability(int id);
bool checkBounds(int x,int y);
void flipTurn(){
    currentpiece=0;
    P1Turn=!P1Turn;
}
void ProcessPawn(int id,int* board);
void ProcessBishop(int id,int* board);
void ProcessKnight(int id,int* board);
void ProcessRook(int id,int* board);
void ProcessQueen(int id,int* board);
void ProcessKing(int id,int* board);
void endGame(int player);
void HandleGUI(int* board);
void renderDetail();
void setupBoard(int* out);





int main()
{
    int* board=initPieces();
	InitWindow(SCREEN_WIDTH,SCREEN_HEIGHT,"Chess");
	SetTargetFPS(200);
	while(!WindowShouldClose())
	{
        BeginDrawing();
        ClearBackground(BACKGROUND);
        if(gameended)
        {
            HandleGUI(board);
        }
        else
        {
            handleMouseInput(board);
            renderDetail();
            displayBoard();
            highlightValidTiles(board);
            if(IsKeyPressed(KEY_F))P1Turn=!P1Turn;
            drawPieces();
        }
		EndDrawing();
	}
	CloseWindow();
    freeAllocation(board);
}
void freeAllocation(int* board)
{
    free(board);
    free(ValidTiles);
}
void displayBoard()
{
	for(int y=0;y<8;y++)
	{
		for(int x=0;x<8;x++)
		{
			Color c=((y%2 && (x%2==0) ) || ((y%2==0) && (x%2)))?BLACK:WHITE;
			DrawRectangle(x*Tile,y*Tile,Tile,Tile,c);
		}
	}
}

int* initPieces()
{
    int* out=(int*)malloc(64*sizeof(int));
    ValidTiles=(Vec2*)malloc(64*sizeof(Vec2));
    //setting up pieces
    setupBoard(out);
    return out;
}

//setupboard
void setupBoard(int* out)
{
    for(int i=0;i<64;i++)out[i]=0;
    int id=1;
    P1PieceCount=0;
    ScorePOne=0;
    for(int i=0;i<8;i++)
    {
        out[Indx(i,6)]=id;
        P1Pieces[P1PieceCount++]=(Piece){(id++),1,(P1_COLOR),(Vec2){i,6},0,false};
    }
    int bishop_posx=2;
    for(int i=0;i<2;i++){
        out[Indx(bishop_posx,7)]=id;
        P1Pieces[P1PieceCount++]=(Piece){(id++),1,(P1_COLOR),(Vec2){bishop_posx,7},1,false};
        bishop_posx+=3;
    }
    int knight_pos_x=1;
    for(int i=0;i<2;i++){
        out[Indx(knight_pos_x,7)]=id;
        P1Pieces[P1PieceCount++]=(Piece){(id++),1,(P1_COLOR),(Vec2){knight_pos_x,7},2,false};
        knight_pos_x+=5;
    }
    int rook_pos_x=0;
    for(int i=0;i<2;i++){
        out[Indx(rook_pos_x,7)]=id;
        P1Pieces[P1PieceCount++]=(Piece){(id++),1,(P1_COLOR),(Vec2){rook_pos_x,7},3,false};
        rook_pos_x=7;
    }
    out[Indx(3,7)]=id;
    P1Pieces[P1PieceCount++]=(Piece){(id++),1,(P1_COLOR),(Vec2){3,7},4,false};
    out[Indx(4,7)]=id;
    P1Pieces[P1PieceCount++]=(Piece){(id++),1,(P1_COLOR),(Vec2){4,7},5,false};


    id=-1;
    P2PieceCount=0;
    ScorePTwo=0;
    //player 2
    for(int i=0;i<8;i++)
    {
        out[Indx(i,1)]=id;
        P2Pieces[P2PieceCount++]=(Piece){(id--),2,(P2_COLOR),(Vec2){i,1},0,false};
    }
    bishop_posx=2;
    for(int i=0;i<2;i++){
        out[Indx(bishop_posx,0)]=id;
        P2Pieces[P2PieceCount++]=(Piece){(id--),2,(P2_COLOR),(Vec2){bishop_posx,0},1,false};
        bishop_posx+=3;
    }
    knight_pos_x=1;
    for(int i=0;i<2;i++){
        out[Indx(knight_pos_x,0)]=id;
        P2Pieces[P2PieceCount++]=(Piece){(id--),2,(P2_COLOR),(Vec2){knight_pos_x,0},2,false};
        knight_pos_x+=5;
    }
    rook_pos_x=0;
    for(int i=0;i<2;i++){
        out[Indx(rook_pos_x,0)]=id;
        P2Pieces[P2PieceCount++]=(Piece){(id--),2,(P2_COLOR),(Vec2){rook_pos_x,0},3,false};
        rook_pos_x=7;
    }
    out[Indx(3,0)]=id;
    P2Pieces[P2PieceCount++]=(Piece){(id--),2,(P2_COLOR),(Vec2){3,0},4,false};
    out[Indx(4,0)]=id;
    P2Pieces[P2PieceCount++]=(Piece){(id--),2,(P2_COLOR),(Vec2){4,0},5,false};

}
void drawPieces()
{
    for(int i=0;i<P1PieceCount;i++)
    {
        Piece current=P1Pieces[i];
        int startx=current.Pos.x ;
        int starty=current.Pos.y ;
        if(startx==-1 || starty==-1)continue;
        int* pmodel=models[current.type];
        int spriteTile=Tile/16;
        bool isAValidTile=isInValidTile(startx,starty);
        for(int i=0;i<16;i++)
        {
            for(int j=0;j<16;j++)
            {
                if(pmodel[i*16 +j])
                {
                    DrawRectangle((startx * Tile)+(j*spriteTile),(starty* Tile)+(i*spriteTile),spriteTile,spriteTile,current.visual_print_parameter);
                }
                else if(currentpiece==current.id){
                    DrawRectangle((startx * Tile)+(j*spriteTile),(starty* Tile)+(i*spriteTile),spriteTile,spriteTile,YELLOW);
                }else if(isAValidTile)
                {
                    DrawRectangle((startx * Tile)+(j*spriteTile),(starty* Tile)+(i*spriteTile),spriteTile,spriteTile,CAPTURE);
                }


            }
        }
    }
    for(int i=0;i<P2PieceCount;i++)
    {
        Piece current=P2Pieces[i];
        int startx=current.Pos.x ;
        int starty=current.Pos.y ;
        if(startx==-1 || starty==-1)continue;
        int* pmodel=models[current.type];
        int spriteTile=Tile/16;
        bool isAValidTile=isInValidTile(startx,starty);
        for(int i=0;i<16;i++)
        {
            for(int j=0;j<16;j++)
            {
                if(pmodel[i*16 +j])
                {
                    DrawRectangle((startx * Tile)+(j*spriteTile),(starty* Tile)+(i*spriteTile),spriteTile,spriteTile,current.visual_print_parameter);
                }
                else if(currentpiece==current.id){
                    DrawRectangle((startx * Tile)+(j*spriteTile),(starty* Tile)+(i*spriteTile),spriteTile,spriteTile,YELLOW);
                }else if(isAValidTile)
                {
                    DrawRectangle((startx * Tile)+(j*spriteTile),(starty* Tile)+(i*spriteTile),spriteTile,spriteTile,CAPTURE);
                }
            }
        }
    }
}
void handleMouseInput(int* board)
{
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse=GetMousePosition();
        if(mouse.x<0 || !(mouse.x<BOARD_SIZE) || mouse.y<0 || !(mouse.y<BOARD_SIZE))return;
        Vec2 selectedTile=(Vec2) {mouse.x/Tile,mouse.y/Tile};
        int selectedPieceId=board[Indx(selectedTile.x,selectedTile.y)];
        if(selectedPieceId!=0 && (P1Turn&&selectedPieceId>0 || !P1Turn&&selectedPieceId<0))
        {
            currentpiece=selectedPieceId;
            clearValidTile();
            addToValidTiles(selectedPieceId,board);
            printf("SelectedId:%d\n",selectedPieceId);
        }
        else if(selectedPieceId==0 && currentpiece!=0 && isInValidTile(mouse.x/Tile,mouse.y/Tile))
        {
            Piece* currentWorkingPiece=findPiece(currentpiece,(P1Turn)?1:2);
            board[Indx(currentWorkingPiece->Pos.x,currentWorkingPiece->Pos.y)]=0;
            currentWorkingPiece->Pos.x=mouse.x/Tile;
            currentWorkingPiece->Pos.y=mouse.y/Tile;
            board[Indx(currentWorkingPiece->Pos.x,currentWorkingPiece->Pos.y)]=currentWorkingPiece->id;
            clearValidTile();
            currentWorkingPiece->moved=true;
            flipTurn();
        }
        else if(selectedPieceId!=0 && currentpiece!=0 && checkCapturability(selectedPieceId) && isInValidTile(mouse.x/Tile,mouse.y/Tile))
        {
            Piece* currentWorkingPiece=findPiece(currentpiece,(P1Turn)?1:2);
            board[Indx(currentWorkingPiece->Pos.x,currentWorkingPiece->Pos.y)]=0;
            currentWorkingPiece->Pos.x=mouse.x/Tile;
            currentWorkingPiece->Pos.y=mouse.y/Tile;
            board[Indx(currentWorkingPiece->Pos.x,currentWorkingPiece->Pos.y)]=currentWorkingPiece->id;
            currentWorkingPiece->moved=true;
            Piece* CapturingPiece=findPiece(selectedPieceId,(P1Turn)?2:1);
            if(CapturingPiece->type==5)
            {
                winner=(P1Turn)?1:2;
                endGame(1);
            }
            if(P1Turn)
            {
                ScorePOne+=1;
            }
            else ScorePTwo++;
            CapturingPiece->Pos.x=-1;
            CapturingPiece->Pos.y=-1;
            clearValidTile();
            flipTurn();
        }
    }
}
Piece* findPiece(int id,int player)
{
    Piece* start=(player==1)?P1Pieces:P2Pieces;
    int PieceCount=(player==1)?P1PieceCount:P2PieceCount;
    int indx=0;
    while(indx<PieceCount && start[indx].id!=id)indx++;
    return start+indx;
}
void addToValidTiles(int id,int* board)
{
    if(currentpiece==0)return;
    if((P1Turn && currentpiece<0) || (!P1Turn && currentpiece>0))return;
    int player=(P1Turn)?1:2;
    Piece* selectedPiece=findPiece(id,player);
    printf("Selected Type:%d \n",selectedPiece->type);
    int selectedPiece_type=selectedPiece->type;
    if(selectedPiece_type==0)//for pawn
    {
        ProcessPawn(id,board);
    }
    if(selectedPiece_type==1)
    {
        ProcessBishop(id,board);
    }
    if(selectedPiece_type==2)
    {
        ProcessKnight(id,board);
    }
    if(selectedPiece_type==3)
    {
        ProcessRook(id,board);
    }
    if(selectedPiece_type==4)
    {
        ProcessQueen(id,board);
    }
    if(selectedPiece_type==5)
    {
        ProcessKing(id,board);
    }
}
bool isInValidTile(int x ,int y)
{
    for(int i=0;i<=ValidTilesHead;i++)
    {
        Vec2 currentPeekedValidTile=ValidTiles[i];
        if(x==currentPeekedValidTile.x && y==currentPeekedValidTile.y)return true;
    }
    return false;
}
void highlightValidTiles(int* board)
{
    for(int i=0;i<=ValidTilesHead;i++)
    {
        Vec2 currentValidTile=ValidTiles[i];
        if(board[Indx(currentValidTile.x,currentValidTile.y)])continue;
        DrawRectangle(currentValidTile.x*Tile,currentValidTile.y*Tile,Tile,Tile,VALID);
    }
}
//can the piece be captured in this turn will be used inside function to deduct capture
bool checkCapturability(int id){
    if(!id)return false;
    return ((P1Turn && id<0) || (!P1Turn && id>0));
}
bool checkBounds(int x,int y)
{
    return (x<8 && x>=0) && (y<8 && y>=0);
}
void ProcessPawn(int id,int* board)
{
    int player=(P1Turn)?1:2;
    Piece* selectedPiece=findPiece(id,player);
    
    int movementForselectedPawn=(player==1)?-1:1;
    int forwardY=selectedPiece->Pos.y+movementForselectedPawn;
    if(board[Indx(selectedPiece->Pos.x,forwardY)]==0){
        ValidTiles[++ValidTilesHead]=(Vec2){selectedPiece->Pos.x,forwardY};
        if(!selectedPiece->moved && board[Indx(selectedPiece->Pos.x,forwardY+movementForselectedPawn)]==0){
            ValidTiles[++ValidTilesHead]=(Vec2){selectedPiece->Pos.x,forwardY+movementForselectedPawn};
        }
    }

    if(selectedPiece->Pos.x!=7 && checkCapturability(board[Indx(selectedPiece->Pos.x+1,forwardY)]))
    {
        printf("capture detected on right\n");
        ValidTiles[++ValidTilesHead]=(Vec2){selectedPiece->Pos.x+1,forwardY};
    }
    if(selectedPiece->Pos.x!=0 && checkCapturability(board[Indx(selectedPiece->Pos.x-1,forwardY)]))
    {
        printf("capture dectected on left");
        ValidTiles[++ValidTilesHead]=(Vec2){selectedPiece->Pos.x-1,forwardY};
    }
}
void ProcessBishop(int id,int* board)
{
    int player=(P1Turn)?1:2;
    Piece* selectedPiece=findPiece(id,player);
    //four axis

    //first quadrant diagonal
    int startx=selectedPiece->Pos.x;
    int starty=selectedPiece->Pos.y;
    int tempx=startx+1;
    int tempy=starty-1;
    while(checkBounds(tempx,tempy) && !board[Indx(tempx,tempy)])
    {
        printf("added to the stack");
        ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
        tempx++;
        tempy--;
    }
    if(checkCapturability(board[Indx(tempx,tempy)]))
    {
        ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
    }

    //second quadrant diagonal movement
    tempx=startx-1;
    tempy=starty-1;
    while(checkBounds(tempx,tempy) && !board[Indx(tempx,tempy)])
    {
        printf("added to the stack");
        ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
        tempx--;
        tempy--;
    }
    if(checkBounds(tempx,tempy) && checkCapturability(board[Indx(tempx,tempy)]))
    {
        ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
    }

    //third quadrant diagnonal movement
    tempx=startx-1;
    tempy=starty+1;
    while(checkBounds(tempx,tempy) && !board[Indx(tempx,tempy)])
    {
        printf("added to the stack");
        ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
        tempx--;
        tempy++;
    }
    if(checkBounds(tempx,tempy) && checkCapturability(board[Indx(tempx,tempy)]))
    {
        ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
    }

    //fourth quadrant diagonal movement
    tempx=startx+1;
    tempy=starty+1;
    while(checkBounds(tempx,tempy) && !board[Indx(tempx,tempy)])
    {
        printf("added to the stack");
        ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
        tempx++;
        tempy++;
    }
    if(checkBounds(tempx,tempy) && checkCapturability(board[Indx(tempx,tempy)]))
    {
        ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
    }

    //all basis covered for bishop
}
void ProcessKnight(int id,int* board)
{
    int player=(P1Turn)?1:2;
    Piece* selectedPiece=findPiece(id,player);

    Vec2 knight_movement[]={
        (Vec2){1,-2},
        (Vec2){-1,-2},
        (Vec2){2,-1},
        (Vec2){2,1},
        (Vec2){1,2},
        (Vec2){-1,2},
        (Vec2){-2,-1},
        (Vec2){-2,1},
    };
    for(int i=0;i<8;i++)
    {
        Vec2 current_movement_parameter=knight_movement[i];
        Vec2 peeking_tile=(Vec2){selectedPiece->Pos.x+current_movement_parameter.x,selectedPiece->Pos.y+current_movement_parameter.y};
        if(checkBounds(peeking_tile.x,peeking_tile.y) && (board[Indx(peeking_tile.x,peeking_tile.y)]==0 || checkCapturability(board[Indx(peeking_tile.x,peeking_tile.y)])))
        {
            ValidTiles[++ValidTilesHead]=(Vec2){peeking_tile.x,peeking_tile.y};
        }
    }
}
void ProcessRook(int id,int* board)
{
    int player=(P1Turn)?1:2;
    Piece* selectedPiece=findPiece(id,player);   
    //moves in four cordinal directions
    //dir one 
    Vec2 Rook_Directions[]={
        (Vec2){0,-1},
        (Vec2){1,0},
        (Vec2){0,1},
        (Vec2){-1,0}
    };
    for(int i=0;i<4;i++)
    {
        Vec2 current_processing_direction=Rook_Directions[i];
        int tempx=selectedPiece->Pos.x+current_processing_direction.x;
        int tempy=selectedPiece->Pos.y+current_processing_direction.y;
        while(checkBounds(tempx,tempy) && board[Indx(tempx,tempy)]==0)
        {
            ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
            tempx+=current_processing_direction.x;
            tempy+=current_processing_direction.y;
        }
        if(checkBounds(tempx,tempy) && checkCapturability(board[Indx(tempx,tempy)]))
        {
            ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
        }
    }
}
void ProcessQueen(int id,int* board)
{
    ProcessBishop(id,board);
    ProcessRook(id,board);
}
void ProcessKing(int id,int* board)
{
    int player=(P1Turn)?1:2;
    Piece* selectedPiece=findPiece(id,player);   
    Vec2 king_movements[]={
        (Vec2){0,1},
        (Vec2){1,0},
        (Vec2){-1,0},
        (Vec2){0,-1},
        (Vec2){1,1},
        (Vec2){1,-1},
        (Vec2){-1,-1},
        (Vec2){-1,1}
    };
    for(int i=0;i<8;i++)
    {
        Vec2 current_king_movement_parameter=king_movements[i];
        int tempx=selectedPiece->Pos.x+current_king_movement_parameter.x;
        int tempy=selectedPiece->Pos.y+current_king_movement_parameter.y;
        if(checkBounds(tempx,tempy) && (board[Indx(tempx,tempy)]==0 || checkCapturability(board[Indx(tempx,tempy)])))
        {
            ValidTiles[++ValidTilesHead]=(Vec2){tempx,tempy};
        }
    }
}
void endGame(int player)
{
    printf("Player %d won",player);
    gameended=true;
}
void renderDetail()
{
    const int SIDEBAR_WIDTH=SCREEN_WIDTH-BOARD_SIZE;
    const int margin_left=10;
    const int margin_top=10;
    const int BORDER_THICKNESS=5;
    int startx=BOARD_SIZE;
    int starty=0;
    DrawRectangleLinesEx((Rectangle){startx,0,SCREEN_WIDTH-BOARD_SIZE,SCREEN_HEIGHT},BORDER_THICKNESS,GREEN);
    startx+=BORDER_THICKNESS+margin_left;
    starty+=BORDER_THICKNESS+margin_top;
    char Heading[]="CHESS";
    const int headingFontSize=80;
    const int heading_width=MeasureText(Heading,headingFontSize);
    const int headingStartX=BOARD_SIZE+(SIDEBAR_WIDTH/2 - heading_width/2);
    DrawText("CHESS",headingStartX,starty,headingFontSize,GREEN);
    starty+=headingFontSize;
    starty+=50;
    const int secondaryFontSize=40;
    char scoreStringOne[255];
    sprintf(scoreStringOne,"Player 1: %d",ScorePOne);
    DrawText(scoreStringOne,BOARD_SIZE+(SIDEBAR_WIDTH/2)-(MeasureText(scoreStringOne,secondaryFontSize)/2),starty,secondaryFontSize,GREEN);
    starty+=10+secondaryFontSize;
    char scoreStringTwo[255];
    sprintf(scoreStringTwo,"Player 2: %d",ScorePTwo);
    DrawText(scoreStringTwo,BOARD_SIZE+(SIDEBAR_WIDTH/2)-(MeasureText(scoreStringTwo,secondaryFontSize)/2),starty,secondaryFontSize,GREEN);
}
void HandleGUI(int* board)
{
    ClearBackground(BLACK);
    //winner message
    if(winner==1)DrawText("PLAYER ONE WON!",(SCREEN_WIDTH/2)-(MeasureText("PLAYER ONE WON!",100)/2),100,100,P1_COLOR);
    if(winner==2)DrawText("PLAYER TWO WON!",(SCREEN_WIDTH/2)-(MeasureText("PLAYER TWO WON!",100)/2),100,100,P2_COLOR);
    Vector2 mouse=GetMousePosition();
    const int padding=10;
    const int fontSize=30;
    const int restartButtonSize=MeasureText("Restart",fontSize) + padding +padding;
    const Vec2 restartButtonPos=(Vec2){(SCREEN_WIDTH/2)-((restartButtonSize/2)),SCREEN_HEIGHT/2-50-padding};
    bool hover;
    if( (mouse.x>restartButtonPos.x && mouse.x-restartButtonPos.x<restartButtonSize) && (mouse.y>restartButtonPos.y && mouse.y-restartButtonPos.y <fontSize+padding+padding))
    {
        hover=true;
    }
    else{
        hover=false;
    }
    if(hover)
    {
        DrawRectangle(restartButtonPos.x,restartButtonPos.y,restartButtonSize,fontSize+padding+padding,GREEN);
        DrawText("Restart",restartButtonPos.x+padding,restartButtonPos.y+padding,fontSize,BLACK);
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            gameended=false;
            setupBoard(board);
        }
    }
    else{
        DrawRectangleLines(restartButtonPos.x,restartButtonPos.y,restartButtonSize,fontSize+padding+padding,GREEN);
        DrawText("Restart",restartButtonPos.x+padding,restartButtonPos.y+padding,fontSize,GREEN);
    }
}