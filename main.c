#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NF 10
#define NC 12
void encerra(char msg[]){
    printf("%s",msg);
    printf("\nPrograma encerrado sem sucesso...");
    /* O valor 1 indica encerramento por erro. */
    exit(1);
}

/* Grava uma plateia vazia no arquivo já aberto.
Não recebe a matriz porque escreve diretamente o caractere '-'. */
void iniPlateia(FILE *fp){
    for(int i=0;i<NF;i++){
        for(int j=0;j<NC;j++)
        fprintf(fp,"%c",'-');
    /* Separa as fileiras no arquivo. */
    fprintf(fp,"\n");
}
}

/* Carrega a matriz com os dados do arquivo.
Se o arquivo não existir, cria uma plateia com todas as posições livres. */
void carregaPlateia(char nomeArq[], char plateia[][NC]){
    int i,j;
    FILE *fp;
    /* Tenta abrir o arquivo existente para leitura. */
    if((fp=fopen(nomeArq,"r"))==NULL){
        /* Cria o arquivo quando a abertura para leitura falha. */
        if((fp=fopen(nomeArq,"w+"))==NULL)
        encerra("Falha na criacao do arquivo de plateia!");
        /* Grava NF linhas com NC poltronas livres em cada linha. */
        iniPlateia(fp);
        /* Fecha o arquivo antes de reabri-lo para leitura. */
        fclose(fp);
    if((fp=fopen(nomeArq,"r"))==NULL)
    encerra("Falha na abertura do arquivo de plateia!");
printf("Primeiro acesso ao programa: arquivo de plateia criado");
}
/* Cada caractere do arquivo corresponde a uma posição da matriz. */
for(i=0;i<NF;i++){
    for(j=0;j<NC;j++)
    fscanf(fp,"%c",&plateia[i][j]);
/* Descarta a quebra de linha após as NC posições. */
fgetc(fp);
}
fclose(fp);
}


void salvaPlateia(char nomeArq[], char plat[NF][NC]){
    FILE *arq = fopen(nomeArq, "w");
    if(arq == NULL){
        printf("Erro ao abrir arquivo.txt\n");
        return;
    }

    for(int i = 0; i < NF; i++){
        for(int j = 0; j < NC; j++)
            fputc(plat[i][j], arq);
        fputc('\n', arq);
    }
    fclose(arq);
}

void mostraPlateia(char plat[NF][NC]){
    int cont = 1;
    
    printf("PLATEIA\n");
    printf("--------------------------------------------------------------------------\n");
    
    for(int i=0; i < NF; i++){
        for(int j=0; j < NC; j++){
            if(plat[i][j] != 'i' && plat[i][j] != 'm'){
                printf("%u ", cont);
            }
            else{
                printf(" ");
            }
            cont += 1;
        }
    }
    
    printf("\n--------------------------------------------------------------------------\n");
    printf("FIM PLATEIA\n");
}

void mostraOcupacao(char plat[NF][NC]){
    int qntMeia = 0;
    int qntInt = 0;
    printf("OCUPACAO\n");
    printf("\n--------------------------------------------------------------------------\n");
    
    for(int i=0; i < NF; i++){
        for(int j=0; j < NC; j++){
            if(plat[i][j] == 'm') qntMeia+=1;
            if(plat[i][j] == 'i') qntInt+=1;
            printf("%c ", plat[i][j]);
        }
    }
    
    printf("\n--------------------------------------------------------------------------\n");
    printf("Poltronas meias vendidas:....%d\n", qntMeia);
    printf("Poltronas inteiras vendidas:.%d\n", qntInt);
    printf("--------------------------------------------------------------------------\n");
    printf("FIM OCUPACAO\n");
}

void vendaIngresso(char nomeArq[],char plat[NF][NC]){
    int poltrona, i, j;
    char tIngresso;

    printf("VENDA DE INGRESSOS\n");
    printf("\n--------------------------------------------------------------------------\n");

    while(true){
        printf("Digite o numero da poltrona <1..%d> (zero encerra): ", NF * NC);
        scanf("%d", &poltrona);

        if(poltrona == 0){
            printf("\n--------------------------------------------------------------------------\n");
            printf("FIM VENDA DE INGRESSOS\n");
            return;
        }

        if(poltrona < 1 || poltrona > NF * NC){
            printf("Poltrona invalida.\n");
            continue;
        }

        i = (poltrona - 1) / NC;
        j = (poltrona - 1) % NC;
        
        printf("\n%d\n", plat[i][j]);

        if(plat[i][j] != '-'){
            printf("Poltrona ocupada.\n");
        } else {
            break;
        }
    }

    printf("Digite se a entrada eh (m)eia ou (i)nteira: ");
    scanf(" %c", &tIngresso);
        

    while(tIngresso != 'i' && tIngresso != 'm' ){
        //Adicionar verificação para letras maíusculas
        printf("Tipo de entrada invalido. Digite se a entrada eh (m)eia ou (i)nteira: ");
        scanf(" %c", &tIngresso);
        
    }

    plat[i][j] = tIngresso;
    salvaPlateia(nomeArq, plat);   // atualiza o arquivo
    
    switch(tIngresso){
        case 'm': 
            printf("Poltrona vendida: %d - meia", poltrona);
        case 'i':
            printf("Poltrona vendida: %d - inteira", poltrona);
    }
    printf("\n--------------------------------------------------------------------------\n");
    printf("FIM VENDA DE INGRESSOS\n");
}

int main(){
    char plateia[NF][NC];
    int numPoltrona;

    carregaPlateia("arquivo.txt", plateia);
    // mostraPlateia(plateia);
    //mostraOcupacao(plateia);
    vendaIngresso("arquivo.txt",plateia);
}