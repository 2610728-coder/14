//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//

#include "smm_common.h"
#include "smm_object.h"
#include <string.h>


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


//노드, 음식카드, 축제카드, 수강 이력을 모두 표현하는 단일 구조체
typedef struct smmObj_object {
    char name[MAX_CHARNAME];    //노드 이름 / 음식 이름 / 축제 미션 / 강의 이름
    int objType;                //SMMOBJ_TYPE_xxx
    int type;                   //노드 유형 (SMMNODE_TYPE_xxx)
    int credit;                 //학점
    int energy;                 //소요/보충 에너지
    int grade;                  //성적 (수강 이력에서만 사용)
} smmObj_object_t;


//object generation
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, int grade)
{
    smmObj_object_t* ptr = (smmObj_object_t*)malloc(sizeof(smmObj_object_t));
    if (ptr == NULL)
        return NULL;

    strncpy(ptr->name, name, MAX_CHARNAME-1);
    ptr->name[MAX_CHARNAME-1] = '\0';
    ptr->objType = objType;
    ptr->type = type;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return ptr;
}


//member retrieving
char* smmObj_getObjectName(void* obj)
{
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->name;
}

int smmObj_getObjectObjType(void* obj)
{
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->objType;
}

int smmObj_getObjectType(void* obj)
{
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->type;
}

int smmObj_getObjectCredit(void* obj)
{
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->credit;
}

int smmObj_getObjectEnergy(void* obj)
{
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->energy;
}

int smmObj_getObjectGrade(void* obj)
{
    smmObj_object_t* ptr = (smmObj_object_t*)obj;
    return ptr->grade;
}


//element to string
char* smmObj_getTypeName(int type)
{
    if (type < 0 || type >= MAX_NODETYPE)
        return "unknown";
    return smmNodeName[type];
}

char* smmObj_getGradeName(int grade)
{
    if (grade < 0 || grade >= MAX_GRADE)
        return "unknown";
    return smmGradeName[grade];
}
