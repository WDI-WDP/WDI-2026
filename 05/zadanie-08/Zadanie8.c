#include <stdio.h>

void out(int tab[][3][3][3][3]){
    int a=0,b=0,c=0,d=0,e=0;
    printf("Tylko wartosci od 0 do 2\n");
    printf("Podaj zbior: ");
    scanf("%d",&a);
    printf("Podaj zestaw: ");
    scanf("%d",&b);
    printf("Podaj kostke: ");
    scanf("%d",&c);

    if(a<0||a>2||b<0||b>2||c<0||c>2||d<0||d>2||e<0||e>2){
        printf("\nWartosci nie moga byc spoza zakresu 0-2\n");
        return;
    }

    while(d<3){
        e=0;
        while(e<3){
            printf("|%d",tab[a][b][c][d][e]);
            e++;
        }
        printf("|\n");
        d++;
    }
}

void in(int tab[][3][3][3][3]){
    int a=0,b=0,c=0,d=0,e=0;

    printf("Tylko wartosci od 0 do 2\n");
    printf("\nPodaj zbior: ");
    scanf("%d",&a);
    printf("Podaj zestaw: ");
    scanf("%d",&b);
    printf("Podaj kostke: ");
    scanf("%d",&c);
    printf("Podaj warstwe: ");
    scanf("%d",&d);
    printf("Podaj wiersz: ");
    scanf("%d",&e);

    if(a<0||a>2||b<0||b>2||c<0||c>2||d<0||d>2||e<0||e>2){
        printf("\nWartosci nie moga byc spoza zakresu 0-2\n");
        return;
    }

    printf("Podaj wartosc dla [%d][%d][%d][%d][%d]: ",a,b,c,d,e);
    scanf("%d",&tab[a][b][c][d][e]);
}


int main(){
    int tab[3][3][3][3][3]={0};
    int znak;

    while(1){
        printf("\nMENU\n");
        printf("Wyswietl wskazana warstwe [1]\n");
        printf("Edytuj wskazana komorke[2]\n");
        printf("Zakoncz[3]\n");
        printf("\nWybierz opcje: ");
        scanf("%d",&znak);
        switch (znak){
            case 1:
                out(tab);
                break;
            case 2:
                in(tab);
                break;
            case 3:
                return 0;
        }
    }
}