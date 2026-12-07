//
//  main.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include <time.h>
#include <string.h>
#include "smm_object.h"
#include "smm_database.h"
#include "smm_common.h"

#define BOARDFILEPATH "marbleBoardConfig.txt"
#define FOODFILEPATH "marbleFoodConfig.txt"
#define FESTFILEPATH "marbleFestivalConfig.txt"


//board configuration parameters
static int board_nr;
static int food_nr;
static int festival_nr;
static int player_nr;

#if 0
static int player_credit[MAX_PLAYER];
static int player_energy[MAX_PLAYER];
static int player_position[MAX_PLAYER];
static char player_name[MAX_PLAYER][MAX_CHARNAME];
#endif

typedef struct smm0bj_boardNode_s
{
    char name[MAX_CHARNAME];
    int credit;
    int energy;
    int position;
    int isGraduate;
} smm_player_t;

smm_player_t player[MAX_PLAYER];

//function prototypes
#if 0
int isGraduated(void); //check if any player is graduated
void generatePlayers(int n, int initEnergy); //generate a new player
void printGrades(int player); //print grade history of the player
void goForward(int player, int step); //make player go "step" steps on the board (check if player is graduated)
void printPlayerStatus(void); //print all player status at the beginning of each turn
float calcAverageGrade(int player); //calculate average grade of the player
smmGrade_e takeLecture(int player, char *lectureName, int credit); //take the lecture (insert a grade of the player)
void* findGrade(int player, char *lectureName); //find the grade from the player's grade history
void printGrades(int player); //print all the grade history of the player
#endif


void generatePlayers(int n, int initEnergy)
{
    int i;

    for (i=0;i<n;i++)
    {
        printf("%i'th player name: ");
        scanf("%s", &player[i].name[0]);
        player[i].credit = 0;
        player[i].energy = initEnergy;
        player[i].position = 0;
        player[i].isGraduate = 0;
        //
    }
}

void printGrades(int player);
{
    int i;
    for (i=0;i<player_nr;i++)
    {
        printf("%s credit: %i\n", player_name[i], player_credit[i]);
    }
}

void goForward(int player, int step);
{
    int i;
    for (i=0;i<step;i++)
    {
        player_position[player] = (player_position[player] +1)%board_nr;
        printf("%s -> ", smmObj_getBoardName(player_position[player]));
    }
    //player_position[player] += step;
}

int rolldie(int player)
{
    char c;
    printf(" Press any key to roll a die (press g to see grade): ");
    c = getchar();
    fflush(stdin);
    
#if 0
    if (c == 'g')
        printGrades(player);
#endif
    
    return (rand()%MAX_DIE + 1);
}


//action code when a player stays at a node
void actionNode(int player)
{
    int type; // 지금 플레이어가 있는 칸의 유형 (type 값)


    switch(type)
    {
        //case lecture
        case SMMNODE_TYPE_LECTURE:
        {
            void* nodePtr;
            //store the parameter set
            nodePtr = smmObj_genNodeGrade0bj(name, type, credit, energy, grade);
            smmdb_addTail(LISTNO_OFFSET_GRADE+player, nodePtr);
        }
        
        default:

            break;
    }
}



int main(int argc, const char * argv[]) {
    
    FILE* fp;
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    int pos = 0;
    
    board_nr = 0;
    food_nr = 0;
    festival_nr = 0;
    
    srand(time(NULL));
    
    
    //1. import parameters ---------------------------------------------------------------------------------
    //1-1. boardConfig 
    if ((fp = fopen(BOARDFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", BOARDFILEPATH);
        getchar();
        return -1;
    }
    
    printf("Reading board component......\n");
    while (4 == fscanf(fp, "%s %i %i %i", name, &type, &credit, &energy)) //read a node parameter set
    {
        void* nodePtr;
        //store the parameter set
        nodePtr = smmObj_genNodeGrade0bj(name, type, credit, energy, 0);
        smmdb_addTail(LISTNO_NODE, nodePtr);
    }
    fclose(fp);
    printf("Total number of board nodes : %i\n", board_nr);
    
    
    #if 
    //2. food card config 
    if ((fp = fopen(FOODFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        return -1;
    }
    
    printf("\n\nReading food card component......\n");
    while () //read a food parameter set
    {
        //store the parameter set
    }
    fclose(fp);
    printf("Total number of food cards : %i\n", food_nr);
    
    
    
    //3. festival card config 
    if ((fp = fopen(FESTFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTFILEPATH);
        return -1;
    }
    
    printf("\n\nReading festival card component......\n");
    while () //read a festival card string
    {
        //store the parameter set
    }
    fclose(fp);
    printf("Total number of festival cards : %i\n", festival_nr);
    #endif
    
    
    //2. Player configuration ---------------------------------------------------------------------------------
    
    do
    {
        //input player number to player_nr
        printf("Input player no.: ");
        scanf("%i", &player_nr);

        fflush(stdin);
    }
    while (player <=0 || player > MAX_PLAYER);
    generatePlayers(player_nr, );
    
    
    //3. SM Marble game starts ---------------------------------------------------------------------------------
    while (1) //is anybody graduated?
    {
        int die_result;
        
        //4-1. initial printing
        //printPlayerStatus();
        
        //4-2. die rolling (if not in experiment)
        die_result = rolldie();

        printf("node %i : %s, %i, %i, %i\n", pos,
            smmObj_getNodeGradeName(smmdb_getData(LISTNO_NODE, pos))
            smmObj_getNodeGradeType(smmdb_getData(LISTNO_NODE, pos))
            smmObj_getNodeGradeCredit(smmdb_getData(LISTNO_NODE, pos))
            smmObj_getNodeGradeEnergy(smmdb_getData(LISTNO_NODE, pos)));

        //4-3. go forward
        goForward();

		//4-4. take action at the destination node of the board
        actionNode();
        
        //4-5. next turn
        
    }
    
    return 0;
}
