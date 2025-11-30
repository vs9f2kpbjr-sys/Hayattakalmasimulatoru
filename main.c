#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    char komut;
    int saglik = 100;
    int enerji = 100;
    int yemek = 0;
    int siginakVar = 0;
    int oyunBitti = 0;

    /* Rastgelelik için seed */
    srand((unsigned int)time(NULL));

    printf("=== HAYATTA KALMA SIMULATORU ===\n");
    printf("Komutlar:\n");
    printf("A = Avlan\n");
    printf("S = Siginak ara\n");
    printf("R = Dinlen\n");
    printf("E = Envanteri goster\n");
    printf("F = Tehlike dalgasi (for dongusu)\n");
    printf("P = Sifreli ilerleme (do-while)\n");
    printf("X = Cikis\n");

    /* Ana komut dinleme dongusu (do-while) */
    do {
        printf("\n--- DURUM ---\n");
        printf("Saglik: %d | Enerji: %d | Yemek: %d | Siginak: %s\n",
               saglik, enerji, yemek, siginakVar ? "Var" : "Yok");

        printf("\nKomut giriniz (A/S/R/E/F/P/X): ");
        if (scanf(" %c", &komut) != 1) {
            printf("Gecersiz giris. Simulasyon sonlandiriliyor.\n");
            break;
        }

        switch (komut) {
            case 'A':
            case 'a': {
                /* AVLAM KOMUTU:
                   - Enerji azalacak (aritmetik)
                   - Yemek bulma / yaralanma sansi mantiksal operatorlerle */
                int sans;

                if (enerji < 10) {
                    printf("Avlanmak icin yeterli enerjin yok!\n");
                    break;
                }

                enerji -= 10;
                if (enerji < 0) {
                    enerji = 0;
                }

                printf("Ormana avlanmaya gittin...\n");

                sans = rand() % 100;  /* 0-99 arasi */

                /* Mantiksal operator ornegi: hem enerji hem saglik iyi ise sans artar */
                if (enerji > 50 && saglik > 60) {
                    sans += 10;  /* avantaj */
                }

                if (sans < 40) {
                    yemek++;
                    printf("Basarili av! Bir yemek buldun. Toplam yemek: %d\n", yemek);
                } else if (sans < 75) {
                    int zarar = 15;
                    saglik -= zarar;
                    if (saglik < 0) {
                        saglik = 0;
                    }
                    printf("Av basarisiz. Yaralandin! %d saglik kaybettin.\n", zarar);
                } else {
                    printf("Hicbir sey bulamadan geri dondun.\n");
                }
                break;
            }

            case 'S':
            case 's': {
                /* SIGINAK KOMUTU:
                   - Mantiksal operatorler && ve || ile kosullar
                   - saglik, enerji, yemek durumuna gore siginak bulma ihtimali */
                int kosul1 = (enerji > 40 && saglik > 50);
                int kosul2 = (yemek >= 1 || siginakVar);

                printf("Cevrede siginak ariyorsun...\n");

                if (kosul1 || kosul2) {
                    if (!siginakVar) {
                        siginakVar = 1;
                        printf("Bir siginak buldun! Artik geceleri daha guvendesin.\n");
                    } else {
                        printf("Zaten bir siginagin var, onu guclendirdin.\n");
                    }
                } else {
                    printf("Siginak bulamadın. Hava daha da kotulesiyor.\n");
                    /* Siginak bulamamak biraz saglik dusurebilir */
                    saglik -= 5;
                    if (saglik < 0) {
                        saglik = 0;
                    }
                }

                enerji -= 5;
                if (enerji < 0) {
                    enerji = 0;
                }
                break;
            }

            case 'R':
            case 'r': {
                /* DINLEN KOMUTU:
                   - Enerji artar, saglik kontrol edilir */
                printf("Dinleniyorsun...\n");

                if (yemek > 0) {
                    yemek--;
                    enerji += 20;
                    printf("Bir yemek yedin ve dinlendin. Enerjin artti.\n");
                } else {
                    enerji += 10;
                    printf("Yemek yok ama biraz dinleniyorsun. Enerjin az da olsa artti.\n");
                }

                if (enerji > 100) {
                    enerji = 100;
                }

                /* Enerji belli seviyenin uzerindeyse saglik da toparlanir */
                if (enerji > 50 && saglik < 100) {
                    saglik += 10;
                    if (saglik > 100) {
                        saglik = 100;
                    }
                    printf("Sagligin biraz düzeldi.\n");
                }

                break;
            }

            case 'E':
            case 'e': {
                /* ENVANTER GORUNTULEME */
                printf("\n=== ENVANTER ===\n");
                printf("Saglik : %d\n", saglik);
                printf("Enerji : %d\n", enerji);
                printf("Yemek  : %d\n", yemek);
                printf("Siginak: %s\n", siginakVar ? "Var" : "Yok");
                printf("=================\n");
                break;
            }

            case 'F':
            case 'f': {
                /* FOR DONGUSU ILE TEHLIKE DALGASI */
                int tur;
                printf("Bolgede tehlike dalgasi basliyor!\n");

                for (tur = 1; tur <= 5; tur++) {
                    int olay = rand() % 3; /* 0,1,2 */

                    printf("\nTehlike turu %d:\n", tur);

                    if (olay == 0) {
                        int kayip = 10;
                        /* Siginak varsa zarar azalir */
                        if (siginakVar) {
                            kayip = 5;
                        }
                        saglik -= kayip;
                        if (saglik < 0) {
                            saglik = 0;
                        }
                        printf("Canavar saldirisi! %d saglik kaybettin.\n", kayip);
                    } else if (olay == 1) {
                        int kayip = 8;
                        enerji -= kayip;
                        if (enerji < 0) {
                            enerji = 0;
                        }
                        printf("Kacinirken yoruldun! %d enerji kaybettin.\n", kayip);
                    } else {
                        printf("Bu turde tehlikeden ustalikla kacmayi basardin!\n");
                    }

                    if (saglik <= 0 || enerji <= 0) {
                        printf("Tehlike dalgasi seni bitirdi!\n");
                        oyunBitti = 1;
                        break;
                    }
                }

                printf("\nTehlike dalgasi sona erdi.\n");
                break;
            }

            case 'P':
            case 'p': {
                /* DO-WHILE ILE SIFRELI GECIS */
                char sifre = 'K';
                char tahmin;

                printf("Sifreli bir kapinin onundesin. Dogru karakteri bulman gerekiyor.\n");

                /* Dogru karakter girilene kadar devam eden do-while dongusu */
                do {
                    printf("Karakter gir (ipucu: A-Z arasinda bir harf): ");
                    if (scanf(" %c", &tahmin) != 1) {
                        printf("Gecersiz giris. Simulasyon sonlandiriliyor.\n");
                        oyunBitti = 1;
                        break;
                    }

                    if (tahmin != sifre) {
                        printf("Yanlis! Tekrar dene.\n");
                    }
                } while (!oyunBitti && tahmin != sifre);

                if (oyunBitti) {
                    break;
                }

                printf("Dogru sifre! Engeli gectin ve ilerledin.\n");
                break;
            }

            case 'X':
            case 'x':
                printf("Simulasyondan ciktin. Oyun sonlandiriliyor.\n");
                oyunBitti = 1;
                break;

            default:
                printf("Gecersiz komut girdin. Lutfen A, S, R, E, F, P veya X kullan.\n");
                break;
        }

        /* Her komuttan sonra saglik/enerji sifirsa oyun bitiyor */
        if (!oyunBitti) {
            if (saglik <= 0) {
                printf("\nSagligin tükendi. Karakterin oldu.\n");
                oyunBitti = 1;
            } else if (enerji <= 0) {
                printf("\nEnerjin bitti. Hareket edemiyorsun.\n");
                oyunBitti = 1;
            }
        }

    } while (!oyunBitti);

    printf("\n=== OYUN BITTI ===\n");
    return 0;
}

