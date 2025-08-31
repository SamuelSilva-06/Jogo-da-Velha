#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <cctype>

using namespace std;
    bool soletra(const string &nome){
        for (char c : nome){
            if (!isalpha(c) && c != ' ')
            {
                return false;
            }
            
        }
        return true;
        
    }

    void nomesdosjogadores(string &nome1,string &nome2){
       
        printf("Ola jogadores!!\n");
        printf("Vamos iniciar o jogo da velha!\n\n");
        do
        {
            printf("Primeiro digite o nome do jogador 1: ");
            getline(cin, nome1);

            if(!soletra(nome1)|| nome1.empty()){
                printf("Nome invalido, digite apenas letras.\n");
            }

        } while (!soletra(nome1) || nome1.empty());
        
        
        do{
            printf("Primeiro digite o nome do jogador 2: ");
            getline(cin, nome2);

            if(!soletra(nome2)|| nome2.empty()){
                printf("Nome invalido, digite apenas letras.\n");
            }
            
        } while (!soletra(nome2) || nome2.empty());
        
    }
    void inicializartabuleiro(char jogo[3][3]){

        for(int l = 0; l < 3; l++){ 
            for(int c = 0; c < 3; c++){
                jogo[l][c] = ' '; 
            }
        }

    }


    void imprimirtabuleiro(char jogo[3][3]){
        printf("\n\n\t 0   1   2\n\n");
        for(int l = 0; l < 3; l++){
            for(int c = 0; c < 3; c++){
                if(c == 0){
                    printf("\t");
                }
                printf(" %c ", jogo[l][c]);

                if(c < 2){
                    printf("|");
                 }                    // imprime o tabuleiro
                        
                if(c == 2){
                        printf(" %d", l);
                }
                       
                }
                if(l < 2){
                    printf("\n\t-----------");
                }
                printf("\n");
            }
    }

    int verificarvitoria(char jogo[3][3]){
        for (int i = 0; i < 3; i++)
        {
            if (jogo[0][i] != ' ' && jogo[0][i] == jogo[1][i] && jogo[1][i] == jogo[2][i])
            {
                return (jogo[0][i] == 'O' ? 1 : 2);
        
            }

            if (jogo[i][0] != ' ' && jogo[i][0] == jogo[i][1] && jogo[i][1] == jogo[i][2])
            {
                return (jogo[i][0] == 'O' ? 1 : 2);
            }

        }

        if (jogo[0][0] != ' ' && jogo[0][0] == jogo[1][1] && jogo[1][1] == jogo[2][2])
            {
                return (jogo[0][0] == 'O' ? 1 : 2);
            }

            if (jogo[0][2] != ' ' && jogo[0][2] == jogo[1][1] && jogo[1][1] == jogo[2][0])
            {
                 return (jogo[0][2] == 'O' ? 1 : 2);
            }
        return 0;
        
    }

    char simbolojogador(int jogador){
        return (jogador == 1 ? 'O' : 'X');
        
    }

    void fazerjogada(char jogo[3][3],int jogador,string &nome1,string &nome2){
        int linha , coluna;
            while (true){

                printf("\n%s = O\n%s = X\n\n",nome1.c_str(),nome2.c_str());
                if (jogador == 1)
                {
                    printf("Agora esta na vez do jogador %s\n\n",nome1.c_str());
                    printf("JOGADOR %s: Digite a linha e a coluna que deseja jogar: \n", nome1.c_str());
                }else{
                    printf("Agora esta na vez do jogador %s\n\n",nome2.c_str());
                    printf("JOGADOR %s: Digite a linha e a coluna que deseja jogar: \n", nome2.c_str());
                }
                
                

                 if (cin >> linha >> coluna){

                    if (linha >= 0 && linha <= 2 && 
                        coluna >= 0 && coluna <= 2){

                        if(jogo[linha][coluna] == ' '){
                            jogo[linha][coluna] = simbolojogador(jogador);
                            break;

                        }else{
                            printf("Posicao ja escolhida, Tente outra.\n");
                            imprimirtabuleiro(jogo);
                        }
                    }else{
                    printf("So e permitido numero entre (0 2).\n");
                    }
                    
                }else{
                    cin.clear(); 
                    cin.ignore(1000, '\n');  
                    cout << "Entrada invalida Tente novamente.\n";
                }
                
            }
    }

    void jogarpartida(){
        string nome1;
        string nome2;

        char jogo[3][3];

        nomesdosjogadores(nome1,nome2);
        inicializartabuleiro(jogo);

        int jogador = 1; 
        
        int ganhou = 0; 
        int jogadas = 0; 

        while (jogadas < 9 && ganhou == 0){

            imprimirtabuleiro(jogo);
            fazerjogada(jogo,jogador,nome1,nome2);
            jogadas++;
            ganhou = verificarvitoria(jogo);
            jogador = (jogador == 1 ? 2 : 1);

           
        }
         printf("\n\n\t 0   1   2\n\n");
         imprimirtabuleiro(jogo);

         if (ganhou != 0)
         {
            string trocanome;
            if (ganhou == 1)
            {
                printf("\nParabens %s, voce venceu Do %s\n",nome1.c_str(),nome2.c_str());
            }else{
                printf("\nParabens %s, voce venceu Do %s\n",nome2.c_str(),nome1.c_str());
            
            }
            
         }else
         {
            printf("O jogo deu velha");
         }
         
         
          
}

int main(){
    int opcao;

    do{ 
        jogarpartida();
        do {
            printf("\nDigite 1 para jogar novamente ou 0 pra sair : \n");
            if (!(cin >> opcao)){
                    cin.clear(); // limpa o erro do cin
                    cin.ignore(1000, '\n'); // descarta o que foi digitado
                    printf("Opcao invalida, tente novamente.\n");
                    opcao = -1;
                }
                
                else if (opcao != 1 && opcao!= 0){

                    printf("Opcao invalida ,  tente novamente.\n");
                }

        } while (opcao!= 1 && opcao != 0);
        
    }while(opcao == 1);

    return 0;
}
