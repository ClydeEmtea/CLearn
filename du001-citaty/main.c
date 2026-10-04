#include <stdio.h>
#include <stdlib.h>

int main(int argc, char * argv []) {
    int vstup;
    char c;
    printf("ml' nob:\n");
    int scan = scanf(" %d%c", &vstup, &c);
    if (scan == 0 || scan == EOF) {
        printf("Neh mi'\n");

        return 1;
    }
    if (scan != 2 || c != '\n') {
        printf("bIjatlh 'e' yImev\n");

        int dummy;
        while ((dummy=getchar()) != '\n' && dummy != EOF) {

        }
        return 1;
    }

    if (vstup < 0 || vstup > 8) {
        printf("Qih mi' %d\n", vstup);
        return 1;
    }

    printf("Qapla'\n");

    switch (vstup)
    {
    case 0:
        printf("noH QapmeH wo' Qaw'lu'chugh yay chavbe'lu' 'ej wo' choqmeH may' DoHlu'chugh lujbe'lu'.\n");
        break;
    case 1:
        printf("bortaS bIr jablu'DI' reH QaQqu' nay'.\n");
        break;
    case 2:
        printf("Qu' buSHa'chugh SuvwI', batlhHa' vangchugh, qoj matlhHa'chugh, pagh ghaH SuvwI''e'.\n");
        break;
    case 3:
        printf("bISeH'eghlaH'be'chugh latlh Dara'laH'be'.\n");
        break;
    case 4:
        printf("qaStaHvIS wa' ram loS SaD Hugh SIjlaH qetbogh loD.\n");
        break;
    case 5:
        printf("Suvlu'taHvIS yapbe' HoS neH.\n");
        break;
    case 6:
        printf("Ha'DIbaH DaSop 'e' DaHechbe'chugh yIHoHQo'.\n");
        break;
    case 7:
        printf("Heghlu'meH QaQ jajvam.\n");
        break;
    case 8:
        printf("leghlaHchu'be'chugh mIn lo'laHbe' taj jej.\n");
        break;
    
    default:
        break;
    }


    return 0;
}