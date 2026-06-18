# CEKERSI
Dame (Checkers) – Konzolna igra u C++
Opis projekta

Ovaj projekat predstavlja konzolnu verziju popularne društvene igre Dame (Checkers) napisanu u programskom jeziku C++. Program omogućava igranje između korisnika i računara na standardnoj tabli dimenzija 8x8. Cilj igre je ukloniti sve protivničke figure sa table korišćenjem pravilnih dijagonalnih poteza i preskakanja protivničkih figura.

Projekat je razvijen sa ciljem primene osnovnih i srednje naprednih koncepata programiranja u C++, kao što su rad sa dvodimenzionalnim nizovima, funkcije, strukture podataka, petlje, uslovne naredbe i algoritmi za proveru validnosti poteza.

Cilj igre

Igra se odvija između dva učesnika:

Korisnik upravlja crvenim figurama označenim slovom r.
Računar upravlja plavim figurama označenim slovom b.

Pobednik je igrač koji prvi ukloni sve protivničke figure sa table.

Način rada programa

Na početku izvršavanja programa kreira se tabla veličine 8 redova i 8 kolona. Figure se automatski raspoređuju na početne pozicije prema pravilima igre dame.

Gornja tri reda sadrže figure računara, dok donja tri reda sadrže figure korisnika. Figure se postavljaju samo na tamna polja table, dok se svetla polja ne koriste za igru.

Nakon formiranja početne pozicije, program ulazi u glavnu petlju igre gde se naizmenično smenjuju potezi korisnika i računara.

Prikaz table

Tabla se prikazuje u tekstualnom obliku u konzoli.

Oznake koje se koriste:

Oznaka	Značenje
r	Figura korisnika
b	Figura računara
.	Prazno polje na kojem je moguće igrati
prazno polje	Polje koje se ne koristi za igru

Redovi i kolone su numerisani od 0 do 7 kako bi korisnik mogao jednostavno da unosi koordinate poteza.

Unos poteza

Korisnik potez unosi preko tastature tako što navodi:

početni red
početnu kolonu
krajnji red
krajnju kolonu

Primer:

5 0 4 1

Ovaj unos znači da se figura sa pozicije (5,0) pomera na poziciju (4,1).

Program zatim proverava da li je potez dozvoljen prema pravilima igre.

Provera validnosti poteza

Pre nego što se potez izvrši, program vrši više provera:

Da li su unesene koordinate unutar granica table.
Da li se na početnoj poziciji nalazi figura igrača koji je na potezu.
Da li je ciljno polje slobodno.
Da li se figura pomera u dozvoljenom smeru.
Da li je dijagonalno pomeranje ispravno.
Da li se radi o običnom potezu ili preskakanju protivničke figure.

Ako bilo koji uslov nije zadovoljen, potez se odbacuje i od korisnika se zahteva novi unos.

Preskakanje protivničkih figura

Pored običnog pomeranja za jedno polje dijagonalno, program podržava i preskakanje protivničke figure.

Preskakanje je moguće kada:

se između početne i krajnje pozicije nalazi protivnička figura,
iza nje postoji slobodno polje.

Kada se preskakanje uspešno izvrši:

figura se pomera na novo polje,
protivnička figura se uklanja sa table.

Ova funkcionalnost predstavlja osnovni mehanizam za eliminaciju protivničkih figura.

Logika računara

Računar automatski generiše svoje poteze analiziranjem cele table.

Proces izbora poteza sastoji se iz nekoliko koraka:

Pronalaženje figura

Program prolazi kroz sva polja table i pronalazi sve figure koje pripadaju računaru.

Pronalaženje mogućih poteza

Za svaku figuru proveravaju se:

obični dijagonalni potezi,
potezi preskakanja protivnika.
Prioritet preskakanja

Ako postoji mogućnost da računar pojede protivničku figuru, takav potez dobija prednost.

Izbor poteza

Kada postoji više mogućih poteza iste vrste, jedan od njih se bira nasumično.

Na ovaj način računar uvek igra legalan potez, ali njegova strategija nije unapred definisana niti koristi napredne algoritme veštačke inteligencije.

Provera kraja igre

Nakon svakog poteza program proverava da li je neka strana ostala bez figura.

Broje se:

sve crvene figure,
sve plave figure.

Ako broj figura jednog igrača postane nula, igra se završava i proglašava se pobednik.
