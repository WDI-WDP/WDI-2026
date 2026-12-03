#include<stdio.h>

void out(int tab[][6],int m, int n){
    printf("Macierz [%d][%d]\n",m,n);
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            printf("|%d",tab[i][j]);
        }
        printf("|\n");
    }
}

void in(int tab[][6],int m,int n){
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            printf("Podaj element: ");
            scanf("%d",&tab[i][j]);
        }
    }
    
}

int main(){
    int tab[6][6]={0};
    int m=0,n=0;
    int znak;
    do{
        printf("Podaj liczbe wierszy (1-6) w macierzy: ");
        scanf("%d",&m);
        printf("Podaj liczbe kolumn (1-6) w macierzy: ");
        scanf("%d",&n);
    }
    while(m<1||m>6||n<1||n>6);
    while(1){
        printf("\nMENU\n");
        printf("Wyswietl macierz [1]\n");
        printf("Edytuj macierz[2]\n");
        printf("Zakoncz[3]\n");
        printf("\nWybierz opcje: ");
        scanf("%d",&znak);
        switch (znak){
            case 1:
                out(tab,m,n);
                break;
            case 2:
                in(tab,m,n);
                break;
            case 3:
                return 0;
        }
    }
}