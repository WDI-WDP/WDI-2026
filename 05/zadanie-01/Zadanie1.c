#include <stdio.h>

int check(char liczba[]){
int i=0;

    if(liczba[0]=='\n'||liczba[0]=='\0'){
        printf("To nie jest liczba!\n\n");
        return 0;
    }

    while(liczba[i]!='\0'&&liczba[i]!='\n'){
        if(liczba[i]<'0'||liczba[i]>'9'){
            printf("To nie jest liczba!\n\n");
            return 0;
        }
        i++;
    }
    return 1;
}
void mirrored(char liczba1[],char liczba2[]){
    int dlugosc2=0;
    int dlugosc1=0;
    

    while(liczba2[dlugosc2]!='\0'&&liczba2[dlugosc2]!='\n'){
        dlugosc2++;
    }
    while(liczba1[dlugosc1]!='\0'&&liczba1[dlugosc1]!='\n'){
        dlugosc1++;
    }
    dlugosc2=dlugosc2-1;
    dlugosc1=dlugosc1-1;

    if(dlugosc1!=dlugosc2){
        if((liczba1[dlugosc1]=='0'&&liczba2[dlugosc2]!='0')||(liczba1[dlugosc1]!='0'&&liczba2[dlugosc2]=='0')){
            while(dlugosc1>=0&&liczba1[dlugosc1]=='0'){
                liczba1[dlugosc1]='\0';
                dlugosc1--;
            }
            while(dlugosc2>=0&&liczba2[dlugosc2]=='0'){
                liczba2[dlugosc2]='\0';
                dlugosc2--;
            }
        }
        else{
            printf("Te liczby nie sa lustrzane\n");
            return;
        }
    }
    for(dlugosc1=0;liczba1[dlugosc1]!='\0'&&liczba1[dlugosc1]!='\n';dlugosc1++){
        if(liczba1[dlugosc1]==liczba2[dlugosc2]){
            dlugosc2--;
        }
        else{
            printf("Te liczby nie sa lustrzane\n");
            return;
        }
    }
    printf("Te liczby sa lustrzane\n");
}

int main(){
    char liczba1[100],liczba2[100];
    do{
        printf("Podaj pierwsza liczbe: ");
        fgets(liczba1,sizeof(liczba1),stdin);
    }
    while(check(liczba1)==0);

    do{
        printf("Podaj druga liczbe: ");
        fgets(liczba2,sizeof(liczba2),stdin);
    }
    while(check(liczba2)==0);
        
    mirrored(liczba1,liczba2);

    return 0;
}