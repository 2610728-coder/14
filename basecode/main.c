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

#ifdef _WIN32
#include <windows.h>
#endif

#define BOARDFILEPATH "marbleBoardConfig.txt"
#define FOODFILEPATH "marbleFoodConfig.txt"
#define FESTFILEPATH "marbleFestivalConfig.txt"


//board configuration parameters
static int board_nr;
static int food_nr;
static int festival_nr;
static int player_nr;


typedef struct smm_player_s
{
    char name[MAX_CHARNAME];
    int credit;             //누적 학점
    int energy;             //현재 에너지
    int position;           //현재 위치 (노드 번호)
    int isGraduated;        //졸업 여부
    int isExperimenting;    //실험중 상태
    int expThreshold;       //실험 성공 기준값
} smm_player_t;

static smm_player_t player[MAX_PLAYER];


//function prototypes
int isGraduated(void); //check if any player is graduated
void generatePlayers(int n, int initEnergy); //generate a new player
void goForward(int player, int step); //make player go "step" steps on the board (check if player is graduated)
void printPlayerStatus(void); //print all player status at the beginning of each turn
int takeLecture(int player, char *lectureName, int credit, int energy); //take the lecture (insert a grade of the player)
void* findGrade(int player, char *lectureName); //find the grade from the player's grade history
void printGrades(int player); //print all the grade history of the player


//input helpers ------------------------------------------------------------------------------------
static void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

//한 줄을 입력받아 첫 글자를 반환 (엔터만 치면 '\n')
static int readKey(void)
{
    int c = getchar();
    if (c == EOF)
    {
        printf("\n입력이 종료되어 게임을 끝냅니다.\n");
        exit(0);
    }
    if (c != '\n')
        clearInputBuffer();
    return c;
}

//보드에서 해당 유형의 첫번째 노드 위치를 찾음 (없으면 -1)
static int findNodeByType(int type)
{
    int i;
    for (i=0;i<board_nr;i++)
    {
        if (smmObj_getObjectType(smmdb_getData(LISTNO_NODE, i)) == type)
            return i;
    }
    return -1;
}


//player functions ---------------------------------------------------------------------------------
int isGraduated(void)
{
    int i;
    for (i=0;i<player_nr;i++)
    {
        if (player[i].isGraduated == 1)
            return i;
    }
    return -1;
}

void generatePlayers(int n, int initEnergy)
{
    int i;

    for (i=0;i<n;i++)
    {
        printf("Input %i'th player name: ", i+1);
        scanf("%199s", player[i].name);
        clearInputBuffer();

        player[i].credit = 0;
        player[i].energy = initEnergy;
        player[i].position = 0;
        player[i].isGraduated = 0;
        player[i].isExperimenting = 0;
        player[i].expThreshold = 0;
    }
}

void printPlayerStatus(void)
{
    int i;

    printf("\n=========================== PLAYER STATUS ===========================\n");
    for (i=0;i<player_nr;i++)
    {
        void* nodePtr = smmdb_getData(LISTNO_NODE, player[i].position);
        printf("%-12s : 위치 %2i(%s), 실험중 %s, 누적학점 %2i, 현재에너지 %3i\n",
               player[i].name,
               player[i].position,
               smmObj_getObjectName(nodePtr),
               player[i].isExperimenting ? "O" : "X",
               player[i].credit,
               player[i].energy);
    }
    printf("=====================================================================\n");
}

void printGrades(int player_idx)
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE + player_idx);

    printf("\n----- %s 수강 이력 (%i과목) -----\n", player[player_idx].name, len);
    for (i=0;i<len;i++)
    {
        void* gradePtr = smmdb_getData(LISTNO_OFFSET_GRADE + player_idx, i);
        printf("  %-16s 학점 %2i, 성적 %s\n",
               smmObj_getObjectName(gradePtr),
               smmObj_getObjectCredit(gradePtr),
               smmObj_getGradeName(smmObj_getObjectGrade(gradePtr)));
    }
    printf("  총 이수 학점 : %i\n", player[player_idx].credit);
    printf("-------------------------------------\n");
}

void* findGrade(int player_idx, char *lectureName)
{
    int i;
    int len = smmdb_len(LISTNO_OFFSET_GRADE + player_idx);

    for (i=0;i<len;i++)
    {
        void* gradePtr = smmdb_getData(LISTNO_OFFSET_GRADE + player_idx, i);
        if (strcmp(smmObj_getObjectName(gradePtr), lectureName) == 0)
            return gradePtr;
    }
    return NULL;
}

int takeLecture(int player_idx, char *lectureName, int credit, int energy)
{
    int grade = rand()%MAX_GRADE;
    void* gradePtr = smmObj_genObject(lectureName, SMMOBJ_TYPE_GRADE, SMMNODE_TYPE_LECTURE, credit, energy, grade);

    smmdb_addTail(LISTNO_OFFSET_GRADE + player_idx, gradePtr);
    player[player_idx].credit += credit;
    player[player_idx].energy -= energy;

    return grade;
}

int rolldie(int player_idx)
{
    int c;

    while (1)
    {
        printf("%s 차례 : 아무 키나 누르면 주사위를 굴립니다 (g: 성적 보기) : ", player[player_idx].name);
        c = readKey();
        if (c == 'g' || c == 'G')
            printGrades(player_idx);
        else
            break;
    }

    return (rand()%MAX_DIE + 1);
}

void goForward(int player_idx, int step)
{
    int i;

    printf("%s 이동 : %s", player[player_idx].name,
           smmObj_getObjectName(smmdb_getData(LISTNO_NODE, player[player_idx].position)));

    for (i=0;i<step;i++)
    {
        void* nodePtr;

        player[player_idx].position = (player[player_idx].position + 1)%board_nr;
        nodePtr = smmdb_getData(LISTNO_NODE, player[player_idx].position);
        printf(" -> %s", smmObj_getObjectName(nodePtr));

        //집을 지나가는 순간 에너지 보충, 졸업 학점을 채웠으면 즉시 종료
        if (smmObj_getObjectType(nodePtr) == SMMNODE_TYPE_HOME)
        {
            player[player_idx].energy += smmObj_getObjectEnergy(nodePtr);
            printf("(에너지 +%i)", smmObj_getObjectEnergy(nodePtr));

            if (player[player_idx].credit >= GRADUATE_CREDIT)
            {
                player[player_idx].isGraduated = 1;
                break;
            }
        }
    }
    printf("\n");
}


//실험중인 플레이어의 실험 시도
static void doExperiment(int player_idx)
{
    void* nodePtr = smmdb_getData(LISTNO_NODE, player[player_idx].position);
    int die_result;

    printf("%s 실험중! (성공 기준값 : %i 이상)\n", player[player_idx].name, player[player_idx].expThreshold);
    die_result = rolldie(player_idx);

    player[player_idx].energy -= smmObj_getObjectEnergy(nodePtr);
    printf("주사위 결과 : %i (에너지 -%i)\n", die_result, smmObj_getObjectEnergy(nodePtr));

    if (die_result >= player[player_idx].expThreshold)
    {
        player[player_idx].isExperimenting = 0;
        printf("실험 성공! 실험이 종료되었습니다. 다음 턴부터 이동할 수 있습니다.\n");
    }
    else
    {
        printf("실험 실패... 실험실에 머무릅니다.\n");
    }
}


//action code when a player stays at a node
void actionNode(int player_idx)
{
    void* nodePtr = smmdb_getData(LISTNO_NODE, player[player_idx].position);
    char* name = smmObj_getObjectName(nodePtr);
    int type = smmObj_getObjectType(nodePtr);
    int credit = smmObj_getObjectCredit(nodePtr);
    int energy = smmObj_getObjectEnergy(nodePtr);

    printf("[%s] %s 도착 (%s)\n", player[player_idx].name, name, smmObj_getTypeName(type));

    switch(type)
    {
        case SMMNODE_TYPE_LECTURE:
        {
            int c;

            if (findGrade(player_idx, name) != NULL)
            {
                printf("이미 수강한 강의입니다.\n");
                break;
            }
            if (player[player_idx].energy < energy)
            {
                printf("에너지가 부족해서 수강할 수 없습니다. (필요 %i, 현재 %i)\n", energy, player[player_idx].energy);
                break;
            }

            do
            {
                printf("%s (학점 %i, 소요에너지 %i) 수강하시겠습니까? (y: 수강 / n: 드랍) : ", name, credit, energy);
                c = readKey();
            }
            while (c != 'y' && c != 'Y' && c != 'n' && c != 'N');

            if (c == 'y' || c == 'Y')
            {
                int grade = takeLecture(player_idx, name, credit, energy);
                printf("%s 수강 완료! 성적 : %s (누적학점 %i, 남은에너지 %i)\n",
                       name, smmObj_getGradeName(grade), player[player_idx].credit, player[player_idx].energy);
            }
            else
            {
                printf("%s 강의를 드랍했습니다.\n", name);
            }
            break;
        }

        case SMMNODE_TYPE_RESTAURANT:
            player[player_idx].energy += energy;
            printf("식사로 에너지 %i 보충! (현재에너지 %i)\n", energy, player[player_idx].energy);
            break;

        case SMMNODE_TYPE_LABORATORY:
            //실험 노드를 거쳐 온 경우에만 실험중 상태가 되므로, 그냥 머무를 때는 아무 동작 없음
            printf("실험실에 들렀습니다. (실험중이 아님)\n");
            break;

        case SMMNODE_TYPE_HOME:
            //에너지 보충은 goForward()에서 집을 지나는 순간 처리됨
            break;

        case SMMNODE_TYPE_GOTOLAB:
        {
            int labPos = findNodeByType(SMMNODE_TYPE_LABORATORY);
            if (labPos < 0)
            {
                printf("보드에 실험실이 없습니다.\n");
                break;
            }
            player[player_idx].isExperimenting = 1;
            player[player_idx].expThreshold = rand()%MAX_DIE + 1;
            player[player_idx].position = labPos;
            printf("실험중 상태가 되어 %s(으)로 이동합니다! (실험 성공 기준값 : %i)\n",
                   smmObj_getObjectName(smmdb_getData(LISTNO_NODE, labPos)), player[player_idx].expThreshold);
            break;
        }

        case SMMNODE_TYPE_FOODCHANCE:
        {
            void* foodPtr;
            if (food_nr <= 0)
                break;
            foodPtr = smmdb_getData(LISTNO_FOODCARD, rand()%food_nr);
            player[player_idx].energy += smmObj_getObjectEnergy(foodPtr);
            printf("음식카드 [%s] 획득! 에너지 %+i (현재에너지 %i)\n",
                   smmObj_getObjectName(foodPtr), smmObj_getObjectEnergy(foodPtr), player[player_idx].energy);
            break;
        }

        case SMMNODE_TYPE_FESTIVAL:
        {
            void* festPtr;
            if (festival_nr <= 0)
                break;
            festPtr = smmdb_getData(LISTNO_FESTCARD, rand()%festival_nr);
            printf("축제 미션 : %s\n", smmObj_getObjectName(festPtr));
            printf("미션을 수행한 뒤 엔터를 누르세요...");
            readKey();
            break;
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
    int turn;
    int winner;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);    //설정 파일과 소스가 UTF-8이므로 콘솔 출력도 UTF-8로
#endif

    board_nr = 0;
    food_nr = 0;
    festival_nr = 0;

    srand((unsigned int)time(NULL));


    //1. import parameters ---------------------------------------------------------------------------------
    //1-1. boardConfig
    if ((fp = fopen(BOARDFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", BOARDFILEPATH);
        getchar();
        return -1;
    }

    printf("Reading board component......\n");
    while (4 == fscanf(fp, "%199s %i %i %i", name, &type, &credit, &energy)) //read a node parameter set
    {
        //store the parameter set
        void* nodePtr = smmObj_genObject(name, SMMOBJ_TYPE_NODE, type, credit, energy, 0);
        smmdb_addTail(LISTNO_NODE, nodePtr);
        printf("  node %2i : %-16s type %i(%s), credit %2i, energy %2i\n",
               board_nr, name, type, smmObj_getTypeName(type), credit, energy);
        board_nr++;
    }
    fclose(fp);
    printf("Total number of board nodes : %i\n", board_nr);

    if (board_nr == 0 || smmObj_getObjectType(smmdb_getData(LISTNO_NODE, 0)) != SMMNODE_TYPE_HOME)
    {
        printf("[ERROR] the first node of the board should be home.\n");
        return -1;
    }


    //1-2. food card config
    if ((fp = fopen(FOODFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        return -1;
    }

    printf("\n\nReading food card component......\n");
    while (2 == fscanf(fp, "%199s %i", name, &energy)) //read a food parameter set
    {
        //store the parameter set
        void* foodPtr = smmObj_genObject(name, SMMOBJ_TYPE_FOOD, 0, 0, energy, 0);
        smmdb_addTail(LISTNO_FOODCARD, foodPtr);
        printf("  food %2i : %-16s energy %i\n", food_nr, name, energy);
        food_nr++;
    }
    fclose(fp);
    printf("Total number of food cards : %i\n", food_nr);


    //1-3. festival card config
    if ((fp = fopen(FESTFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTFILEPATH);
        return -1;
    }

    printf("\n\nReading festival card component......\n");
    while (1 == fscanf(fp, "%199s", name)) //read a festival card string
    {
        //store the parameter set
        void* festPtr = smmObj_genObject(name, SMMOBJ_TYPE_FEST, 0, 0, 0, 0);
        smmdb_addTail(LISTNO_FESTCARD, festPtr);
        printf("  festival %2i : %s\n", festival_nr, name);
        festival_nr++;
    }
    fclose(fp);
    printf("Total number of festival cards : %i\n", festival_nr);


    //2. Player configuration ---------------------------------------------------------------------------------
    while (1)
    {
        //input player number to player_nr
        printf("\nInput player no. (1~%i): ", MAX_PLAYER);
        int ret = scanf("%i", &player_nr);
        if (ret == EOF)
            return -1;
        if (ret != 1)
            player_nr = 0;
        clearInputBuffer();

        if (player_nr > 0 && player_nr <= MAX_PLAYER)
            break;
        printf("잘못된 입력입니다.\n");
    }

    //시작 에너지 = 집 노드의 보충 에너지
    generatePlayers(player_nr, smmObj_getObjectEnergy(smmdb_getData(LISTNO_NODE, 0)));


    //3. SM Marble game starts ---------------------------------------------------------------------------------
    turn = 0;
    while (isGraduated() < 0) //is anybody graduated?
    {
        int die_result;

        //4-1. initial printing
        printPlayerStatus();

        if (player[turn].isExperimenting)
        {
            //실험중이면 이동하지 않고 실험 시도
            doExperiment(turn);
        }
        else
        {
            //4-2. die rolling (if not in experiment)
            die_result = rolldie(turn);
            printf("주사위 결과 : %i\n", die_result);

            //4-3. go forward
            goForward(turn, die_result);
            if (player[turn].isGraduated)
                break;

            //4-4. take action at the destination node of the board
            actionNode(turn);
        }

        //4-5. next turn
        turn = (turn + 1)%player_nr;
    }


    //5. game end ---------------------------------------------------------------------------------
    winner = isGraduated();
    printf("\n*********************************************************\n");
    printf("  %s 졸업! (누적학점 %i) 게임을 종료합니다.\n", player[winner].name, player[winner].credit);
    printf("*********************************************************\n");
    printGrades(winner);

    return 0;
}
