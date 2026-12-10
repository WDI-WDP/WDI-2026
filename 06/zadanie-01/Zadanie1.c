#include <stdio.h>

int mnozenie(int A[][6],int B[][6],int wynik[][6],int m,int n,int k,int l){
    if(n!=k){
        return -1;
    }
    else{
        for(int i=0;i<m;i++){
            for(int j=0; j<l;j++){
                wynik[i][j]=0;
                for(int p=0;p<k;p++){
                    wynik[i][j]=wynik[i][j]+(A[i][p]*B[p][j]);
                }
            }
        }
    }
        return 0;
}

void in(int tab[][6],int m,int n){
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            printf("Podaj element: ");
            scanf("%d",&tab[i][j]);
        }
    }   
}

void out(int tab[][6],int m, int n){
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            printf("|%d",tab[i][j]);
        }
        printf("|\n");
    }
}

int main(){
    int m=0,n=0,k=0,l=0;
    int A[6][6]={0};
    int B[6][6]={0};
    int wynik[6][6]={0};
    int znak;

    while(1){

        printf("Wczytaj 1 macierz [1]\n");
        printf("Wczytaj 2 macierz [2]\n");
        printf("Wyswietl macierze [3]\n");
        printf("Mnozenie macierzy [4]\n");
        printf("Zakoncz [5]\n\n");
        
        printf("Podaj wybor: ");
        scanf("%d",&znak);
        printf("\n");

        switch(znak){
            case 1:
                do{
                    printf("Podaj liczbe wierszy 1 macierzy: ");
                    scanf("%d",&m);
                    printf("Podaj liczbe kolumn 1 macierzy: ");
                    scanf("%d",&n);
                    printf("\n");
                }
                while(m<1||m>6||n<1||n>6);
                printf("MACIERZ 1\n");
                in(A,m,n);
                printf("\n");
                break;
            case 2:
                do{
                    printf("Podaj liczbe wierszy 2 macierzy: ");
                    scanf("%d",&k);
                    printf("Podaj liczbe kolumn 2 macierzy: ");
                    scanf("%d",&l);
                    printf("\n");
                }
                while(k<1||k>6||l<1||l>6);
                printf("MACIERZ 2\n");
                in(B,k,l);
                printf("\n");
                break;
            case 3:
                printf("MACIERZ 1\n");  
                out(A,m,n);
                printf("\n");
                printf("MACIERZ 2\n");
                out(B,k,l);
                printf("\n");
                break;
            case 4:
                if (mnozenie(A,B,wynik,m,n,k,l)==-1){
                    printf("Nie mozna wykonac mnozenia\n");
                    printf("\n");
                }
                else{
                    printf("Macierz wynikowa [%dx%d]: \n",m,l);
                    out(wynik,m,l);
                    printf("\n");
                }
            break;
            case 5:
                return 0;
        }
    }
}