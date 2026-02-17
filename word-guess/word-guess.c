#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* =================================================
   CONFIGURATION
   ================================================= */
#define MAX_LEN 50

/* =================================================
   WORD BANK
   ================================================= */
const char *daftarKata[] = {
    /* Teknologi */
    "ALGORITMA", "PROGRAM", "INTERNET", "DATABASE", "VARIABLE",
    "KOMPUTER", "KEYBOARD", "MONITOR", "SOFTWARE", "HARDWARE",
    "JARINGAN", "WEBSITE", "APLIKASI", "PROCESSOR", "MEMORY",

    /* Buah & Alam */
    "MANGGA", "DURIAN", "RAMBUTAN", "MATAHARI", "SAMUDRA",
    "GUNUNG", "PELANGI", "ANGGREK", "KANCIL", "HARIMAU",

    /* Kata Umum */
    "MENULIS", "MEMBACA", "BERLARI", "TERTAWA", "BAHAGIA",
    "CERMIN", "JENDELA", "LEMARI", "TELEPON", "KEMEJA",
    "SEPATU", "DOMPET", "PAYUNG", "CANGKIR", "PIRING",

    /* Profesi & Tempat */
    "DOKTER", "INSINYUR", "POLISI", "SEKOLAH", "KANTOR",
    "RUMAH", "BANDARA", "STASIUN", "PASAR", "BIOSKOP"
};

const int TOTAL_KATA = sizeof(daftarKata) / sizeof(daftarKata[0]);

/* =================================================
   STRING UTILITIES
   ================================================= */
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

/* =================================================
   SHUFFLING LOGIC
   ================================================= */
void acakHuruf(char *kata, char *hasil) {
    strcpy(hasil, kata);
    int n = strlen(hasil);

    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = hasil[i];
        hasil[i] = hasil[j];
        hasil[j] = temp;
    }
}

void acakUrutanSoal(int *array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

/* =================================================
   MAIN GAME LOOP
   ================================================= */
int main() {
    char kataAsli[MAX_LEN];
    char kataAcak[MAX_LEN];
    char tebakan[MAX_LEN];
    char mainLagi;

    int skor = 0;
    int indexCounter = 0;

    /* Alokasi urutan soal agar tidak ada pengulangan */
    int *urutanSoal = (int *)malloc(TOTAL_KATA * sizeof(int));

    srand(time(NULL));

    for (int i = 0; i < TOTAL_KATA; i++) {
        urutanSoal[i] = i;
    }

    acakUrutanSoal(urutanSoal, TOTAL_KATA);

    /* UI Header */
    printf("======================================\n");
    printf("   GAME TEBAK KATA (ANTI-REPEAT)       \n");
    printf("   Total Kata Tersedia: %d Kata        \n", TOTAL_KATA);
    printf("======================================\n");

    do {
        if (indexCounter >= TOTAL_KATA) {
            printf("\nSelamat! Semua kata telah diselesaikan.\n");
            break;
        }

        int indexKata = urutanSoal[indexCounter];
        strcpy(kataAsli, daftarKata[indexKata]);
        indexCounter++;

        do {
            acakHuruf(kataAsli, kataAcak);
        } while (strcmp(kataAsli, kataAcak) == 0 && strlen(kataAsli) > 1);

        printf("\n[Soal ke-%d] Kata: %s\n", indexCounter, kataAcak);
        printf("Tebakan Anda: ");
        scanf("%s", tebakan);

        toUpperCase(tebakan);

        if (strcmp(tebakan, kataAsli) == 0) {
            printf("BENAR! (+10 Poin)\n");
            skor += 10;
        } else {
            printf("SALAH! Jawabannya: %s\n", kataAsli);
        }

        printf("Skor Total: %d\n", skor);

        if (indexCounter < TOTAL_KATA) {
            printf("\nLanjut main? (y/n): ");
            scanf(" %c", &mainLagi);
        }

    } while ((mainLagi == 'y' || mainLagi == 'Y') &&
             indexCounter < TOTAL_KATA);

    printf("\n======================================\n");
    printf("Permainan Selesai. Skor Akhir: %d\n", skor);
    printf("======================================\n");

    free(urutanSoal);
    return 0;
}
