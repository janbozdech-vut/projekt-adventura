#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define SEPARATOR "============================================================================\n"
#define HLINE     "----------------------------------------------------------------------------\n"

/* --- STRUKTURY A NASTAVENI --- */

typedef struct {
    char jmeno[50];
    int sila;           // Valecnik
    int inteligence;    // Mag
    int obratnost;      // Zlodej
    int zdravi;
    // Inventar (1 = mam, 0 = nemam)
    int ma_pacidlo;
    int zna_heslo;
    int ma_klic;       // Klic otevirajici cestu v Krypte
    int ma_lektvar;    // Lecivy lektvar
} Hrac;

/* Vycisti vstup */
void vycistit_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* Funkce pro prvocisla (bonus) */
int je_prvocislo(int n) {
    if (n <= 1) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (int i = 3; i <= sqrt((double)n); i += 2) {
        if (n % i == 0) return 0;
    }
    return 1;
}

/* --- VYKRESLENI MAPY (ASCII) --- */
void vykresli_mapu(int loc) {
    const char* m10 = (loc == 10) ? "[JA]" : "[  ]";
    const char* m9 = (loc == 9) ? "[JA]" : "[  ]";
    const char* m8 = (loc == 8) ? "[JA]" : "[  ]";
    const char* m6 = (loc == 6) ? "[JA]" : "[  ]";
    const char* m5 = (loc == 5) ? "[JA]" : "[  ]";
    const char* m4 = (loc == 4) ? "[JA]" : "[  ]";
    const char* m3 = (loc == 3) ? "[JA]" : "[  ]";
    const char* m2 = (loc == 2) ? "[JA]" : "[  ]";
    const char* m1 = (loc == 1) ? "[JA]" : "[  ]";
    const char* m0 = (loc == 0) ? "[JA]" : "[  ]";

    printf("\n============== NOVA MAPA HRADU ==============\n");
    printf("                                  \n");
    printf("                             Pokladnice %s     \n", m10);
    printf("                                  ||               \n");
    printf("                                Chram %s           \n", m9);
    printf("                                  ||               \n");
    printf("                               Jeskyne %s          \n", m8);
    printf("                                  ||               \n");
    printf(" Dilna %s --- Nadvori %s --- Krypta %s\n", m5, m2, m6);
    printf("                /   ||    \\       \n");
    printf("   Zbrojnice %s   ||    Knihovna %s  \n", m3, m4);
    printf("                    ||              \n");
    printf("                 Brana %s           \n", m1);
    printf("                    ||              \n");
    printf("                  Les %s            \n", m0);
    printf("\n=============================================\n");
}

/* --- HLAVNÍ PROGRAM --- */
int main() {
    srand(time(0));

    Hrac hrac;
    int aktualni_lokace = 0;
    int hra_bezi = 1;
    int volba = 0;
    int lektvar_napoprvni = 0;

    // --- TVORBA POSTAVY A STATISTIKY ---
    printf("\n########################################\n");
    printf("#        HROBKA ZTRACENEHO KRALE       #\n");
    printf("########################################\n\n\n");

    printf(SEPARATOR);
    printf("| Kniha Vendelova - Prastary Svitek |\n");
    printf(SEPARATOR);
    printf("*Zde zacina Kniha Vendelova, zaznamenana pred veky mistry pisari,*\n");
    printf("*uchovavajici tajemstvi Hradu Kamen, dila krale Vendela Spravedliveho.*\n");
    printf(HLINE);

    printf("\nStiskni Enter...");
    getchar();

    printf("\n\n");
    printf(SEPARATOR);
    printf("| KAPITOLA I. O SMUTKU KAMENNE PEVNOSTI |\n");
    printf(SEPARATOR);
    printf("V hlubokem zapadnim kraji, kde stromy objimaji stiny a Mesic se boji\n");
    printf("nahlednout dolu, stoji **Hrad Kamen**. Ne stara, ale *prastara* je tato\n");
    printf("pevnost, postavena na mistech, kde Zeme dychala magii.\n\n");

    printf("Jeho zakladatel, **Vendel III. Spravedlivy**, byl valecnik i alchymista,\n");
    printf("jehoz srdce plane pro **Vecnost**. Vystavel **Knihovnu** a **Dilnu**\n");
    printf("a jeho **Pokladnice** byla naplnena klicem k vecne prosperite rise.\n\n");

    printf("\nStiskni Enter...");
    getchar();

    printf("\n\n");
    printf(HLINE);
    printf(">> VESTBA A ZMIZENI <<\n");
    printf(HLINE);
    printf("V predvecer steho roku jeho vlady se naplnila **Vestba**:\n");
    printf("„Krali, stanes se strazcem sveho dila, Odejdi tam, kde te svetlo nenajde.“\n");
    printf("A tak Vendel odesel do svych **Krypt**, aby se stal **Duchem Strazcem**.\n\n");

    printf("Hrad se ponoril do tmy, jeho ochrana se stala **Kletbou** a **Temny Les**\n");
    printf("jej pohltil, odriznuty od veskereho sveta.\n");

    printf("\n\n");
    printf("Zadej sve jmeno: ");
    scanf("%49s", hrac.jmeno); 
    vycistit_buffer();

    printf("\n\n");
    printf(SEPARATOR);
    printf("| KAPITOLA II. O TRECH CESTACH POUTNIKA |\n");
    printf(SEPARATOR);
    printf("Nyni uplynulo sto let. Osud jen ceka na novou ruku, ktera uchopi jeho nit.\n");
    printf("Tou rukou jsi **Ty, %s**, statecny poutniku, vabenny *Zlatem, Vedenim ci Cti*.\n\n", hrac.jmeno);


    printf("\n\n");
    printf(">> TVUJ OSUD A TVA VOLBA <<\n");
    printf(HLINE);
    printf("1. VALECNIK (Sila): Hleda **Cest**. Spoleha na svou **Silu** a odvahu.\n");
    printf("2. MAG (Inteligence): Hleda **Pravdu**. Spoleha na svou **Inteligenci** a logiku.\n");
    printf("3. ZLODEJ (Obratnost): Hleda **Poklad**. Spoleha na svou **Obratnost** a skryte cesty.\n");
    printf(HLINE);
    scanf("%d", &volba); vycistit_buffer();




    if (volba == 1) { hrac.sila = 20; hrac.inteligence = 10; hrac.obratnost = 5; }
    else if (volba == 2) { hrac.sila = 5; hrac.inteligence = 20; hrac.obratnost = 10; }
    else if (volba == 3) { hrac.sila = 10; hrac.inteligence = 5; hrac.obratnost = 20; }
    else {
        printf("Ses pleb.\n");
        hrac.sila = 1; hrac.inteligence = 0; hrac.obratnost = 1;
	}

    hrac.zdravi = 100;
    hrac.ma_pacidlo = 0;
    hrac.zna_heslo = 0;
    hrac.ma_klic = 0;
    hrac.ma_lektvar = 0;

    printf("\n\n");
    printf(SEPARATOR);
    printf("| KAPITOLA III. PRUCHOD ZKOUSKAMI VENDELOVYMI |\n");
    printf(SEPARATOR);
    printf("Hrad Kamen je sled ritualnich zkousek. Musis projit komnatami Zvedeni,\n");
    printf("Sily a Odvahy, abys ziskal narok na Kralovsky Poklad.\n\n");

    printf("\n\n");
    printf("\nHra zacina... Temnota hradu te objima.\n");

    // --- HLAVNÍ SMYČKA ---
    while (hra_bezi && hrac.zdravi > 0) {

        vykresli_mapu(aktualni_lokace);

        printf("\nSTAV: ZDR: %d/100 | S: %d, I: %d, O: %d | Inv: %s%s%s%s\n",
            hrac.zdravi, hrac.sila, hrac.inteligence, hrac.obratnost,
            hrac.ma_pacidlo ? "[Pacidlo] " : "",
            hrac.zna_heslo ? "[Heslo] " : "",
            hrac.ma_klic ? "[Klic] " : "",
            hrac.ma_lektvar ? "[Lektvar] " : "");
        printf("----------------------------------------------------------------\n");

        switch (aktualni_lokace) {

            /* === 0. TEMNÝ LES === */
        case 0: {
            printf("[LOKACE: Temny les]\n");
            printf("Stromy se tyci nad tebou, vzduch je tezky a vlhky. Vidis jen cestu k hradu.\n");
            printf("1) Jit k masivni brane (SEVER)\n2) Prohledat krovi\n3) Odpocivat (Risk)\n4) Pouzit lecivy lektvar\nVolba: ");
            scanf("%d", &volba); vycistit_buffer();

            if (volba == 1) aktualni_lokace = 1;
            else if (volba == 2) printf(">> Nic zajimaveho, jen tma a pavuciny.\n");
            else if (volba == 3) {
                if (rand() % 10 < 2) {
                    printf(">> Napadl te vlk! (-10 ZDR).\n");
                    hrac.zdravi -= 10;
                }
                else printf(">> Odpocinek neprinesl zadne vysledky.\n");
            }
            else if (volba == 4) {
                if (hrac.ma_lektvar) {
                    hrac.zdravi += 20;
                    if (hrac.zdravi > 100) hrac.zdravi = 100;
                    hrac.ma_lektvar = 0;
                    printf(">> Vypil jsi lektvar. Citis se lepe (+20 ZDR).\n");
                }
                else printf(">> Nemas zadny lektvar!\n");
            }
            break;
        }

              /* === 1. HRADNÍ BRÁNA === */
        case 1: {
            printf("[LOKACE: Hradni Brana]\n");
            printf("Obrovska kovana brana. Mechanismus se zda opotrebovany, ale robustni.\n");
            printf("1) Zadat kod (Hadanka: 5 * 5 - 5)\n2) Zkusit branu vyrazit (SILA)\n3) Zkontrolovat mechanismus (Obratnost)\n4) Zpet do lesa (JIH)\nVolba: ");
            scanf("%d", &volba); vycistit_buffer();

            if (volba == 1) {
                int k; printf("Kod: "); scanf("%d", &k); vycistit_buffer();
                if (k == 20) { printf(">> Brana se otevrira s hromovym rachotem.\n"); aktualni_lokace = 2; }
                else printf(">> Zamek se nepohne.\n");
            }
            else if (volba == 2) {
                if (hrac.sila >= 15) { printf(">> Tva sila je obrovska! Brana praskla a sesunula se.\n"); aktualni_lokace = 2; }
                else { printf(">> Bolestive ses zranil (-15 ZDR).\n"); hrac.zdravi -= 15; }
            }
            else if (volba == 3) {
                if (hrac.obratnost >= 15) {
                    printf(">> Jako Zlodej jsi objevil skryty pant. Brana se lehce otevre.\n"); aktualni_lokace = 2;
                }
                else printf(">> Nic neobvykleho nevidis.\n");
            }
            else if (volba == 4) aktualni_lokace = 0;
            break;
        }

              /* === 2. NÁDVOŘÍ (HUB) === */
        case 2: {
            printf("[LOKACE: Nadvori]\n");
            printf("Jsi obklopen znicenymi hradbami. Stoji tu socha rytire a vede odsud tri cesty.\n");
            printf("1) Jit do Zbrojnice (ZAPAD)\n2) Jit do Knihovny (VYCHOD)\n3) Jit do Alchymisticke dilny (SEVEROZAPAD)\n4) Jit do Stare krypty (SEVEROVYCHOD)\n5) Prohledat sochu rytire\n6) Zpet k brane\nVolba: ");
            scanf("%d", &volba); vycistit_buffer();

            if (volba == 1) aktualni_lokace = 3;
            else if (volba == 2) aktualni_lokace = 4;
            else if (volba == 3) aktualni_lokace = 5;
            else if (volba == 4) aktualni_lokace = 6;
            else if (volba == 5) printf(">> Socha je jen obycejny kamen. Nic se nedeje.\n");
            else if (volba == 6) aktualni_lokace = 1;
            break;
        }

              /* === 3. ZBROJNICE (Rada cisel) === */
        case 3: {
            printf("[LOKACE: Zbrojnice]\n");
            printf("V mistnosti voni rez a krev. Stojany se zbranemi jsou prazdne, krome jedne zamcene truhly.\n");

            if (hrac.ma_pacidlo) {
                printf("Truhla je prazdna. Vracis se na nadvori.\n");
                aktualni_lokace = 2;
                break;
            }

            printf("1) Zadat kod truhly (Rada: 1, 3, 6, 10, 15... ?)\n2) Zkusit truhlu vyrvat (Sila)\n3) Prozkoumat zbroj\n4) Zpet na nadvori\nVolba: ");
            scanf("%d", &volba); vycistit_buffer();

            if (volba == 1) {
                int k; printf("Dopln cislo: "); scanf("%d", &k); vycistit_buffer();
                if (k == 21) {
                    printf(">> Truhla se otevrela! Ziskal jsi mohutne PACIDLO.\n");
                    hrac.ma_pacidlo = 1;
                }
                else printf(">> Zamek nereaguje.\n");
            }
            else if (volba == 2) {
                if (hrac.sila >= 20) {
                    printf(">> S obrovskou silou jsi truhlu roztrhl! Mas PACIDLO.\n");
                    hrac.ma_pacidlo = 1;
                }
                else printf(">> Truhla je prilis pevna.\n");
            }
            else if (volba == 3) printf(">> Vypada to jen jako stary srot.\n");
            else if (volba == 4) aktualni_lokace = 2;

            break;
        }

              /* === 4. KNIHOVNA (Rok / Inteligence) === */
        case 4: {
            printf("[LOKACE: Knihovna]\n");
            printf("Tady panuje ticho, jen prach se vznasi ve svetle. Vidis knihovnicku s heslem.\n");

            if (hrac.zna_heslo) {
                printf("Heslo uz znas. Vracis se na nadvori.\n");
                aktualni_lokace = 2;
                break;
            }

            printf("1) Zadat rok (Rok objeveni Ameriky)\n2) Pouzit inteligenci (Mag)\n3) Prohledat regaly (Napoveda)\n4) Zpet na nadvori\nVolba: ");
            scanf("%d", &volba); vycistit_buffer();

            if (volba == 1) {
                int k; printf("Zadej rok: "); scanf("%d", &k); vycistit_buffer();
                if (k == 1492) { printf(">> Odemyka se! Znas tajne HESLO: 'ALOHOMORA'.\n"); hrac.zna_heslo = 1; }
                else printf(">> Neznamy rok.\n");
            }
            else if (volba == 2) {
                if (hrac.inteligence >= 15) {
                    printf(">> Diky znalostem jsi uhodl kod! Znas HESLO.\n");
                    hrac.zna_heslo = 1;
                }
                else printf(">> Tve znalosti historie jsou slabe.\n");
            }
            else if (volba == 3) {
                printf(">> V regalech nachazis stary svitek o alchymii. Obsahuje RECEPT:\n");
                printf(">> Pro zivot pouzij PORADI barev: CERVENA, ZLUTA, MODRA. (Cisla kotliku: 3, 2, 1)\n");
            }
            else if (volba == 4) aktualni_lokace = 2;

            break;
        }

              /* === 5. ALCHYMISTICKÁ DILNA (Lektvar) === */
        case 5: {
            printf("[LOKACE: Alchymisticka dilna]\n");
            printf("V mistnosti je pec a tri kotliky s prasky:\n");
            printf("Kotlik 1: MODRY prasek\nKotlik 2: ZLUTY prasek\nKotlik 3: CERVENY prasek\n");

            if (hrac.ma_lektvar) {
                printf("Misto je uz vyrabovane. Vracis se.\n");
                aktualni_lokace = 2;
                break;
            }

            if (lektvar_napoprvni) {
                printf(">> Namichano. Vracis se na nadvori.\n");
                aktualni_lokace = 2;
                break;
            }

            printf("1) Namichat lektvar (Zadej 3 cisla pro 3 kotliky v poradi)\n2) Prohledat pristroje (Obratnost)\n3) Zpet na nadvori\nVolba: ");
            scanf("%d", &volba); vycistit_buffer();

            if (volba == 1) {
                int n1, n2, n3;
                printf("Zadej PORADI KOTLIKU (napr. 1 2 3): ");
                scanf("%d %d %d", &n1, &n2, &n3); vycistit_buffer();

                // REŠENÍ: CERVENA (3), ZLUTA (2), MODRA (1) -> 3, 2, 1
                if (n1 == 3 && n2 == 2 && n3 == 1) {
                    printf(">> Namichal jsi Lecivy lektvar! Ziskavas lektvar.\n");
                    hrac.ma_lektvar = 1;
                    lektvar_napoprvni = 1;
                }
                else {
                    printf(">> Namichal jsi neco jedovateho! (-5 ZDR).\n");
                    hrac.zdravi -= 5;
                }
            }
            else if (volba == 2) {
                if (hrac.obratnost >= 15) {
                    printf(">> Precizne jsi prohledal stul a nasel maly, ale nepotrebny kousek zlata.\n");
                }
                else printf(">> Jsi prilis neohraby, pristroje jsou prilis slozite.\n");
            }
            else if (volba == 3) aktualni_lokace = 2;

            break;
        }

              /* === 6. STARÁ KRYPTA (Heslo -> Klic -> Jeskyne 8) === */
        case 6: {
            printf("[LOKACE: Stara krypta]\n");

            if (hrac.ma_klic) {
                printf("Vystup do jeskyne je otevreny. \n");
                printf("1) Pokracovat do Netopyri jeskyne (Jih)\n2) Zpet na nadvori\nVolba: ");
                scanf("%d", &volba); vycistit_buffer();
                if (volba == 1) aktualni_lokace = 8;
                else if (volba == 2) aktualni_lokace = 2;
                break;
            }

            printf("Mraziva mistnost. Uprostred lezi sarkofag. Na stene je zarizeni se symbolem Klice.\n");
            printf("1) Pouzit heslo (ALOHOMORA) na zarizeni\n2) Zkusit sarkofag otevrit (Sila)\n3) Prozkoumat steny\n4) Zpet na nadvori\nVolba: ");
            scanf("%d", &volba); vycistit_buffer();

            if (volba == 1) {
                if (hrac.zna_heslo) {
                    printf(">> Runy zhasly! Ziskal jsi KLIC a otevrel se VSTUP DO PODZEMI!\n");
                    hrac.ma_klic = 1;
                }
                else {
                    printf(">> Neposlusny mechanismus, nic se nedeje. Potrebujes Heslo!\n");
                }
            }
            else if (volba == 2) {
                if (hrac.sila >= 20 && hrac.ma_pacidlo) {
                    printf(">> Za pouziti pacidla a sily jsi sarkofag roztristil. Nic uvnitr nebylo.\n");
                }
                else {
                    printf(">> Sarkofag drzi. Zranil ses (-5 ZDR).\n"); hrac.zdravi -= 5;
                }
            }
            else if (volba == 3) {
                printf(">> Zjistil jsi, ze dvere do jeskyne jsou skryty. Otevre je KLIC.\n");
            }
            else if (volba == 4) aktualni_lokace = 2;
            break;
        }

              /* === 8. NETOPÝŘÍ JESKYNĚ (Obratnost, Síla, Inteligence) === */
        case 8: {
            printf("[LOKACE: Netopyri jeskyne]\n");
            printf("Jsi v temne jeskyni. Pred tebou je propast s vratkou lavkou.\n");
            printf("1) Prejit lavku obratnosti (Zlodej - OBRATNOST)\n2) Vytvorit pevnou cestu (Valecnik - SILA)\n3) Hledat bezpecny obchvat (Mag - INTELIGENCE)\n4) Zkusit se vratit do Krypty\nVolba: ");
            scanf("%d", &volba); vycistit_buffer();

            if (volba == 1) { // Zloděj (Obratnost)
                if (hrac.obratnost >= 15) {
                    printf(">> Lehkost Zlodeje! Preskocil jsi propast bez potizi.\n");
                    aktualni_lokace = 9;
                }
                else {
                    printf(">> Sklouzl jsi! Spadl jsi a zranil se! (-25 ZDR). S namahou ses vratil.\n");
                    hrac.zdravi -= 25;
                    aktualni_lokace = 6;
                }
            }
            else if (volba == 2) { // Válečník (Síla)
                if (hrac.sila >= 18) {
                    printf(">> Silou jsi vytrhl cast skalni rimsy a pretvoril ji v provizorni most. Postupujes!\n");
                    aktualni_lokace = 9;
                }
                else {
                    printf(">> Tvuj pokus selhal, skala te zasypala sutrem! (-15 ZDR). Zraneny jsi zpatky u Krypty.\n");
                    hrac.zdravi -= 15;
                    aktualni_lokace = 6;
                }
            }
            else if (volba == 3) { // Mág (Inteligence)
                if (hrac.inteligence >= 18) {
                    printf(">> Analyzoval jsi vodni proudy a vlhkost. Objevil jsi skrytou, bezpecnou trasu podél steny. Postupujes!\n");
                    aktualni_lokace = 9;
                }
                else {
                    printf(">> Zmatene bloudis ve vlhkosti. Nic jsi nenasel.\n");
                }
            }
            else if (volba == 4) aktualni_lokace = 6;

            break;
        }

              /* === 9. CHRÁM STRÁŽCE (BONUS: Prvocisla) === */
        case 9: {
            printf("[LOKACE: Chram Strazce]\n");
            printf("Mramorovy chram je osvetlen jedinou pochodni. Duch strazce blokuje cestu k pokladu.\n");

            int n = (rand() % 40) + 10;
            printf("1) Prijmout vyzvu Strazce (Prvocisla)\n2) Zkusit Strazce presvedcit (Inteligence)\n3) Zpet do Jeskyne\nVolba: ");
            scanf("%d", &volba); vycistit_buffer();

            if (volba == 1) {
                printf("\n--- BONUSOVY UKOL ---\n");
                printf("Duch ti dava cislo: %d. Zadej 3 nasledujici prvocisla.\n", n);
                printf("Zadej 3 prvocisla (oddělena mezerou): ");

                int p1, p2, p3;
                scanf("%d %d %d", &p1, &p2, &p3); vycistit_buffer();

                int found[3];
                int count = 0;
                int t = n + 1;
                while (count < 3) {
                    if (je_prvocislo(t)) found[count++] = t;
                    t++;
                }

                if (p1 == found[0] && p2 == found[1] && p3 == found[2]) {
                    printf(">> Spravne! Strazce mizi. Cesta k pokladu volna!\n");
                    aktualni_lokace = 10;
                }
                else {
                    printf(">> CHYBA! Strazce te zranuje (-20 ZDR) a vraci zpet.\n");
                    hrac.zdravi -= 20;
                    if (hrac.zdravi <= 0) hra_bezi = 0; else aktualni_lokace = 8;
                }
            }
            else if (volba == 2) {
                if (hrac.inteligence >= 20) {
                    printf(">> Diky sve moudrosti jsi Strazce presvedcil o sve hodnote. Cesta volna!\n");
                    aktualni_lokace = 10;
                }
                else {
                    printf(">> Tve argumenty jsou slabe. Strazce se smeje.\n");
                }
            }
            else if (volba == 3) aktualni_lokace = 8;

            break;
        }

              /* === 10. KONEC: POKLADNICE === */
        case 10: {
            vykresli_mapu(aktualni_lokace);
            printf("\n****************************************\n");
            printf("*      KAPITOLA IV. VELKE FINALE      *\n");
            printf("****************************************\n");

            printf("V Pokladnici lezi **Prsten Vendela**, artefakt, ktery ma moc otevrit vsechny\n");
            printf("zamky, zajistit nesmirne bohatstvi nebo obnovit padle kralovstvi.\n\n");

            printf("Po ziskani prstenu uz neni cesty zpet. Tva cesta konci zde, ale tva \n");
            printf("**legenda teprve zacina**.\n\n");

            printf("At uz jsi hrdina, mudrc, nebo vladce stinu – osud Hradu Kamen spociva v tvych rukou.\n");
            printf(SEPARATOR);
        }
            hra_bezi = 0;
            break;
        }
        }

        // --- Kontrola smrti ---
    if (hrac.zdravi <= 0) {
        printf("\nTve zdravi kleslo na nulu. ZEMREL JSI...\n");
        hra_bezi = 0;
    }

    printf("\nKonec dobrodruzstvi. Stiskni Enter...");
    getchar();

    return 0;
}