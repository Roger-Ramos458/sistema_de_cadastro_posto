#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> 
#include "sistema.h"
#include "cJSON.h"

int cpf_eh_valido(const char *cpf) {
    if (strlen(cpf) != 11) {
        return 0; 
    }
    for (int i = 0; i < 11; i++) {
        if (!isdigit(cpf[i])) {
            return 0;
        }
    }
    return 1; 
}

//Leitura e gravação de arquivos, serve para salvar os pacientes e a lista de consultas, com suas respectivas informações.
cJSON* ler_lista_pacientes() {
    FILE *arquivo = fopen("data/pacientes.json", "r");
    if (arquivo == NULL) return NULL;
    static char buffer[65536];
    int i = 0, c;
    while ((c = fgetc(arquivo)) != EOF && i < sizeof(buffer) - 1) buffer[i++] = (char)c;
    buffer[i] = '\0'; fclose(arquivo);
    if (i == 0) return NULL;
    return cJSON_Parse(buffer);
}

void salvar_lista_pacientes(cJSON *raiz) {
    if (raiz == NULL) return;
    char *texto_json = cJSON_Print(raiz);
    if (texto_json == NULL) return;
    FILE *arquivo = fopen("data/pacientes.json", "w");
    if (arquivo != NULL) { fprintf(arquivo, "%s", texto_json); fclose(arquivo); }
    free(texto_json);
}

cJSON* ler_lista_consultas() {
    FILE *arquivo = fopen("data/consultas.json", "r");
    if (arquivo == NULL) return NULL;
    static char buffer[65536];
    int i = 0, c;
    while ((c = fgetc(arquivo)) != EOF && i < sizeof(buffer) - 1) buffer[i++] = (char)c;
    buffer[i] = '\0'; fclose(arquivo);
    if (i == 0) return NULL;
    return cJSON_Parse(buffer);
}

void salvar_lista_consultas(cJSON *raiz) {
    if (raiz == NULL) return;
    char *texto_json = cJSON_Print(raiz);
    if (texto_json == NULL) return;
    FILE *arquivo = fopen("data/consultas.json", "w");
    if (arquivo != NULL) { fprintf(arquivo, "%s", texto_json); fclose(arquivo); }
    free(texto_json);
}

// Sistema de várias filas independentes, para cada fila não afetar a outra.
void agendar_em_fila_especifica(const char *nome, const char *cpf, int fila_id) {
    cJSON *raiz_consultas = ler_lista_consultas();
    if (raiz_consultas == NULL) {
        raiz_consultas = cJSON_CreateArray();
    }

    int tamanho = cJSON_GetArraySize(raiz_consultas);
    for (int i = 0; i < tamanho; i++) {
        cJSON *el = cJSON_GetArrayItem(raiz_consultas, i);
        cJSON *c_cpf = cJSON_GetObjectItem(el, "cpf_paciente");
        cJSON *c_fila = cJSON_GetObjectItem(el, "fila_id");
        if (c_cpf && c_fila && strcmp(c_cpf->valuestring, cpf) == 0 && c_fila->valueint == fila_id) {
            printf("[AVISO] O paciente ja esta na fila desta especialidade!\n\n");
            cJSON_Delete(raiz_consultas);
            return;
        }
    }

    cJSON *consulta = cJSON_CreateObject();
    cJSON_AddStringToObject(consulta, "cpf_paciente", cpf);
    cJSON_AddStringToObject(consulta, "nome_paciente", nome);
    cJSON_AddNumberToObject(consulta, "fila_id", fila_id);

    if (fila_id == 1) cJSON_AddStringToObject(consulta, "medico", "Dr. Carlos (Cardiologista)");
    else if (fila_id == 2) cJSON_AddStringToObject(consulta, "medico", "Dra. Ana (Dermatologista)");
    else cJSON_AddStringToObject(consulta, "medico", "Dr. Marcos (Pediatra)");

    cJSON_AddItemToArray(raiz_consultas, consulta);
    salvar_lista_consultas(raiz_consultas);

    printf("[FILA] Encaminhado com sucesso para a Fila %d!\n\n", fila_id);
    cJSON_Delete(raiz_consultas);
}

//Funções do menu principal, onde será feito as escolhas das ações.
void cadastrar_paciente() {
    paciente p;
    char cpf_digitado[15];

    do {
        printf("Digite o CPF do paciente (apenas os 11 numeros): ");
        scanf("%s", cpf_digitado);
        if (!cpf_eh_valido(cpf_digitado)) {
            printf("[ERRO] CPF invalido! Digite exatamente 11 números, sem letras ou pontos.\n\n");
        }
    } while (!cpf_eh_valido(cpf_digitado));

    cJSON *raiz_pacientes = ler_lista_pacientes();
    if (raiz_pacientes == NULL) raiz_pacientes = cJSON_CreateArray();

    int achou_cadastro = 0;
    int tam_p = cJSON_GetArraySize(raiz_pacientes);
    char nome_existente[100] = "";

    for (int i = 0; i < tam_p; i++) {
        cJSON *el = cJSON_GetArrayItem(raiz_pacientes, i);
        cJSON *c_cpf = cJSON_GetObjectItem(el, "cpf");
        if (c_cpf && strcmp(c_cpf->valuestring, cpf_digitado) == 0) {
            achou_cadastro = 1;
            strcpy(nome_existente, cJSON_GetObjectItem(el, "nome")->valuestring);
            break;
        }
    }

    if (achou_cadastro) {
        printf("[INFO] Paciente ja cadastrado como: %s. Redirecionando para triagem...\n", nome_existente);
        strcpy(p.nome, nome_existente);
        strcpy(p.cpf, cpf_digitado);
    } else {
        printf("Paciente novo! Digite o nome do paciente: ");
        scanf(" %[^\n]", p.nome); 
        strcpy(p.cpf, cpf_digitado);

        cJSON *novo = cJSON_CreateObject();
        cJSON_AddStringToObject(novo, "nome", p.nome);
        cJSON_AddStringToObject(novo, "cpf", p.cpf);
        cJSON_AddItemToArray(raiz_pacientes, novo);
        salvar_lista_pacientes(raiz_pacientes);
        printf("[CADASTRO] Nova ficha criada no hospital com sucesso!\n");
    }
    cJSON_Delete(raiz_pacientes);

    int continuar = 1;
    do {
        int opcao_fila = 0;
        printf("\nSelecione uma especialidade para enviar %s:\n", p.nome);
        printf(" 1 - Cardiologia\n");
        printf(" 2 - Dermatologia\n");
        printf(" 3 - Pediatria\n");
        printf(" 0 - Voltar ao menu principal\n");
        printf("Escolha: ");
        scanf("%d", &opcao_fila);

        if (opcao_fila >= 1 && opcao_fila <= 3) {
            agendar_em_fila_especifica(p.nome, p.cpf, opcao_fila);
        } else if (opcao_fila == 0) {
            continuar = 0;
        } else {
            printf("[ERRO] Opcao Invalida.\n");
        }
    } while (continuar);
}

void agenda_de_consulta() {
    char cpf_busca[15]; 
    do {
        printf("Digite o CPF do paciente para buscar localizacao: "); 
        scanf("%s", cpf_busca);
        if (!cpf_eh_valido(cpf_busca)) {
            printf("[ERRO] CPF invalido! Digite apenas os 11 numeros.\n\n");
        }
    } while (!cpf_eh_valido(cpf_busca));

    cJSON *raiz_p = ler_lista_pacientes();
    char nome_paciente[100] = "";
    if (raiz_p) {
        int tam_p = cJSON_GetArraySize(raiz_p);
        for(int i=0; i<tam_p; i++) {
            cJSON *el = cJSON_GetArrayItem(raiz_p, i);
            cJSON *c_cpf = cJSON_GetObjectItem(el, "cpf");
            if(c_cpf && strcmp(c_cpf->valuestring, cpf_busca) == 0) {
                strcpy(nome_paciente, cJSON_GetObjectItem(el, "nome")->valuestring);
                break;
            }
        }
        cJSON_Delete(raiz_p);
    }

    if (strlen(nome_paciente) == 0) {
        printf("[AVISO] Paciente nao cadastrado no hospital.\n\n");
        return;
    }

    cJSON *raiz_c = ler_lista_consultas();
    printf("====================================================\n");
    printf(" MONITORAMENTO DE FILAS: %s\n", nome_paciente);
    printf("====================================================\n");
    
    int em_fila = 0;
    int pos_fila1 = 0, pos_fila2 = 0, pos_fila3 = 0;

    if (raiz_c) {
        int tam_c = cJSON_GetArraySize(raiz_c);
        for (int i = 0; i < tam_c; i++) {
            cJSON *el = cJSON_GetArrayItem(raiz_c, i);
            cJSON *c_cpf = cJSON_GetObjectItem(el, "cpf_paciente");
            cJSON *c_fila = cJSON_GetObjectItem(el, "fila_id");

            if (c_fila->valueint == 1) pos_fila1++;
            if (c_fila->valueint == 2) pos_fila2++;
            if (c_fila->valueint == 3) pos_fila3++;

            if (c_cpf && strcmp(c_cpf->valuestring, cpf_busca) == 0) {
                em_fila = 1;
                if (c_fila->valueint == 1) printf(" -> %dº Lugar na Cardiologia (Dr. Carlos)\n", pos_fila1);
                if (c_fila->valueint == 2) printf(" -> %dº Lugar na Dermatologia (Dra. Ana)\n", pos_fila2);
                if (c_fila->valueint == 3) printf(" -> %dº Lugar na Pediatria (Dr. Marcos)\n", pos_fila3);
            }
        }
        cJSON_Delete(raiz_c);
    }

    if (!em_fila) printf(" O paciente nao esta aguardando nenhuma consulta no momento.\n");
    printf("====================================================\n\n");
}

void mostrar_fila_de_espera() {
    cJSON *raiz = ler_lista_consultas();
    
    printf("=================================================================\n");
    printf("             FILAS DE ESPERA ATUAIS                 \n");
    printf("=================================================================\n");

    for (int f = 1; f <= 3; f++) {
        if (f == 1) printf("\n[ FILA DE CARDIOLOGIA ]\n");
        else if (f == 2) printf("\n[ FILA DE DERMATOLOGIA ]\n");
        else printf("\n[ FILA DE PEDIATRIA ]\n");

        int lugar = 1;
        if (raiz) {
            int tam = cJSON_GetArraySize(raiz);
            for (int i = 0; i < tam; i++) {
                cJSON *el = cJSON_GetArrayItem(raiz, i);
                cJSON *c_fila = cJSON_GetObjectItem(el, "fila_id");
                if (c_fila && c_fila->valueint == f) {
                    printf("  %dº - Paciente: %-20s | CPF: %s\n", lugar++, cJSON_GetObjectItem(el, "nome_paciente")->valuestring, cJSON_GetObjectItem(el, "cpf_paciente")->valuestring);
                }
            }
        }
        if (lugar == 1) printf("  (Nenhum paciente nesta fila)\n");
    }
    printf("=================================================================\n\n");
    if (raiz) cJSON_Delete(raiz);
}

void dar_alta_paciente() {
    char cpf_busca[15];
    do {
        printf("Digite o CPF do paciente para dar alta: ");
        scanf("%s", cpf_busca);
        if (!cpf_eh_valido(cpf_busca)) {
            printf("[ERRO] CPF invalido! Digite apenas os 11 numeros.\n\n");
        }
    } while (!cpf_eh_valido(cpf_busca));

    cJSON *raiz_c = ler_lista_consultas();
    if (!raiz_c) {
        printf("[AVISO] Nao ha consultas agendadas no sistema.\n\n");
        return;
    }

    int fila_escolhida = 0;
    printf("De qual fila deseja remover o paciente?\n");
    printf(" 1 - Cardiologia\n");
    printf(" 2 - Dermatologia\n");
    printf(" 3 - Pediatria\n");
    printf(" 4 - Dar ALTA TOTAL (Remover de todas as filas)\n");
    printf("Escolha: ");
    scanf("%d", &fila_escolhida);

    int tam_c = cJSON_GetArraySize(raiz_c);
    cJSON *nova_fila = cJSON_CreateArray();
    int removeu = 0;

    for (int i = 0; i < tam_c; i++) {
        cJSON *el = cJSON_GetArrayItem(raiz_c, i);
        cJSON *c_cpf = cJSON_GetObjectItem(el, "cpf_paciente");
        cJSON *c_fila = cJSON_GetObjectItem(el, "fila_id");

        int deve_remover = 0;
        if (c_cpf && strcmp(c_cpf->valuestring, cpf_busca) == 0) {
            if (fila_escolhida == 4 || (c_fila && c_fila->valueint == fila_escolhida)) {
                deve_remover = 1;
            }
        }

        if (deve_remover) {
            removeu = 1;
        } else {
            cJSON *copia = cJSON_CreateObject();
            cJSON_AddStringToObject(copia, "cpf_paciente", cJSON_GetObjectItem(el, "cpf_paciente")->valuestring);
            cJSON_AddStringToObject(copia, "nome_paciente", cJSON_GetObjectItem(el, "nome_paciente")->valuestring);
            cJSON_AddNumberToObject(copia, "fila_id", cJSON_GetObjectItem(el, "fila_id")->valueint);
            cJSON_AddStringToObject(copia, "medico", cJSON_GetObjectItem(el, "medico")->valuestring);
            cJSON_AddItemToArray(nova_fila, copia);
        }
    }
    salvar_lista_consultas(nova_fila);
    cJSON_Delete(raiz_c); 
    cJSON_Delete(nova_fila);

    if (removeu) {
        printf("[ALTA] Processamento concluido com sucesso!\n\n");
    } else {
        printf("[AVISO] Paciente nao foi localizado na fila selecionada.\n\n");
    }
}