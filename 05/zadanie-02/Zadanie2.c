#include<stdio.h>

void reverse(char changed[]){
    int length=0;
    int i=0;
    while(changed[i]!='\0'&&changed[i]!='\n'){
        length++;
        i++;
    }
    length--;
    i=0;
    char temp[100];
    temp[length+1]='\0';
    while(changed[i]!='\0'&&changed[i]!='\n'){
        temp[length]=changed[i];
        i++;
        length--;
    }
    printf("Zmieniona liczba: %s",temp);
}

void zmiana(int liczba){
    int temp=0;
    int i=0;
    char changed[100];
    if(liczba==0){
        changed[i]='0';
        changed[i+1]='\0';
    }
    while(liczba>0){
        temp=liczba%10;
        liczba=liczba/10;
        changed[i]='0'+temp;
        i++;
        changed[i]='\0';
    }
    i=0;
    if(liczba<0){
        while(liczba<0){
            temp=liczba%10;
            liczba=liczba/10;
            changed[i]='0'-temp;
            i++;
        }
        changed[i]='-';
        changed[i+1]='\0';
    }
    reverse(changed);
}

int main(){
    int liczba=0;

    printf("Podaj liczbe calkowita: ");
    scanf("%d",&liczba);
    zmiana(liczba);
    return 0;
}