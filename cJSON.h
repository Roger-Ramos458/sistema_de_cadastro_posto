#ifndef cJSON__h
#define cJSON__h

#define cJSON_False 0
#define cJSON_True 1
#define cJSON_NULL 2
#define cJSON_Number 3
#define cJSON_String 4
#define cJSON_Array 5
#define cJSON_Object 6

typedef struct cJSON {
    struct cJSON *next;
    struct cJSON *prev;
    struct cJSON *child;
    int type;
    char *valuestring;
    int valueint;
    double valuedouble;
    char *string;
} cJSON;

// Funções de gerenciamento de memoria e parsing
cJSON *cJSON_Parse(const char *value);
char  *cJSON_Print(cJSON *item);
void   cJSON_Delete(cJSON *c);

// Funções de criação de nos
cJSON *cJSON_CreateArray(void);
cJSON *cJSON_CreateObject(void);
cJSON *cJSON_CreateString(const char *string);
cJSON *cJSON_CreateNumber(double num);

// Funções de insenção e busca em Arrays/Objetos
int    cJSON_GetArraySize(cJSON *array);
cJSON *cJSON_GetArrayItem(cJSON *array, int item);
cJSON *cJSON_GetObjectItem(cJSON *object, const char *string);
void   cJSON_AddItemToArray(cJSON *array, cJSON *item);
void   cJSON_AddItemToObject(cJSON *object, const char *string, cJSON *item);

// Macros uteis e compativeis
#define cJSON_AddStringToObject(object, name, s) cJSON_AddItemToObject(object, name, cJSON_CreateString(s))
#define cJSON_AddNumberToObject(object, name, n) cJSON_AddItemToObject(object, name, cJSON_CreateNumber(n))

#endif