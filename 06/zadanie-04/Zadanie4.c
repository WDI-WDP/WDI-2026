#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

enum KategoriaWiekowa{TRAMPKARZ,JUNIOR,SENIOR};

enum StanMeczu{ZAPLANOWANY,ROZEGRANY,ODWOLANY};

enum Rezultat_Druzyny{WYGRANA,PRZEGRANA,REMIS};

struct Pilkarz{
    char imie[30];
    char nazwisko[30];
    int wiek;
    enum KategoriaWiekowa kategoria;
    int w_druzynie;
};

struct Druzyna{
    char nazwa[30];
    enum KategoriaWiekowa kategoria;
    struct Pilkarz zawodnicy[5];
    int liczba_zawodnikow;
};

struct Wynik{
    int gole_gospodarzy;
    int gole_gosci;
    enum Rezultat_Druzyny rezultat_gospodarzy;
};

union Rezultat{
    struct Wynik wynik;
    char powod_odwolania[50];
};

struct Mecz{
    struct Druzyna *gospodarze;
    struct Druzyna *goscie;
    enum StanMeczu stan;
    union Rezultat rezultat;
};

struct Liga{
    enum KategoriaWiekowa kategoria;
    struct Druzyna *druzyny[4];
    int liczba_druzyn;
    struct Mecz mecze[6];
    int liczba_meczow;
};

enum KategoriaWiekowa przypisywanie_kategorii(int wiek){
    if (wiek>=10&&wiek<15){
        return TRAMPKARZ;
    }
    if (wiek>=15&&wiek<19){
        return JUNIOR;
    }
    else{
        return SENIOR;
    }
}

const char* nazwa_rezultatu(enum Rezultat_Druzyny r){
    switch (r){
        case WYGRANA:
            return "WYGRANA";
        case PRZEGRANA:
            return "PRZEGRANA";
        case REMIS:
            return "REMIS";
        default:
            return "NIEZNANY";
    }
}

const char* czy_w_druzynie(int w){
    switch (w){
        case 0:
            return "WOLNY";
        case 1:
            return "PRZYPISANY";
        default:
            return "NIEZNANY";
    }
}

const char* nazwa_kategorii(enum KategoriaWiekowa k){
    switch (k){
        case TRAMPKARZ:
            return "TRAMPKARZ";
        case JUNIOR:
            return "JUNIOR";
        case SENIOR:
            return "SENIOR";
        default:
            return "NIEZNANY";
    }
}

void wyswietl_lige(const struct Liga *liga){
    if(liga->liczba_meczow==0){
        printf("Liga nie zostala jeszcze wygenerowana!\n\n");
        return;
    }

    printf("TERMINARZ LIGI [%s]\n", nazwa_kategorii(liga->kategoria));
    printf("Uczestnicy (%d): ", liga->liczba_druzyn);
    for (int i = 0; i < liga->liczba_druzyn; i++) {
        printf("%s%s", liga->druzyny[i]->nazwa, (i < liga->liczba_druzyn - 1) ? ", " : "\n\n");
    }
    for (int i = 0; i < liga->liczba_meczow; i++) {
        const struct Mecz *m = &liga->mecze[i];
        printf("Kolejka %d: %s vs %s -> ", i + 1, m->gospodarze->nazwa, m->goscie->nazwa);
        switch (m->stan){
        case ZAPLANOWANY:
            printf("[ZAPLANOWANY]\n");
            break;
        case ROZEGRANY:
            printf("[ROZEGRANY] %d:%d (Rezultat gospodarzy: %s)\n",m->rezultat.wynik.gole_gospodarzy,m->rezultat.wynik.gole_gosci,nazwa_rezultatu(m->rezultat.wynik.rezultat_gospodarzy));
            break;
        case ODWOLANY:
            printf("[ODWOLANY] Powod: %s\n", m->rezultat.powod_odwolania);
            break;
        }
    }
    printf("\n");
}

void Liga(struct Liga *liga, struct Druzyna baza_druzyn[], int l_druzyn){
    int kat;
    do{
        printf("Wybierz kategorie\n");
        printf("TRAMPKARZ[0]\n");
        printf("JUNIOR[1]\n");
        printf("SENIOR[2]\n\n");
        printf("Wybor: ");
        scanf("%d",&kat);
        if(kat<0||kat>2){
            printf("Blad!\n\n");
        }
    }
    while(kat<0||kat>2);

    liga->kategoria=(enum KategoriaWiekowa)kat;
    liga->liczba_druzyn=0;
    liga->liczba_meczow=0;

    for (int i = 0; i < l_druzyn; i++) {
        if (baza_druzyn[i].kategoria==liga->kategoria&&liga->liczba_druzyn<4) {
            liga->druzyny[liga->liczba_druzyn] = &baza_druzyn[i];
            liga->liczba_druzyn++;
        }
    }
    if (liga->liczba_druzyn<2) {
        printf("Za malo druzyn w kategorii %s!\n\n",nazwa_kategorii(liga->kategoria));
        liga->liczba_druzyn=0;
        return;
    }

    for (int i=0;i<liga->liczba_druzyn;i++){
        for (int j=i+1;j<liga->liczba_druzyn;j++) {
            liga->mecze[liga->liczba_meczow].gospodarze=liga->druzyny[i];
            liga->mecze[liga->liczba_meczow].goscie=liga->druzyny[j];
            liga->mecze[liga->liczba_meczow].stan=ZAPLANOWANY;
            liga->liczba_meczow++;
        }
    }

    for (int i=liga->liczba_meczow-1;i>0;i--){
        int losowy_indeks=rand()%(i+1);
        struct Mecz temp=liga->mecze[i];
        liga->mecze[i]=liga->mecze[losowy_indeks];
        liga->mecze[losowy_indeks]=temp;
    }

    printf("Utworzono lige [%s] dla %d druzyn i wylosowano %d meczow!\n\n",nazwa_kategorii(liga->kategoria),liga->liczba_druzyn,liga->liczba_meczow);
}

void dodaj_do_druzyny(struct Druzyna baza_druzyn[], int l_druzyn, struct Pilkarz baza_pilkarzy[], int l_pilkarzy){

    if(l_pilkarzy<1||l_druzyn<1){
        printf("Musi istniec co najmniej 1 pilkarz i 1 druzyna!\n");
        return;
    }

    printf("LISTA PILKARZY\n");
    for(int i=0;i<l_pilkarzy;i++){
        printf("Pilkarz nr%d: %s %s [%s] - %s\n",i+1,baza_pilkarzy[i].imie,baza_pilkarzy[i].nazwisko,nazwa_kategorii(baza_pilkarzy[i].kategoria),czy_w_druzynie(baza_pilkarzy[i].w_druzynie));
    }

    int wybor_p;
    printf("Wybierz numer pilkarza: ");
    scanf("%d",&wybor_p);
    if (wybor_p<1||wybor_p>l_pilkarzy){
        printf("Wybrano niepoprawny numer pilkarza!\n");
        return;
    }

    struct Pilkarz *p = &baza_pilkarzy[wybor_p - 1];

    if(p->w_druzynie==1){
        printf("Pilkarz gra juz w innej druzynie!\n");
        return;
    }

    printf("\nLISTA DRUZYN\n");
    for(int k=0;k<l_druzyn;k++){
        printf("Druzyna nr%d: %s [%s] %d/5 zawodnikow\n",k+1,baza_druzyn[k].nazwa,nazwa_kategorii(baza_druzyn[k].kategoria),baza_druzyn[k].liczba_zawodnikow);
    }

    int wybor_d;
    printf("Wybierz numer druzyny: ");
    scanf("%d",&wybor_d);
    if (wybor_d<1||wybor_d>l_druzyn){
        printf("Wybrano niepoprawny numer druzyny!\n");
        return;
    }

    struct Druzyna *d = &baza_druzyn[wybor_d - 1];

    if(d->liczba_zawodnikow==5){
        printf("Druzyna [%s] pelna!\n",d->nazwa);
        return;
    }
    
    if(p->kategoria!=d->kategoria){
        printf("Kategoria pilkarza [%s] nie pasuje do kategorii druzyny [%s]!\n",nazwa_kategorii(p->kategoria),nazwa_kategorii(d->kategoria));
        return;
    }
    
    p->w_druzynie=1;
    d->zawodnicy[d->liczba_zawodnikow]=*p;
    d->liczba_zawodnikow++;
    printf("Dodano pilkarza %s %s do druzyny %s\n\n",p->imie,p->nazwisko,d->nazwa);
}

void edytuj_dane_pilkarza(struct Pilkarz baza_pilkarzy[], int l_pilkarzy, struct Druzyna baza_druzyn[], int l_druzyn){
    if(l_pilkarzy==0){
        printf("Brak pilkarzy w bazie!\n\n");
        return;
    }

    printf("LISTA PILKARZY\n");
    for(int i=0;i<l_pilkarzy;i++){
        printf("Pilkarz nr%d: %s %s [%d lat, %s] - %s\n",i+1,baza_pilkarzy[i].imie,baza_pilkarzy[i].nazwisko,baza_pilkarzy[i].wiek,nazwa_kategorii(baza_pilkarzy[i].kategoria),czy_w_druzynie(baza_pilkarzy[i].w_druzynie));
    }

    int wyb;
    printf("Wybierz numer pilkarza: ");
    scanf("%d",&wyb);
    if (wyb<1||wyb>l_pilkarzy){
        printf("Wybrano niepoprawny numer pilkarza!\n");
        return;
    }

    struct Pilkarz *p=&baza_pilkarzy[wyb-1];

    char stare_imie[30], stare_nazwisko[30];
    strcpy(stare_imie, p->imie);
    strcpy(stare_nazwisko, p->nazwisko);

    printf("Podaj nowe imie pilkarza: ");
    scanf("%29s",p->imie);
    printf("Podaj nowe nazwisko pilkarza: ");
    scanf("%29s",p->nazwisko);

    if(p->w_druzynie==1){
        for (int k=0;k<l_druzyn;k++) {
            for (int j=0;j<baza_druzyn[k].liczba_zawodnikow;j++) {
                if (strcmp(baza_druzyn[k].zawodnicy[j].imie,stare_imie)==0&&strcmp(baza_druzyn[k].zawodnicy[j].nazwisko,stare_nazwisko)==0){
                    strcpy(baza_druzyn[k].zawodnicy[j].imie,p->imie);
                    strcpy(baza_druzyn[k].zawodnicy[j].nazwisko,p->nazwisko);
                }
            }
        }
    }
    else{
        do{
            printf("Podaj nowy wiek: ");
            scanf("%d", &p->wiek);
            if (p->wiek < 10) {
                printf("Za mlody na rozgrywki!\n\n");
            }
        } while (p->wiek < 10);
        p->kategoria = przypisywanie_kategorii(p->wiek);
        printf("Nowa kategoria: %s\n", nazwa_kategorii(p->kategoria));
    }
    printf("Edytowano dane pilkarza\n\n");
}

void usun_z_bazy(struct Pilkarz baza_pilkarzy[],int *l_pilkarzy){
    if(*l_pilkarzy==0){
        printf("Brak pilkarzy w bazie!\n\n");
        return;
    }

    printf("LISTA PILKARZY\n");
    for(int i=0;i<*l_pilkarzy;i++){
        printf("Pilkarz nr%d: %s %s [%d lat, %s] - %s\n",i+1,baza_pilkarzy[i].imie,baza_pilkarzy[i].nazwisko,baza_pilkarzy[i].wiek,nazwa_kategorii(baza_pilkarzy[i].kategoria),czy_w_druzynie(baza_pilkarzy[i].w_druzynie));
    }

    int wyb;
    printf("Wybierz numer pilkarza: ");
    scanf("%d",&wyb);
    if (wyb<1||wyb>*l_pilkarzy){
        printf("Wybrano niepoprawny numer pilkarza!\n");
        return;
    }

    int usun_p=wyb-1;

    if(baza_pilkarzy[usun_p].w_druzynie==1){
        printf("Pilkarz %s %s jest w druzynie. Usun go najpierw z druzyny!\n\n",baza_pilkarzy[usun_p].imie,baza_pilkarzy[usun_p].nazwisko);
        return;
    }

    printf("Usunieto pilkarza %s %s z bazy!\n\n",baza_pilkarzy[usun_p].imie,baza_pilkarzy[usun_p].nazwisko);

    for(int i=usun_p;i<(*l_pilkarzy)-1;i++){
        baza_pilkarzy[i]=baza_pilkarzy[i+1];
    }
    (*l_pilkarzy)--;
}

void usun_z_druzyny(struct Druzyna baza_druzyn[], int l_druzyn, struct Pilkarz baza_pilkarzy[], int l_pilkarzy){
    if (l_druzyn==0){
        printf("Brak druzyn w bazie!\n");
        return;
    }

    printf("\nLISTA DRUZYN\n");
    for(int k=0;k<l_druzyn;k++){
        printf("Druzyna nr%d: %s [%s] %d/5 zawodnikow\n",k+1,baza_druzyn[k].nazwa,nazwa_kategorii(baza_druzyn[k].kategoria),baza_druzyn[k].liczba_zawodnikow);
    }

    int wybor_d;
    printf("Wybierz numer druzyny: ");
    scanf("%d",&wybor_d);
    if (wybor_d<1||wybor_d>l_druzyn){
        printf("Wybrano niepoprawny numer druzyny!\n");
        return;
    }

    struct Druzyna *d=&baza_druzyn[wybor_d-1];

    if (d->liczba_zawodnikow==0) {
        printf("Druzyna %s nie ma zadnych zawodnikow!\n\n", d->nazwa);
        return;
    }

    printf("ZAWODNICY DRUZYNY %s\n",d->nazwa);
    for(int i=0;i<d->liczba_zawodnikow;i++){
        printf("Pilkarz nr%d: %s %s\n",i+1,d->zawodnicy[i].imie,d->zawodnicy[i].nazwisko);
    }
    
    int wybor_p;
    printf("Wybierz numer pilkarza do usuniecia: ");
    scanf("%d",&wybor_p);
    if (wybor_p<1||wybor_p>d->liczba_zawodnikow){
        printf("Wybrano niepoprawny numer pilkarza!\n");
        return;
    }

    int usun_p=wybor_p-1;

    struct Pilkarz usuniety=d->zawodnicy[usun_p];

    for(int i=0;i<l_pilkarzy;i++){
        if (strcmp(baza_pilkarzy[i].imie,usuniety.imie)==0&&strcmp(baza_pilkarzy[i].nazwisko,usuniety.nazwisko)==0) {
            baza_pilkarzy[i].w_druzynie=0;
            break;
        }
    }
    for (int i=usun_p;i<d->liczba_zawodnikow-1;i++){
        d->zawodnicy[i] = d->zawodnicy[i+1];
    }
    d->liczba_zawodnikow--;
    printf("Usunieto zawodnika %s %s z druzyny %s\n\n",usuniety.imie,usuniety.nazwisko,d->nazwa);
}

void dane_druzyna(struct Druzyna *d,int nr){
    int kat;
    printf("Druzyna nr %d\n",nr);
    printf("Podaj nazwe druzyny: ");
    scanf("%29s",d->nazwa);

    do{
        printf("Wybierz kategorie\n");
        printf("TRAMPKARZ[0]\n");
        printf("JUNIOR[1]\n");
        printf("SENIOR[2]\n\n");
        printf("Wybor: ");
        scanf("%d",&kat);
        if(kat<0||kat>2){
            printf("Blad!\n\n");
        }
    }
    while(kat<0||kat>2);
    d->kategoria=(enum KategoriaWiekowa)kat;
    d->liczba_zawodnikow=0;
}

void dane_pilkarz(struct Pilkarz *p,int nr){
    do{
        printf("Pilkarz nr %d\n",nr);
        printf("Podaj imie: ");
        scanf("%29s",p->imie);
        printf("Podaj nazwisko: ");
        scanf("%29s",p->nazwisko);
        printf("Podaj wiek: ");
        scanf("%d",&p->wiek);
        if(p->wiek<10){
            printf("Za mlody na rozgrywki!\n\n");
        }
    }
    while(p->wiek<10);
    p->kategoria=przypisywanie_kategorii(p->wiek);
    printf("Przypisano kategorie: %s\n\n",nazwa_kategorii(p->kategoria));
    p->w_druzynie=0;
}

void plan_mecz(struct Mecz baza_meczow[],int *l_meczow,struct Druzyna baza_druzyn[],int l_druzyn){
    if(*l_meczow>=6){
        printf("Osiagnieto limit meczow w lidze!\n");
        return;
    }

    if(l_druzyn<2){
        printf("Brak wystarczajacej liczby druzyn!\n");
        return;
    }
    printf("\nLISTA DRUZYN\n");
    for(int k=0;k<l_druzyn;k++){
        printf("Druzyna nr%d: %s [%s] %d/5 zawodnikow\n",k+1,baza_druzyn[k].nazwa,nazwa_kategorii(baza_druzyn[k].kategoria),baza_druzyn[k].liczba_zawodnikow);
    }
    int d_gospodarzy,d_gosci;
    printf("Wybierz numer druzyny gospodarzy: ");
    scanf("%d",&d_gospodarzy);
    if (d_gospodarzy<1||d_gospodarzy>l_druzyn){
        printf("Wybrano niepoprawny numer druzyny!\n");
        return;
    }
    printf("Wybierz numer druzyny gosci: ");
    scanf("%d",&d_gosci);
    if (d_gosci<1||d_gosci>l_druzyn){
        printf("Wybrano niepoprawny numer druzyny!\n");
        return;
    }

    if(d_gospodarzy==d_gosci){
        printf("Druzyna nie moze zagrac sama ze soba!\n");
        return;
    }

    struct Druzyna *gosp=&baza_druzyn[d_gospodarzy - 1];
    struct Druzyna *gosc=&baza_druzyn[d_gosci - 1];
    struct Mecz *mecz=&baza_meczow[*l_meczow];

    if (gosp->kategoria != gosc->kategoria) {
        printf("Druzyna %s (%s) nie moze grac z %s (%s)!\n\n",gosp->nazwa, nazwa_kategorii(gosp->kategoria),gosc->nazwa, nazwa_kategorii(gosc->kategoria));
        return;
    }
    mecz->gospodarze=gosp;
    mecz->goscie=gosc;
    mecz->stan=ZAPLANOWANY;
    (*l_meczow)++;
    printf("Zaplanowano mecz %s vs %s!\n\n",gosp->nazwa,gosc->nazwa);
    return;
}

void rozegraj_mecz(struct Mecz baza_meczow[],int l_meczow){
    if (l_meczow==0){
        printf("Brak zaplanowanych meczow\n");
        return;
    }
    int ile_plan=0;
    printf("LISTA MECZOW\n");
    for(int i=0;i<l_meczow;i++){
        if(baza_meczow[i].stan==ZAPLANOWANY){
            printf("%d - %s vs %s\n",i+1,baza_meczow[i].gospodarze->nazwa,baza_meczow[i].goscie->nazwa);
            ile_plan++;
        }
    }
    if (ile_plan==0){
        printf("Brak nie rozegranych meczow\n");
        return;
    }
    int wyb_mecz;
    printf("Wybierz numer meczu: ");
    scanf("%d",&wyb_mecz);
    if (wyb_mecz<1||wyb_mecz>l_meczow||baza_meczow[wyb_mecz-1].stan!=ZAPLANOWANY){
        printf("Niepoprawny wybor meczu!\n\n");
        return;
    }

    struct Mecz *m = &baza_meczow[wyb_mecz - 1];
    int operacja;
    do{
        printf("\nCo chcesz wykonac dla meczu %s vs %s?\n",m->gospodarze->nazwa,m->goscie->nazwa);
        printf("Wprowadz wynik [1]\n");
        printf("Odwolaj mecz [2]\n");
        printf("Twoj wybor: ");
        scanf("%d",&operacja);
    }
    while(operacja!=1&&operacja!=2);

    switch(operacja){
    case 1:
        do{
            printf("Podaj ilosc bramek dla %s: ",m->gospodarze->nazwa);
            scanf("%d",&m->rezultat.wynik.gole_gospodarzy);
            printf("Podaj ilosc bramek dla %s: ",m->goscie->nazwa);
            scanf("%d",&m->rezultat.wynik.gole_gosci);
            if(m->rezultat.wynik.gole_gospodarzy<0||m->rezultat.wynik.gole_gosci<0){
                printf("Liczba bramek nie moze byc ujemna!\n");
            }
        }
        while(m->rezultat.wynik.gole_gospodarzy<0||m->rezultat.wynik.gole_gosci<0);

        if (m->rezultat.wynik.gole_gospodarzy>m->rezultat.wynik.gole_gosci){
            m->rezultat.wynik.rezultat_gospodarzy=WYGRANA;
        }
        else if (m->rezultat.wynik.gole_gospodarzy<m->rezultat.wynik.gole_gosci){
            m->rezultat.wynik.rezultat_gospodarzy=PRZEGRANA;
        }
        else{
            m->rezultat.wynik.rezultat_gospodarzy=REMIS;
        }

        m->stan=ROZEGRANY;
        printf("Wynik meczu: %s %d:%d %s\n\n",m->gospodarze->nazwa,m->rezultat.wynik.gole_gospodarzy,m->rezultat.wynik.gole_gosci,m->goscie->nazwa);
        break;
    case 2:
        m->stan=ODWOLANY;
        printf("Podaj powod odwolania meczu: ");
        scanf(" %49[^\n]",m->rezultat.powod_odwolania);
        printf("Mecz %s vs %s zostal odwolany. Powod: %s\n\n",m->gospodarze->nazwa,m->goscie->nazwa,m->rezultat.powod_odwolania);
        break;
    }
}

int main(){
    srand((unsigned int)time(NULL));
    struct Pilkarz baza_pilkarzy[20];
    struct Druzyna baza_druzyn[4];
    struct Mecz baza_meczow[6];
    struct Liga liga={0};
    int l_pilkarzy=0;
    int l_druzyn=0;
    int l_meczow=0;
    int wybor;
    while(1){
        printf("Wpisz pilkarza [1]\n");
        printf("Edytuj dane pilkarza [2]\n");
        printf("Usun pilkarza z bazy [3]\n");
        printf("Wpisz druzyne [4]\n");
        printf("Dodaj pilkarza do druzyny [5]\n");
        printf("Usun pilkarza z druzyny [6]\n");
        printf("Zaplanuj mecz [7]\n");
        printf("Rozegraj mecz [8]\n");
        printf("Utworz lige i wygeneruj rozgrywki[9]\n");
        printf("Rozegraj mecz ligowy [10]\n");
        printf("Wyswietl terminarz i wyniki ligi [11]\n");
        printf("Wyjdz [0]\n");

        printf("Twoj wybor: ");
        scanf("%d",&wybor);
        printf("\n");

        switch (wybor)
        {
        case 1:
            if(l_pilkarzy<20){
                dane_pilkarz(&baza_pilkarzy[l_pilkarzy],l_pilkarzy+1);
                l_pilkarzy++;
            }
            else{
                printf("Wpisano maksymalna liczbe pilkarzy!\n");
            }
            break;
        case 2:
            edytuj_dane_pilkarza(baza_pilkarzy,l_pilkarzy,baza_druzyn,l_druzyn);
            break;
        case 3: 
            usun_z_bazy(baza_pilkarzy,&l_pilkarzy);
            break;
        case 4:
            if(l_druzyn<4){
                dane_druzyna(&baza_druzyn[l_druzyn],l_druzyn+1);
                l_druzyn++;
            }
            else{
                printf("Wpisano maksymalna liczbe druzyn!\n");
            }
            break;
        case 5:
            dodaj_do_druzyny(baza_druzyn, l_druzyn, baza_pilkarzy, l_pilkarzy);
            break;
        case 6:
            usun_z_druzyny(baza_druzyn,l_druzyn,baza_pilkarzy,l_pilkarzy);
            break;
        case 7:
            plan_mecz(baza_meczow,&l_meczow,baza_druzyn,l_druzyn);
            break;
        case 8:
            rozegraj_mecz(baza_meczow,l_meczow);
            break;
        case 9:
            Liga(&liga,baza_druzyn,l_druzyn);
            break;
        case 10:
            rozegraj_mecz(liga.mecze,liga.liczba_meczow);
            break;
        case 11:
            wyswietl_lige(&liga);
            break;
        case 0:
            return 0;
        }
    }
}