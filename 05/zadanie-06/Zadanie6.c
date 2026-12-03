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

void sort(int tab[][4]){
    int temp=0;
    for(int m=0;m<4;m++){
        for(int i=0;i<3;i++){
            for(int n=0;n<3-i;n++){
                if(tab[m][n]>tab[m][n+1]){
                    temp=tab[m][n];
                    tab[m][n]=tab[m][n+1];
                    tab[m][n+1]=temp;
                }
            }
        }    
    }
    out(tab);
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
    sort(tab);

    return 0;
}