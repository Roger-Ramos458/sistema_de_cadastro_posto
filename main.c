#include <stdio.h>
#include <stdlib.h>
#include "sistema.h"

int main() {
    int opcao;

    do {
        printf("===========================================\n");
        printf("       SISTEMA GERAL DE POSTO DE SAUDE     \n");
        printf("===========================================\n");
        printf(" 1. Cadastrar Paciente\n");
        printf(" 2. Procurar Paciente Cadastrado\n");
        printf(" 3. Visualizar Fila de Espera Atual\n");
        printf(" 4. Remover Paciente\n");
        printf(" 5. Sair do Sistema\n");
        printf("===========================================\n");
        printf("Escolha uma opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            printf("\n[ERRO] Digite um numero valido!\n\n");
            while (getchar() != '\n');
            opcao = 0;
            continue;
        }
        printf("\n");

        switch (opcao) {
            case 1:
                cadastrar_paciente();
                break;
            case 2:
                agenda_de_consulta();
                break;
            case 3:
                mostrar_fila_de_espera();
                break;
            case 4:
                dar_alta_paciente();
                break;
            case 5:
                printf("Encerrando o sistema... Ate logo!\n");
                break;
            default:
                printf("[ERRO] Opcao invalida! Tente novamente.\n\n");
        }
    } while (opcao != 5);

    return 0;
}