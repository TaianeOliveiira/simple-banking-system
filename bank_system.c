#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Usuario {
    char nome[50];
    char senha[20];
    float saldo;
};

struct Usuario usuario;
int logado = 0;

void cadastrar() {
    FILE *f = fopen("usuario.txt", "w");

    printf("\nCriar usuario\n");
    printf("Nome: ");
    scanf("%s", usuario.nome);

    printf("Senha: ");
    scanf("%s", usuario.senha);

    usuario.saldo = 0;

    fwrite(&usuario, sizeof(struct Usuario), 1, f);
    fclose(f);

    printf("\nUsuario cadastrado!\n");
}

void login() {
    FILE *f = fopen("usuario.txt", "r");

    char nome[50], senha[20];

    printf("\nLogin\n");
    printf("Nome: ");
    scanf("%s", nome);

    printf("Senha: ");
    scanf("%s", senha);

    fread(&usuario, sizeof(struct Usuario), 1, f);
    fclose(f);

    if (strcmp(nome, usuario.nome) == 0 && strcmp(senha, usuario.senha) == 0) {
        logado = 1;
        printf("\nLogin realizado!\n");
    } else {
        printf("\nDados incorretos!\n");
    }
}

void salvar() {
    FILE *f = fopen("usuario.txt", "w");
    fwrite(&usuario, sizeof(struct Usuario), 1, f);
    fclose(f);
}

void deposito() {
    float valor;

    printf("\nValor para depositar: ");
    scanf("%f", &valor);

    usuario.saldo += valor;

    FILE *h = fopen("historico.txt", "a");
    fprintf(h, "Deposito: %.2f\n", valor);
    fclose(h);

    salvar();

    printf("\nDeposito realizado!\n");
}

void saque() {
    float valor;

    printf("\nValor para sacar: ");
    scanf("%f", &valor);

    if (valor > usuario.saldo) {
        printf("\nSaldo insuficiente!\n");
        return;
    }

    usuario.saldo -= valor;

    FILE *h = fopen("historico.txt", "a");
    fprintf(h, "Saque: %.2f\n", valor);
    fclose(h);

    salvar();

    printf("\nSaque realizado!\n");
}

void verSaldo() {
    printf("\nSaldo atual: R$ %.2f\n", usuario.saldo);
}

void historico() {
    FILE *h = fopen("historico.txt", "r");
    char linha[100];

    printf("\n--- Historico ---\n");

    while (fgets(linha, sizeof(linha), h)) {
        printf("%s", linha);
    }

    fclose(h);
}

int main() {
    int opcao;

    do {
        printf("\n=== BANCO ===\n");
        printf("1 - Cadastrar\n");
        printf("2 - Login\n");
        printf("3 - Depositar\n");
        printf("4 - Sacar\n");
        printf("5 - Ver saldo\n");
        printf("6 - Historico\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1: cadastrar(); break;
            case 2: login(); break;
            case 3:
                if(logado) deposito();
                else printf("Faca login primeiro!\n");
                break;
            case 4:
                if(logado) saque();
                else printf("Faca login primeiro!\n");
                break;
            case 5:
                if(logado) verSaldo();
                else printf("Faca login primeiro!\n");
                break;
            case 6:
                if(logado) historico();
                else printf("Faca login primeiro!\n");
                break;
        }

    } while(opcao != 0);

    return 0;
}