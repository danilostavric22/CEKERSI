#include <bits/stdc++.h>
using namespace std;
const int SIZE = 8;
char tabla[SIZE][SIZE];
// deklarise se tabla //
void unesitabla() {
    for(int i = 0 ; i < SIZE;i++)
        for(int j = 0 ; j < SIZE;j++)
            tabla[i][j] =((i+j) % 2 == 1) ? '.' : ' '; // moze da se igra ili ne//
    for(int i = 0; i < 3;i++)
        for(int j = 0; j < SIZE; j++)
            if((i+j) % 2 == 1)
                tabla[i][j] = 'b';
        for(int i = 5; i < SIZE; i++)
            for(int j = 0; j < SIZE; j++)
            if((i+j) % 2 == 1)
                tabla[i][j] = 'r';

}
void ispistabla() { //ispisuje tablu//
        system("cls"); // obrise ekran konzole//
        cout << "  ";
    for(int i = 0; i<SIZE;i++)
        cout << i << " ";
            cout <<"\n";
    for(int i = 0; i<SIZE; i++) {
        cout << i << " ";
    for(int j = 0;j < SIZE; j++) {
        cout << tabla[i][j] << " ";
    }
        cout << "\n";
    }

}

// Funkcija proverava validnost poteza, a ako je 'izvrsi' true, onda ga i povlači na tabli //
bool pomeri(int pocetniRed,int pocetnaKolona, int KrajRed, int KrajKolona, char igrac, bool izvrsi = true) {
    if(KrajRed < 0 || KrajRed >= SIZE || KrajKolona < 0 || KrajKolona >= SIZE) return false;
    if(tabla[pocetniRed][pocetnaKolona] != igrac || tabla[KrajRed][KrajKolona] != '.') return false;
    int smer = (igrac == 'r') ? -1 : 1;
    int razlikaRed = KrajRed - pocetniRed;
    int razlikaKolona = KrajKolona - pocetnaKolona;
    
    if(razlikaRed == smer && abs(razlikaKolona) == 1) {                    //normalan potez //
        if(izvrsi) {
            tabla[KrajRed][KrajKolona]  = igrac;
            tabla[pocetniRed][pocetnaKolona] = '.';
        }
        return true;
    }
    if(razlikaRed == 2 * smer && abs(razlikaKolona) == 2) {
        int sredinaRed = pocetniRed + smer;
        int sredinaKol = pocetnaKolona + (razlikaKolona / 2);
        char protivnik = (igrac == 'r') ? 'b' : 'r';
       if(tabla[sredinaRed][sredinaKol] == protivnik) {
            if(izvrsi) {
                tabla[KrajRed][KrajKolona] = igrac;
                tabla[pocetniRed][pocetnaKolona] = '.';
                tabla[sredinaRed][sredinaKol] = '.';
            }
            return true;
       }

    }
    return false;
}
bool KrajIgre(char&pobednik) {
    int brojCrvenih = 0, brojPlavih = 0;
    for(int i = 0;i <SIZE;i++ )
        for(int j = 0; j<SIZE; j++){
                if(tabla[i][j] == 'r') brojCrvenih++;
                if(tabla[i][j] == 'b') brojPlavih++;
        }
        if(brojCrvenih == 0) {pobednik = 'b'; return true;}
        if(brojPlavih == 0) {pobednik = 'r'; return true;}
            return false;
}

// Struktura koja nam pomaze da sacuvamo koordinate poteza za bota //
struct Potez {
    int pR, pK, kR, kK;
};

// Funkcija koja pronalazi i bira potez za komp (igrac 'b') //
void potezKompjutera() {
    vector<Potez> obicniPotezi;
    vector<Potez> poteziSkoka; // Jelo / preskakanje protivnika (prioritet!)

    // Prolazimo kroz celu tablu i trazimo sve botove figure 'b'
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(tabla[i][j] == 'b') {
                // Kompjuter se krece na dole (smer +1 ili +2 za skok)
                // Proveravamo moguce destinacije u levo i u desno
                int moguceKolone[] = {j - 1, j + 1, j - 2, j + 2};
                
                // Obicni potezi (unapred jedno polje dijagonalno)
                for(int k = 0; k < 2; k++) {
                    if(pomeri(i, j, i + 1, moguceKolone[k], 'b', false)) {
                        obicniPotezi.push_back({i, j, i + 1, moguceKolone[k]});
                    }
                }
                // Potezi preskakanja (jedenje figure)
                for(int k = 2; k < 4; k++) {
                    if(pomeri(i, j, i + 2, moguceKolone[k], 'b', false)) {
                        poteziSkoka.push_back({i, j, i + 2, moguceKolone[k]});
                    }
             }
                }
  }
       }

    Potez izabran;
    // Ako bot ima priliku da pojede figuru, mora to da uradi
    if(!poteziSkoka.empty()) {
        int indeks = rand() % poteziSkoka.size();
        izabran = poteziSkoka[indeks];
    } 
    // Inače bira nasumičan običan potez
    else if(!obicniPotezi.empty()) {
        int indeks = rand() % obicniPotezi.size();
        izabran = obicniPotezi[indeks];
    } 
    else {
        cout << "Kompjuter nema validnih poteza! Predaje se.\n";
        return;
    }

    // Izvrsavanje izabranog poteza na tabli
    pomeri(izabran.pR, izabran.pK, izabran.kR, izabran.kK, 'b', true);
    cout << "Kompjuter je odigrao: " << izabran.pR << " " << izabran.pK << " -> " << izabran.kR << " " << izabran.kK << "\n";
    // Kratka pauza od 1.5 sekunde da igrac vidi sta je bot uradio
}

int main ()  {
        srand(time(0)); // Inicijalizacija za generisanje nasumicnih brojeva
        unesitabla();
        char igrac = 'r'; // 'r' je covek, 'b' je komp
        char pobednik;
        
        while(true) {
            ispistabla();
            
            if(igrac == 'r') {
                cout << "TVOJ POTEZ (format: pocetniRed pocetnaKolona KrajRed KrajKolona): ";
                int pocetniRed, pocetnaKolona, KrajRed, KrajKolona;
                cin >> pocetniRed >> pocetnaKolona >> KrajRed >> KrajKolona;
                
                if(!cin) {
                    cout << "Greska pri unosu.\n";
                    break;
                }
                
                if(pomeri(pocetniRed, pocetnaKolona, KrajRed, KrajKolona, igrac, true)) {
                    if(KrajIgre(pobednik)) {
                        ispistabla();
                        cout << "Kraj igre! Pobeda za: " << pobednik << "\n";
                        break;
                    }
                    igrac = 'b'; // Prelazi na bota
                } else {
                    cout << "Nevazeći potez! Probaj ponovo.\n";
                    // Pauza da stigneš da pročitaš poruku pre osvežavanja ekrana
                }
            } 
            else {
                cout << "Kompjuter razmislja...\n";
                
                potezKompjutera();
                
                if(KrajIgre(pobednik)) {
                    ispistabla();
                    cout << "Kraj igre! Pobeda za: " << pobednik << "\n";
                    break;
                }
                igrac = 'r'; // Vraca red na coveka
            }
        }
        return 0;
}
