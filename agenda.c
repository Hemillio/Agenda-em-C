#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_CONTATOS 100

typedef struct {
    char nome[128];
    char telefone[32];

} Contato;
Contato agenda[MAX_CONTATOS];
int num_contatos = 0;

void novo_contato() {
    if (num_contatos < MAX_CONTATOS) {
        printf("Digite o nome do contato: ");
        scanf("%127[^\n]", agenda[num_contatos].nome);
        getchar();
        printf("Digite o telefone do contato ((ddd)XXXXX-XXXX): ");
        scanf("%127[^\n]", agenda[num_contatos].telefone);
        getchar();
        num_contatos++;
    } else {
        printf("Agenda cheia!\n");
    }
}

void exibir_contatos() {
    printf("Contatos na agenda: \n");
    for (int i = 0; i < num_contatos; i++) {
        printf("Nome: %s, Telefone: %s\n", agenda[i].nome, agenda[i].telefone);
    }
}

void ordenar_contatos() {
    for (int i = 0; i < num_contatos - 1; i++) {
        for (int j = 0; j < num_contatos - i - 1; j++) {
            if (strcmp(agenda[j].nome, agenda[j + 1].nome) > 0) {
                Contato temp = agenda[j];
                agenda[j] = agenda[j + 1];
                agenda[j + 1] = temp;
            }
        }
    }
}

void salvar_para_arquivo() {
    FILE *file = fopen("C:\\Users\\hemil\\OneDrive\\Documentos\\uft\\agenda.txt", "w");
    if (file) {
        for (int i = 0; i < num_contatos; i++) {
            fprintf(file, "%s,%s\n", agenda[i].nome, agenda[i].telefone);
        }
        fclose(file);
        printf("Contatos salvos com sucesso!\n");
    } else {
        printf("Erro ao abrir o arquivo para escrita!\n");
    }
}

void abrir_do_arquivo() {
    FILE *file = fopen("agenda.txt", "r");
    if (file) {
        num_contatos = 0;
        while (fscanf(file, "%127[^,],%127[^\n]\n", agenda[num_contatos].nome, agenda[num_contatos].telefone) == 2) {
            num_contatos++;
            if (num_contatos >= MAX_CONTATOS) {
                printf("Limite de contatos atingido ao ler do arquivo!\n");
                break;
            }
        }
        fclose(file);
        ordenar_contatos();
        printf("Contatos carregados e ordenados com sucesso!\n");
    } else {
        printf("Erro ao abrir o arquivo para leitura!\n");
    }
}

int main() {
    int opcao = 0;
    while (opcao != 5) {
        printf("Menu:\n");
        printf("1- Novo contato\n");
        printf("2- Exibir contatos\n");
        printf("3- Salvar para arquivo\n");
        printf("4- Abrir do arquivo\n");
        printf("5- Sair\n");
        printf("Qual sua opcao?\n");
        scanf("%d", &opcao);
        getchar();
        switch (opcao) {
            case 1:
                novo_contato();
                break;
            case 2:
                exibir_contatos();
                break;
            case 3:
                salvar_para_arquivo();
                break;
            case 4:
                abrir_do_arquivo();
                break;
            case 5:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n");
        }
    }
    return 0;
}