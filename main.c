#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NF 10
#define NC 12
void encerra(char msg[]) {
	printf("%s",msg);
	printf("\nPrograma encerrado sem sucesso...");
	/* O valor 1 indica encerramento por erro. */
	exit(1);
}

int inputInt(char prompt[]);

void limpaBuffer() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {
		// Limpa o que ficou no buffer do teclado
	}
}

int lerSimNao(char prompt[]) {
	int resp = inputInt(prompt);
	while (resp != 0 && resp != 1) {
		printf("Valor deve estar entre 0 e 1.\n");
		resp = inputInt(prompt);
	}
	return resp;
}
int contaTipo(char plateia[NF][NC], char tipo) {
	/*Conta quantas posições da matriz têm o valor informado*/
	int cont = 0;
	for (int i = 0; i < NF; i++) {
		for (int j = 0; j < NC; j++) {
			if (plateia[i][j] == tipo) {
				cont++;
			}
		}
	}
	return cont;
}

/* Grava uma plateia vazia no arquivo já aberto.
Não recebe a matriz porque escreve diretamente o caractere '-'. */
void iniPlateia(FILE *fp) {
	for(int i=0; i<NF; i++) {
		for(int j=0; j<NC; j++)
			fprintf(fp,"%c",'-');
		/* Separa as fileiras no arquivo. */
		fprintf(fp,"\n");
	}
}

/* Carrega a matriz com os dados do arquivo.
Se o arquivo não existir, cria uma plateia com todas as posições livres. */
void carregaPlateia(char nomeArq[], char plateia[][NC]) {
	int i,j;
	FILE *fp;
	/* Tenta abrir o arquivo existente para leitura. */
	if((fp=fopen(nomeArq,"r"))==NULL) {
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
	for(i=0; i<NF; i++) {
		for(j=0; j<NC; j++)
			fscanf(fp,"%c",&plateia[i][j]);
		/* Descarta a quebra de linha após as NC posições. */
		fgetc(fp);
	}
	fclose(fp);
}


void salvaPlateia(char nomeArq[], char plat[NF][NC]) {
	FILE *arq = fopen(nomeArq, "w");
	if(arq == NULL) {
		printf("Erro ao abrir arquivo.txt\n");
		return;
	}

	for(int i = 0; i < NF; i++) {
		for(int j = 0; j < NC; j++)
			fputc(plat[i][j], arq);
		fputc('\n', arq);
	}
	fclose(arq);
}

void mostraPlateia(char plat[NF][NC]) {
    int cont = 1;

    printf("\nPLATEIA\n");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < NF; i++) {
        for (int j = 0; j < NC; j++) {
            if (plat[i][j] == '-') {
                printf("%-4d", cont);
            } else {
                printf("    ");
            }
            cont++;
        }
        printf("\n");
    }

    printf("-----------------------------------------------\n");
    printf("FIM PLATEIA\n");
}

void mostraOcupacao(char plat[NF][NC]) {
	int qntMeia = 0;
	int qntInt = 0;
	printf("OCUPACAO\n");
	printf("\n--------------------------------------------------------------------------\n");

	for(int i=0; i < NF; i++) {
		for(int j=0; j < NC; j++) {
			if(plat[i][j] == 'm') qntMeia+=1;
			if(plat[i][j] == 'i') qntInt+=1;
			printf("%c ", plat[i][j]);
		}
		printf("\n");
	}

	printf("\n--------------------------------------------------------------------------\n");
	printf("Poltronas meias vendidas:....%d\n", qntMeia);
	printf("Poltronas inteiras vendidas:.%d\n", qntInt);
	printf("--------------------------------------------------------------------------\n");
	printf("FIM OCUPACAO\n");
}

void vendaIngresso(char nomeArq[],char plat[NF][NC]) {
	int poltrona, i, j;
	int outro;
	char tIngresso;

	/* Com a plateia lotada: avisa e volta ao menu.*/
	if (contaTipo(plat, '-') == 0) {
		printf("Nao ha poltronas disponiveis para venda.\n");
		return;
	}

	mostraPlateia(plat);

	printf("VENDA DE INGRESSOS\n");
	printf("\n--------------------------------------------------------------------------\n");
    
	outro = 1;
	while(outro == 1) {
		outro = 0;
		
	while(true) {
		printf("Digite o numero da poltrona <1..%d> (zero encerra): ", NF * NC);
		poltrona = inputInt("");

		if(poltrona == 0) {
			printf("\n--------------------------------------------------------------------------\n");
			printf("FIM VENDA DE INGRESSOS\n");
			return;
		}

		if(poltrona < 1 || poltrona > NF * NC) {
			printf("Poltrona invalida.\n");
			continue;
		}

		i = (poltrona - 1) / NC;
		j = (poltrona - 1) % NC;

		printf("\n%d\n", plat[i][j]);

		if(plat[i][j] != '-') {
			printf("Poltrona ocupada.\n");
		} else {
			break;
		}
	}

	printf("Digite se a entrada eh (m)eia ou (i)nteira: ");
	scanf(" %c", &tIngresso);
    limpaBuffer();
		if(tIngresso == 'M') {
			tIngresso = 'm';
		} else if(tIngresso == 'I') {
			tIngresso = 'i';
		}

	while(tIngresso != 'i' && tIngresso != 'm' ) {
		//Verificação para letras maíusculas OK
		printf("Tipo de entrada invalido. Digite se a entrada eh (m)eia ou (i)nteira: ");
		scanf(" %c", &tIngresso);
		limpaBuffer();
		if(tIngresso == 'M') {
			tIngresso = 'm';
		} else if(tIngresso == 'I') {
			tIngresso = 'i';
		}
		

	}

	plat[i][j] = tIngresso;
	salvaPlateia(nomeArq, plat);   // atualiza o arquivo

	switch(tIngresso) {
	case 'm':
		printf("Poltrona vendida: %d - meia", poltrona);
		break;
	case 'i':
		printf("Poltrona vendida: %d - inteira", poltrona);
	}
	printf("\n(Fileira %d, poltrona %d)\n", i + 1, j + 1);
	/*Depois da venda verifica a lotacao e pergunta se vende outro ingresso*/
	if (contaTipo(plat, '-') == 0) {
		printf("Nao ha poltronas disponiveis para venda.\n");
		return;
	} else {
		outro = lerSimNao("Deseja vender outro ingresso? (1-Sim / 0-Nao): ");
		if (outro == 1) {
			mostraPlateia(plat);
	}

	}
}
	printf("\n--------------------------------------------------------------------------\n");
	printf("FIM VENDA DE INGRESSOS\n");
}
int inputInt(char prompt[]) {
	char str[50];
	int i;

	printf("%s", prompt);
	while (1) {
		scanf("%49s", str);
		limpaBuffer();

		i = (str[0] == '-') ? 1 : 0;

		if (str[i] != '\0') {
			while (str[i] >= 48 && str[i] <= 57) {
				i++;
			}
			if (str[i] == '\0') {
				return atoi(str);
			}
		}

		printf("Nao e um inteiro! Digite um numero inteiro: ");
	}
}
void cancelaIngresso(char nomeArq[], char plat[NF][NC]) {
	int poltrona, i, j;
	int outro;
	char tipo;

	printf("CANCELAMENTO DE INGRESSOS\n");
	printf("--------------------------------------------------------------------------\n");
    
	outro = 1;
	while(outro == 1) {
		outro = 0;

	while (1) {
		poltrona = inputInt("Digite a poltrona a cancelar (zero encerra): ");

		if (poltrona == 0) {
			printf("--------------------------------------------------------------------------\n");
			printf("FIM CANCELAMENTO DE INGRESSOS\n");
			return;
		}

		if (poltrona < 1 || poltrona > NF * NC) {
			printf("Valor deve estar entre 0 e %d.\n", NF * NC);
			continue;
		}


		i = (poltrona - 1) / NC;
		j = (poltrona - 1) % NC;

		if (plat[i][j] == '-') {
			printf("Poltrona vazia. ");
		} else {
			break;
		}
	}

	tipo = plat[i][j];
	plat[i][j] = '-';
	salvaPlateia(nomeArq, plat);

	if (tipo == 'm' || tipo == 'M') {
		printf("Poltrona com venda cancelada: %d (meia).\n", poltrona);
	} else {
		printf("Poltrona com venda cancelada: %d (inteira).\n", poltrona);
	}
	outro = lerSimNao("Deseja cancelar outro ingresso? (1-Sim / 0-Nao):\n ");
	}
	printf("--------------------------------------------------------------------------\n");
	printf("FIM CANCELAMENTO DE INGRESSOS\n");
}

void menu_opcoes(char nomeArq[], char plateia[NF][NC]) {
	int opcao = -1;

	while (opcao != 0) {
		printf("\nMENU\n"
		       "0-Sair do programa\n"
		       "1-Mostrar plateia\n"
		       "2-Mostrar ocupacao\n"
		       "3-Vender ingresso\n"
		       "4-Cancelar ingresso\n");

		opcao = inputInt("Escolha uma opcao: ");

		switch (opcao) {
		case 0:
			printf("Programa encerrado com sucesso...\n");
			break;
		case 1:
			mostraPlateia(plateia);
			break;
		case 2:
			mostraOcupacao(plateia);
			break;
		case 3:
			vendaIngresso(nomeArq, plateia);
			break;
		case 4:
			cancelaIngresso(nomeArq, plateia);
			break;
		default:
			printf("Valor deve estar entre 0 e 4.\n");
		}
	}
}

int main() {
	char plateia[NF][NC];

	carregaPlateia("arquivo.txt", plateia);
	menu_opcoes("arquivo.txt", plateia);

	return 0;
}