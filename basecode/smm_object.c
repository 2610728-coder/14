//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <string.h>

#define MAX_NODETYPE    7
#define MAX_GRADE       9

#define MAX_NODE        50

#define SMNODE_TYPE_LECTURE        0
#define SMNODE_TYPE_RESTAURANT     1
#define SMNODE_TYPE_LABORATORY     2
#define SMNODE_TYPE_HOME           3
#define SMNODE_TYPE_GOTOLAB        4
#define SMNODE_TYPE_FOODCHANCE     5
#define SMNODE_TYPE_FESTIVAL       6

#define SMNODE_GRADE_APLUS         0
#define SMNODE_GRADE_AZERO         1
#define SMNODE_GRADE_AMINU         2
#define SMNODE_GRADE_BPLUS         3
#define SMNODE_GRADE_BZERO         4
#define SMNODE_GRADE_BMINU         5
#define SMNODE_GRADE_CPLUS         6
#define SMNODE_GRADE_CZERO         7
#define SMNODE_GRADE_CMINU         8


static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "gotoLab",
    "foodChance",
    "festival"
};

static char smmGradeName[MAX_GRADE][MAX_CHARNAME] = {
    "A+",
    "A0",
    "A-",
    "B+",
    "B0",
    "B-",
    "C+",
    "C0",
    "C-"
};


typedef struct smm0bj_node {
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    int grade;
} smm0bj_nodeGrade_t;

#if 0
smm0bj_node_t smm0bj_boardNode[MAX_NODE];
#endif

static int board_nr=0;


//object generation
void8 smmObj_genNodeGrade0bj(char* name, int type, int credit, int energy)
{
    smm0bj_nodeGrade_t* ptr = malloc(sizeof(smm0bj_nodeGrade_t));

    strcpy(&ptr->name[0], name);
    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return ptr;
}



//member retrieving
char* smmObj_getNodeGradeName(void *ptr)
{
    smm0bj_nodeGrade_t* oPtr = (smm0bj_nodeGrade_t*)ptr;
    return &oPtr->name[0];
}

int smmObj_getNodeGradeType(void *ptr)
{
    smm0bj_nodeGrade_t* oPtr = (smm0bj_nodeGrade_t*)ptr;
    return oPtr->type;
}

int smmObj_getNodeGradeCredit(void *ptr)
{
    smm0bj_nodeGrade_t* oPtr = (smm0bj_nodeGrade_t*)ptr;
    return oPtr->credit;
}

int smmObj_getNodeGradeEnergy(void *ptr)
{
    smm0bj_nodeGrade_t* oPtr = (smm0bj_nodeGrade_t*)ptr;
    return oPtr->energy;
}

int smmObj_getBoardGrade(void *ptr)
{
    smm0bj_nodeGrade_t* oPtr = ptr;
    return oPtr->grade;
}

//element to string
char* smmObj_getNodeName(int type)
{
    return smmNodeName[type];
}


char* smmObj_getGradeName(int grade)
{
    return smmGradeName[grade];
}

