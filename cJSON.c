#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"


static cJSON *cJSON_New_Item(void) {
    cJSON* node = (cJSON*)malloc(sizeof(cJSON));
    if (node) memset(node, 0, sizeof(cJSON));
    return node;
}

void cJSON_Delete(cJSON *c) {
    cJSON *next;
    while (c) {
        next = c->next;
        if (!(c->type & 256) && c->child) cJSON_Delete(c->child);
        if (!(c->type & 256) && c->valuestring) free(c->valuestring);
        if (c->string) free(c->string);
        free(c);
        c = next;
    }
}

cJSON *cJSON_CreateArray(void)  { cJSON *item = cJSON_New_Item(); if(item) item->type = cJSON_Array; return item; }
cJSON *cJSON_CreateObject(void) { cJSON *item = cJSON_New_Item(); if(item) item->type = cJSON_Object; return item; }
cJSON *cJSON_CreateString(const char *string) { cJSON *item = cJSON_New_Item(); if(item) { item->type = cJSON_String; item->valuestring = strdup(string); } return item; }
cJSON *cJSON_CreateNumber(double num) { cJSON *item = cJSON_New_Item(); if(item) { item->type = cJSON_Number; item->valuedouble = num; item->valueint = (int)num; } return item; }

int cJSON_GetArraySize(cJSON *array) {
    cJSON *c = array ? array->child : NULL;
    int i = 0;
    while(c) i++, c = c->next;
    return i;
}

cJSON *cJSON_GetArrayItem(cJSON *array, int item) {
    cJSON *c = array ? array->child : NULL;
    while (c && item > 0) item--, c = c->next;
    return c;
}

cJSON *cJSON_GetObjectItem(cJSON *object, const char *string) {
    cJSON *c = object ? object->child : NULL;
    while (c && strcasecmp(c->string, string)) c = c->next;
    return c;
}

void cJSON_AddItemToArray(cJSON *array, cJSON *item) {
    cJSON *c = array->child;
    if (!item) return;
    if (!c) { array->child = item; }
    else { while (c->next) c = c->next; c->next = item; item->prev = c; }
}

void cJSON_AddItemToObject(cJSON *object, const char *string, cJSON *item) {
    if (!item) return;
    if (item->string) free(item->string);
    item->string = strdup(string);
    cJSON_AddItemToArray(object, item);
}

char *cJSON_Print(cJSON *item) {
    char *out = (char*)malloc(16384);
    if (!out) return NULL;
    out[0] = '\0';

    if (item->type == cJSON_Array) {
        strcat(out, "[\n");
        cJSON *c = item->child;
        while(c) {
            char *sub = cJSON_Print(c);
            strcat(out, "  ");
            strcat(out, sub);
            free(sub);
            c = c->next;
            if(c) strcat(out, ",\n");
        }
        strcat(out, "\n]");
    } 
    else if (item->type == cJSON_Object) {
        strcat(out, "{\n");
        cJSON *c = item->child;
        while(c) {
            strcat(out, "    \"");
            strcat(out, c->string);
            strcat(out, "\": ");
            char *sub = cJSON_Print(c);
            strcat(out, sub);
            free(sub);
            c = c->next;
            if(c) strcat(out, ",\n");
        }
        strcat(out, "\n  }");
    } 
    else if (item->type == cJSON_String) {
        sprintf(out, "\"%s\"", item->valuestring);
    } 
    else if (item->type == cJSON_Number) {
        sprintf(out, "%d", item->valueint);
    }
    return out;
}

// Parser simples para ler arquivos JSON estruturados do trabalho
cJSON *cJSON_Parse(const char *value) {
    if (!value || value[0] == '\0') return NULL;
    
    // Procura se é um Array ou Objeto simples
    while(*value == ' ' || *value == '\n' || *value == '\r') value++;
    
    cJSON *root = NULL;
    if (*value == '[') {
        root = cJSON_CreateArray();
        value++;
        while (*value && *value != ']') {
            if (*value == '{') {
                cJSON *obj = cJSON_CreateObject();
                value++;
                while (*value && *value != '}') {
                    if (*value == '"') {
                        value++;
                        char chave[50]; int k=0;
                        while(*value && *value != '"') chave[k++] = *value++;
                        chave[k] = '\0'; value++;
                        while(*value == ' ' || *value == ':' || *value == '\n') value++;
                        
                        if (*value == '"') {
                            value++;
                            char val[100]; int v=0;
                            while(*value && *value != '"') val[v++] = *value++;
                            val[v] = '\0'; value++;
                            cJSON_AddStringToObject(obj, chave, val);
                        } else if (*value >= '0' && *value <= '9') {
                            int num = 0;
                            while(*value >= '0' && *value <= '9') { num = num * 10 + (*value - '0'); value++; }
                            cJSON_AddNumberToObject(obj, chave, num);
                        }
                    }
                    value++;
                }
                cJSON_AddItemToArray(root, obj);
            }
            value++;
        }
    }
    return root;
}