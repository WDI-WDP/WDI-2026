#include<stdio.h>
#include<ctype.h>

void count(char word[]){
    int i=0;
    int licznik=0;
    while(word[i]!='\0'&&word[i]!='\n'){
        if(word[i]=='a'||word[i]=='e'||word[i]=='i'||
            word[i]=='o'||word[i]=='u'||word[i]=='y'){
                licznik++;
        }
        i++;
    }
    printf("To slowo zawiera %d samoglosek\n",licznik);
}

void lower(char word[]){
    int i=0;
    while(word[i]!='\0'&&word[i]!='\n'){
        word[i]=tolower(word[i]);
        i++;
    }
    count(word);

}

int main(){
    char word[21];
    printf("Podaj slowo (max 20 znakow): ");
    fgets(word,sizeof(word),stdin);
    lower(word);

    return 0;
}