#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int no;
    float vize;
    float final;
    float ortalama;
} Ogrenci;

int main() {
    FILE *fp;
    Ogrenci ogrenciler[100];
    int count = 0;
    float sinifOrt = 0;

    fp = fopen("ogrenci.dat", "r");
    if (fp == NULL) {
        printf("ogrenci.dat dosyasi acilamadi!\n");
        return 1;
    }

    while (fscanf(fp, "%d %f %f",
                  &ogrenciler[count].no,
                  &ogrenciler[count].vize,
                  &ogrenciler[count].final) != EOF) {

        ogrenciler[count].ortalama =
                ogrenciler[count].vize * 0.4 +
                ogrenciler[count].final * 0.6;

        sinifOrt += ogrenciler[count].ortalama;
        count++;
    }

    fclose(fp);

    sinifOrt /= count;

    int enYakinIndex = 0;
    float minFark = fabs(ogrenciler[0].ortalama - sinifOrt);

    for (int i = 1; i < count; i++) {
        float fark = fabs(ogrenciler[i].ortalama - sinifOrt);
        if (fark < minFark) {
            minFark = fark;
            enYakinIndex = i;
        }
    }

    printf("Ogrencilerin sinif ortalamasi : %.2f\n\n", sinifOrt);
    printf("Ortalamaya en yakin olan ogrencinin\n");
    printf("no\t\tvize\tfinal\tortalama\n");
    printf("----------------------------------------\n");
    printf("%d\t%.0f\t%.0f\t%.2f\n",
           ogrenciler[enYakinIndex].no,
           ogrenciler[enYakinIndex].vize,
           ogrenciler[enYakinIndex].final,
           ogrenciler[enYakinIndex].ortalama);

    return 0;
}
