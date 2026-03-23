#include <stdio.h>
#define MAX 100
#include <string.h>

#define CARDS 13

struct hand{
    char H1[CARDS];
    char H2[CARDS];
};

int readFromInput(struct hand A[]){

    int N;
    scanf("%d", &N);
    for(int j=0; j<N; j++){
        for(int i=0; i<CARDS; i++){
            scanf(" %c%c", &A[j].H1[i], &A[j].H2[i]);
        }
    }
    return N;

}

void printHand(struct hand a){
    char SP[CARDS];
    char HE[CARDS];
    char DI[CARDS];
    char CL[CARDS];

    int s=0, h=0, d=0, c=0;

    for(int i=0; i<CARDS; i++){
        if(a.H2[i]=='S'){
            SP[s]= a.H1[i];
            s++;
        }
        else if(a.H2[i]=='H'){
            HE[h]= a.H1[i];
            h++;
        }
        else if(a.H2[i]=='D'){
            DI[d]= a.H1[i];
            d++;
        }
        else if(a.H2[i]=='C'){
            CL[c]= a.H1[i];
            c++;
        }
    }


    printf("SPADES:   ");
    for(int j=0; j<s; j++){
        printf("%c ", SP[j]);
    }
    printf("\nHEARTS:   ");
    for(int j=0; j<h; j++){
        printf("%c ", HE[j]);
    }
    printf("\nDIAMONDS: ");
    for(int j=0; j<d; j++){
        printf("%c ", DI[j]);
    }
    printf("\nCLUBS:    ");
    for(int j=0; j<c; j++){
        printf("%c ", CL[j]);
    }
    printf("\n");
}

bool balanced(struct hand a){
    char SP[CARDS];
    char HE[CARDS];
    char DI[CARDS];
    char CL[CARDS];

    int s=0, h=0, d=0, c=0;

    for(int i=0; i<CARDS; i++){
        if(a.H2[i]=='S'){
            SP[s]= a.H1[i];
            s++;
        }
        else if(a.H2[i]=='H'){
            HE[h]= a.H1[i];
            h++;
        }
        else if(a.H2[i]=='D'){
            DI[d]= a.H1[i];
            d++;
        }
        else if(a.H2[i]=='C'){
            CL[c]= a.H1[i];
            c++;
        }
    }

    if(s>=2 && h>=2 && d>=2 && c>=2){
        if( (s==2 && h!=2 && d!=2 && c!=2) || (s!=2 && h==2 && d!=2 && c!=2) || (s!=2 && h!=2 && d==2 && c!=2) || (s!=2 && h!=2 && d!=2 && c==2) || (s!=2 && h!=2 && d!=2 && c!=2))
            return true;
        else
            return false;
    }
    else
        return false;

}

int hcp(struct hand a){
    int aon=0, kon=0, qon=0, jon=0;
    for(int j=0; j<CARDS; j++){
        if(a.H1[j]=='A')
            aon+=4;
        else if(a.H1[j]=='K')
            kon+=3;
        else if(a.H1[j]=='Q')
            qon+=2;
        else if(a.H1[j]=='J')
            jon+=1;
    }
    int on= aon + kon + qon + jon;
    return on;
}

int declarer(struct hand a){

    int s=0, h=0, d=0, c=0;

    for(int i=0; i<CARDS; i++){
        if(a.H2[i]=='S'){

            s++;
        }
        else if(a.H2[i]=='H'){

            h++;
        }
        else if(a.H2[i]=='D'){

            d++;
        }
        else if(a.H2[i]=='C'){

            c++;
        }
    }
    int kat=0;
    if(s>=5)
        kat= kat+(s-4);
    if(h>=5)
        kat= kat+(h-4);
    if(d>=5)
        kat= kat+(d-4);
    if(c>=5)
        kat= kat+(c-4);
    return kat;
}

void response(struct hand a){
    int s=0, h=0, d=0, c=0;

    for(int i=0; i<CARDS; i++){
        if(a.H2[i]=='S'){

            s++;
        }
        else if(a.H2[i]=='H'){

            h++;
        }
        else if(a.H2[i]=='D'){

            d++;
        }
        else if(a.H2[i]=='C'){

            c++;
        }
    }
    if(hcp(a)>=15 && hcp(a)<=17 && balanced(a))
        printf("1NT\n");
    else if(hcp(a)>=20 && hcp(a)<=21 && balanced(a))
        printf("2NT\n");
    else if(hcp(a)>=22)
        printf("2 CLUBS\n");
    else if(hcp(a)<22 && (hcp(a)+declarer(a))>=13){
        if(s>=5 && h<=5)
            printf("1 SPADES\n");
        else if(h>=5 && s<h)
            printf("1 HEARTS\n");
        else if(d>=4 && s<5 && h<5 && c<5)
            printf("1 DIAMONDS\n");
        else if(s<5 && h<5 && d<4)
            printf("1 CLUBS\n");
    }
    else if((hcp(a)+declarer(a))<13)
        printf("PASS\n");
}

int readFromFile(struct hand A[]) {
    char fn[100];
    scanf("%s", fn);

    FILE *file = fopen(fn, "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 0;
    }

    int N;
    fscanf(file, "%d", &N);

    for (int j = 0; j < N; j++) {
        for (int i = 0; i < CARDS; i++) {
            fscanf(file, " %c%c", &A[j].H1[i], &A[j].H2[i]);
        }
    }

    fclose(file);
    return N;
}


void saveData(struct hand A[], int N) {
    char fn[100];
    scanf("%s", fn);

    FILE *file = fopen(fn, "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    for (int j = 0; j < N; j++) {
        fprintf(file, "SPADES:   ");
        for (int i = 0; i < CARDS; i++) {
            if (A[j].H2[i] == 'S') {
                fprintf(file, "%c ", A[j].H1[i]);
            }
        }
        fprintf(file, "\nHEARTS:   ");
        for (int i = 0; i < CARDS; i++) {
            if (A[j].H2[i] == 'H') {
                fprintf(file, "%c ", A[j].H1[i]);
            }
        }
        fprintf(file, "\nDIAMONDS: ");
        for (int i = 0; i < CARDS; i++) {
            if (A[j].H2[i] == 'D') {
                fprintf(file, "%c ", A[j].H1[i]);
            }
        }
        fprintf(file, "\nCLUBS:    ");
        for (int i = 0; i < CARDS; i++) {
            if (A[j].H2[i] == 'C') {
                fprintf(file, "%c ", A[j].H1[i]);
            }
        }
        fprintf(file, "\n\n");
    }

    fclose(file);
}
