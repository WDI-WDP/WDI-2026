#include<stdio.h>

void out(int tab[][4]){
    int m=0;
    int n=0;
    while(m<4){
        n=0;
        while(n<4){
            printf("%d\t",tab[m][n]);
            n++;
        }
        printf("\n");
        m++;
    }
}
int main(){
    int tab[4][4];
    int m=0;
    int n=0;
    while(m<4){
        n=0;
        while(n<4){
            printf("Podaj [%d][%d] element: ",m,n);
            scanf("%d",&tab[m][n]);
            n++;
        }
        m++;
    }
    out(tab);

    return 0;
}