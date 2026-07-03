#ifndef SISTEMA_H
#define SISTEMA_H

#include "cJSON.h"

// Estrutura do Paciente
typedef struct {
    char nome[100];
    char cpf[15];
} paciente;

// Funcoes Principais do Menu
void cadastrar_paciente();
void agenda_de_consulta();
void mostrar_fila_de_espera();
void dar_alta_paciente();

// Funções de Arquivos JSON
cJSON* ler_lista_pacientes();
void salvar_lista_pacientes(cJSON *raiz);
cJSON* ler_lista_consultas();
void salvar_lista_consultas(cJSON *raiz);
void agendar_em_fila_especifica(const char *nome, const char *cpf, int fila_id);

#endif