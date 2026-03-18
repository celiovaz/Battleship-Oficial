#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define maq 0  //Definindo as constantes
#define jog 1

#define SUB 'S'
#define HIDRO 'H'
#define PORTA 'P'

#define AGUA '-'
#define USERCAMPO '0'


typedef struct ranking  // Estrutura typedef permite que determinado tipo possa ser denominado
						// de forma diferente de acordo com a necessidade do programa
{
    int Njogadas;		// Variavel do tipo inteiro
    char nome[101];		// Variavel do tipo caractere
    
} RANKING;


void inic_campo(int campo[][10][2]) // Defini matriz inicial do campo do jogo
{
     int x,y,z;
     
     for(x=0; x<10; x++)				// Eixo horizontal, abscissa
       for(y=0; y<10; y++)				// Eixo vertical, ordenada
         for(z=0; z<1; z++)				// Sentido de rotação do navio
           campo[x][y][z] = AGUA;
}

void inic_campo_jog(int campo[][10][2])	// Definindo campo do jogador
{
     int x,y,z;
     
     for(x=0; x<10; x++)
       for(y=0; y<10; y++)
         for(z=1; z<2; z++)
           campo[x][y][z] = USERCAMPO;
}
               

void inic_random()
{
     long ultime;				// Variavel do tipo long
     //time(&ultime);
	 //std::time_t temp = ultime;				// Retorna hora, tempo
     srand((unsigned) ultime);	// Define a "semente" da função rand
}								// É chamada antes da função rand para que a sequencia
								// de numeros devolvida por rand não seja sempre a mesma

int JOGAR(int campo[][10][2])   // Carrega campo do jogador
{
    int contL,contC,valorHIDRO=3,valorPORTA=4,valorSUB=2;
    int jogadaX,jogadaY, gameover=1, Njogadas=0;
    
    
  while(gameover ==1)
   {  
      do
        {
          system("cls");
          printf("\t   ");
          for(contC=0; contC<10; contC++)  //Mostra coluna de 0 ate 9
            printf("%d", contC);
          putchar('\n');
    
          for(contL=0; contL<10; contL++)  // Mostra linha de 0 ate 9
            {
              printf("\t%d- ", contL);
              for(contC=0; contC<10; contC++)
                printf("%c", (char)campo[contL][contC][jog]);
              putchar('\n');
            }
    
          puts("Entre com a linha desejada");
          scanf("%d",&jogadaX);
          puts("Entre com a coluna desejada");
          scanf("%d",&jogadaY);
        } 
      while(jogadaX <0 || jogadaX >9 || jogadaY <0 || jogadaY >9);
    		// Enquanto as jogadas x e y forem < 0 ou > 9
    		// incrementa a jogada ate o valor no campo do jogador = campo maq
    Njogadas++;
    campo[jogadaX][jogadaY][jog] = campo[jogadaX][jogadaY][maq];
    
    if(campo[jogadaX][jogadaY][jog] != AGUA)
      {
        if(campo[jogadaX][jogadaY][jog] == HIDRO)  // Se a linha e coluna igual H, acertou
          {
            puts("Voce acertou um hidroaviao");
            valorHIDRO--;
            system("pause");
          }
        else
          if(campo[jogadaX][jogadaY][jog] == SUB)  // Se a linha e coluna igual S, acertou
            {
              puts("Voce acertou um submarino");
              valorSUB--;
              system("pause");
            }
          else
            if(campo[jogadaX][jogadaY][jog] == PORTA)  // Se a linha e coluna igual P, acertou
              {
                puts("Voce acertou um porta-avioes");                
                valorPORTA--;
                system("pause");
              }
        
        if(valorHIDRO==0 && valorPORTA==0 && valorSUB==0)   // Se encontrar todos os navios acaba o jogo
          {													// Quando a logica for 0 (0 0 0) finaliza
            puts("FIM DE JOGO");
            system("pause");
            gameover=0;
          }
      }
    }
   
   return Njogadas;
   
}


void gravaRANKING(int Njogadas)     //Salvando os pontos
{
     FILE *arq;						// Ponteiro do arquivo
     RANKING R;						// Variavel do ranking
     
     arq = fopen("Ranking.dat","ab");   // Abrir arquivo ranking.dat, "ab" 
      									// Acrescenta dados a um arq binario existente
	   if(arq==NULL)					// Se o valor do ponteiro for igual a nulo
         {
           printf("Erro ao abrir arquivo\n");
           system("pause");
           return;
         }
     
     system("cls");						// Limpa tela
     puts("\tDigite seu nome : ");
     fflush(stdin);						// Limpa buffer associado ao teclado
     gets(R.nome);
     
     R.Njogadas = Njogadas;
     
     fwrite(&R,sizeof(R),1,arq);  	// Abertura do arquivo para escrita   
     fclose(arq);
     
}


void leRANKING()			// Acessar a pontuação
{
     FILE *arq;
     RANKING R;
     int pos=1;
     
     arq = fopen("Ranking.dat","rb"); // Abre o arquivo binario Ranking.dat","rb para leitura
       if(arq==NULL)
         {
           printf("Nenhum recorde registrado\n");
           system("pause");
           return;
         }
         
     system("cls");
     
     puts("*****************************************");
     
     printf("POS  NOME\tJOGADAS\n");
     fread(&R,sizeof(R),1,arq);		// Lê um bloco de dados
     while(!feof(arq))				// Enquanto não encontrar o fim do arquivo não retorna verdadeiro
      								// feof retorna verdadeiro quando encontra o fim do arquivo
	   {
	   	puts("*****************************************");							
         printf("%d  - %s %d\n",pos, R.nome, R.Njogadas);
        puts("*****************************************");
        		// Mostra o que tem guardado pos, nome, jogadas do ranking
         pos++;
         fread(&R,sizeof(R),1,arq); // sizeof(tipo) retorna o tamanho em bytes ocupado
       }							// em memoria pelo tipo de dado passado como parametro
     putchar('\n');
     system("pause");
     fclose(arq);
}

void CREDITOS()
{
         system("cls");
         system("color F0");
         puts("***************************************************");
         puts("*                                                 *");
         puts("*               ** BATALHA NAVAL **               *");
         puts("*                                                 *");
         puts("* ----------------------------------------------- *");
         puts("*                                                 *");
         puts("*  FATEC - FACULDADE DE TECNOLOGIA DE AMERICANA   *");
         puts("* Tecnologia e Desenvolvimento de Jogos Digitais  *");
         puts("*                                                 *");
         puts("*               Programacao II                    *");
         puts("*             2o Semestre - 2011                  *");
         puts("*           Prof. Jose Ap. Carrilho               *"); 
         puts("*                                                 *");
         puts("* ----------------------------------------------- *");
         puts("*                                                 *");
         puts("* Celio Aparecido Vaz  RA: 0040441023018      *");
         puts("*                                                 *");
         puts("***************************************************\n");
         system("pause");
}



     

int main()
{
    int contL,contC, tiro, x, y, r, campo[10][10][2], option, Njogadas;
    
    inicio_posi: //Se algum navio for posicionado por cima de outro, o programa volta nesse ponto.
    inic_random();
    inic_campo(campo);
    
    //Posicionando SUBMARINO
    x = rand()%10;
    y = rand()%10;
    r = 1 + rand()%4;
    
    do
      r = 1 + rand()%4;
    while(y==0 && r==4 || y==9 && r==2 || x==0 && r==1 || x==9 && r==3);
    // Enquanto a coluna for igual a 0 e  rotação igual 4, ou
    // coluna igual 9 e rotação 2, ou linha 0 e rotação 1, ou
    // linha 9 e rotação 3, posiciona submarino
    
    campo[x][y][maq] = SUB;
    if(r==1) //define 1 = cima
      campo[x-1][y][maq] = SUB;
    else
      if(r==2) //define 2 = direita
        campo[x][y+1][maq] = SUB;
      else
        if(r==3) //define 3 = baixo
          campo[x+1][y][maq] = SUB;
        else
          campo[x][y-1][maq] = SUB; // 4 = esquerda
    
        
    //Posicionando HIDROAVIAO    
           
    do
      {
        x = rand()%10;
        y = rand()%10;
        r = 1 + rand()%4;
      }
    while(y==0 && r==4 || y==0 && r==3 || y==0 && r==1 || y==9 && r==2 || y==9 && r==3 || y==9 && r==1 || x==0 && r==1 || x==0 && r==2 || x==0 && r==4 || x==9 && r==3  || x==9 && r==2 || x==9 && r==4);
    
    //posiciona parte central de hidroaviao
    if(campo[x][y][maq] != AGUA)
      goto inicio_posi;
    else
      campo[x][y][maq] = HIDRO;
    
    //posiciona parte secundaria de hidroaviao (cauda)
    if(r==1) //define 1 = cima
      {
        if(campo[x-1][y+1][maq] != AGUA || campo[x-1][y-1][maq] != AGUA)
          goto inicio_posi;
        else
          {       
            campo[x-1][y+1][maq] = HIDRO;
            campo[x-1][y-1][maq] = HIDRO;
          }
      }
    else
      if(r==2) //define 2 = direita
        {
          if(campo[x-1][y+1][maq] != AGUA || campo[x+1][y+1][maq] != AGUA)
            goto inicio_posi;
          else
            {
              campo[x-1][y+1][maq] = HIDRO;
              campo[x+1][y+1][maq] = HIDRO;
            }
        }
      else
        if(r==3) //define 3 = baixo
          {
            if(campo[x+1][y+1][maq] != AGUA || campo[x+1][y-1][maq] != AGUA)
              goto inicio_posi;
            else
              {            
                campo[x+1][y+1][maq] = HIDRO;
                campo[x+1][y-1][maq] = HIDRO;
              }
          }            
        else
          {
            if(campo[x+1][y-1][maq] != AGUA || campo[x-1][y-1][maq] != AGUA)
              goto inicio_posi;
            else
              {           
                campo[x+1][y-1][maq] = HIDRO; // 4 = esquerda
                campo[x-1][y-1][maq] = HIDRO;
              }
          }
          
          
          
    //Posicionando PORTA-AVIOES    
      
    do
      {
        x = rand()%10;
        y = rand()%10;
        r = 1 + rand()%4;
      }
    while(y==0 && r==4 || y==1 && r==4 || y==2 && r==4 || y==9 && r==2 || y==8 && r==2 || y==7 && r==2 || x==0 && r==1 || x==1 && r==1 || x==2 && r==1 || x==9 && r==3  || x==8 && r==3 || x==7 && r==3);
    
    //posiciona parte central do porta-avioes
    if(campo[x][y][maq] != AGUA)
      goto inicio_posi;
    else
      campo[x][y][maq] = PORTA;
    
    //posiciona parte secundaria de hidroaviao (cauda)
    if(r==1) //define 1 = cima
      {
        if(campo[x-1][y][maq] != AGUA || campo[x-2][y][maq] != AGUA || campo[x-3][y][maq] != AGUA)
          goto inicio_posi;
        else
          {       
            campo[x-1][y][maq] = PORTA;
            campo[x-2][y][maq] = PORTA;
            campo[x-3][y][maq] = PORTA;
          }
      }
    else
      if(r==2) //define 2 = direita
        {
          if(campo[x][y+1][maq] != AGUA || campo[x][y+2][maq] != AGUA || campo[x][y+3][maq] != AGUA)
            goto inicio_posi;
          else
            {
              campo[x][y+1][maq] = PORTA;
              campo[x][y+2][maq] = PORTA;
              campo[x][y+3][maq] = PORTA;
            }
        }
      else
        if(r==3) //define 3 = baixo
          {
            if(campo[x+1][y][maq] != AGUA || campo[x+2][y][maq] != AGUA || campo[x+3][y][maq] != AGUA)
              goto inicio_posi;
            else
              {            
                campo[x+1][y][maq] = PORTA;
                campo[x+2][y][maq] = PORTA;
                campo[x+3][y][maq] = PORTA;
              }
          }            
        else
          {
            if(campo[x][y-1][maq] != AGUA || campo[x][y-2][maq] != AGUA || campo[x][y-3][maq] != AGUA)
              goto inicio_posi;
            else
              {           
                campo[x][y-1][maq] = PORTA; // 4 = esquerda
                campo[x][y-2][maq] = PORTA;
                campo[x][y-3][maq] = PORTA;
              }
          }  
     
     
     inic_campo_jog(campo);
     
     do
       {
         system("cls");
         system("color F3");
         puts("***************************************************");
         puts("* ----------------------------------------------- *");
         puts("* |             *******************             | *");
         puts("* |             ** BATALHA NAVAL **             | *");
         puts("* |             *******************             | *");
         puts("* ----------------------------------------------- *");
         puts("*         ********************************        *");
         puts("*         *      1 - Jogar               *        *");
         puts("*         *      2 - Creditos            *        *");
         puts("*         *      3 - Ranking             *        *");
         puts("*         *      4 - Sair                *        *");
         puts("*         ********************************        *");
         puts("*                                                 *");
         puts("***************************************************\n");
         
         fflush(stdin);
         option = getchar();
         switch(option)
         {
           case '1' : Njogadas=JOGAR(campo);gravaRANKING(Njogadas);leRANKING();continue;
           case '2' : CREDITOS();break;
           case '3' : leRANKING();break;
           case '4' : break;
         }
         
       }  
     while(option!='4');
          
    
}
