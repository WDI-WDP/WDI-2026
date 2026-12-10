#include <stdio.h>
#include <stdlib.h>

struct punkt{
    int x; 
    int y;
    };

int odleglosc(struct punkt p1,struct punkt p2){
    int wynik;
    wynik=abs(p1.x-p2.x)+abs(p1.y-p2.y);
    return wynik;
}

int main(){
    struct punkt p1,p2;

    do{
    printf("Podaj wspolrzedna x 1 punktu [-1000 do 1000]: ");
    scanf("%d",&p1.x);
    printf("Podaj wspolrzedna y 1 punktu [-1000 do 1000]: ");
    scanf("%d",&p1.y);
    printf("\n");
    }
    while(p1.x<-1000||p1.x>1000||p1.y<-1000||p1.y>1000);

    do{
    printf("Podaj wspolrzedna x 2 punktu [-1000 do 1000]: ");
    scanf("%d",&p2.x);
    printf("Podaj wspolrzedna y 2 punktu [-1000 do 1000]: ");
    scanf("%d",&p2.y);
    printf("\n");
    }
    while(p2.x<-1000||p2.x>1000||p2.y<-1000||p2.y>1000);

    int wynik=odleglosc(p1,p2);
    printf("Odleglosc miejska punktu 1 (x=%d y=%d) oraz punktu 2 (x=%d y=%d) wynosi: %d",p1.x,p1.y,p2.x,p2.y,wynik);

    return 0;
}