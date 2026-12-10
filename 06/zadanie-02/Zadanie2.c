#include <stdio.h>

void out(int tab[][3]){
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            printf("|%d",tab[i][j]);
        }
        printf("|\n");
    }
}

void transpozycja(int tab[][3]){
    int t_tab[3][3]={0};
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            t_tab[i][j]=tab[j][i];
        }
    }
    printf("Transpozycja macierzy: \n");
    out(t_tab);
}

void in(int tab[][3]){
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            printf("Podaj element: ");
            scanf("%d",&tab[i][j]);
        }
    }
    
}

int main(){
    int tab[3][3]={0};
    printf("Podaj elementy macierzy [3x3]\n");
    in(tab);
    printf("Macierz wejsciowa: \n");
    out(tab);
    transpozycja(tab);
    return 0;
}