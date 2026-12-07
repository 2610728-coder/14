//
//  smm_object.h
//  SMMarble object
//
//  Created by Juyeop Kim on 2023/11/05.
//

#ifndef smm_object_h
#define smm_object_h

/* object type : 하나의 구조체로 노드, 음식카드, 축제카드, 수강 이력을 모두 표현 */
#define SMMOBJ_TYPE_NODE            0
#define SMMOBJ_TYPE_FOOD            1
#define SMMOBJ_TYPE_FEST            2
#define SMMOBJ_TYPE_GRADE           3

/* node type */
#define MAX_NODETYPE                7
#define SMMNODE_TYPE_LECTURE        0
#define SMMNODE_TYPE_RESTAURANT     1
#define SMMNODE_TYPE_LABORATORY     2
#define SMMNODE_TYPE_HOME           3
#define SMMNODE_TYPE_GOTOLAB        4
#define SMMNODE_TYPE_FOODCHANCE     5
#define SMMNODE_TYPE_FESTIVAL       6

/* grade */
#define MAX_GRADE                   9
#define SMMNODE_GRADE_APLUS         0
#define SMMNODE_GRADE_AZERO         1
#define SMMNODE_GRADE_AMINUS        2
#define SMMNODE_GRADE_BPLUS         3
#define SMMNODE_GRADE_BZERO         4
#define SMMNODE_GRADE_BMINUS        5
#define SMMNODE_GRADE_CPLUS         6
#define SMMNODE_GRADE_CZERO         7
#define SMMNODE_GRADE_CMINUS        8


//object generation
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, int grade);


//member retrieving
char* smmObj_getObjectName(void* obj);
int smmObj_getObjectObjType(void* obj);
int smmObj_getObjectType(void* obj);
int smmObj_getObjectCredit(void* obj);
int smmObj_getObjectEnergy(void* obj);
int smmObj_getObjectGrade(void* obj);


//element to string
char* smmObj_getTypeName(int type);
char* smmObj_getGradeName(int grade);


#endif /* smm_object_h */
