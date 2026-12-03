#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void out(int tab[][10][10]){
    int l=0,r=0,c=0;

    while(l<10){
        printf("\nWarstwa %d:\n\n",l+1);
        r=0;
        while(r<10){
            c=0;
            while(c<10){
                printf("|%d",tab[l][r][c]);
                c++;
            }
            printf("|\n");
            r++;
        }
        l++;
    }
}

void in(int tab[][10][10]){
    int l=0,r=0,c=0;

    while(l<10){
        r=0;
        while(r<10){
            c=0;
            while(c<10){
                tab[l][r][c]=rand()%10;
                c++;
            }
            r++;
        }
        l++;
    }
    out(tab);
}

int main(){
    int tab[10][10][10];
    srand(time(NULL));
    in(tab);

    
    return 0;
}