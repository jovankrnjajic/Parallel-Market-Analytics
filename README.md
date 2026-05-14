## 1. Istorijski Ekstremi (Statistika i Volatilnost)
Ovo pokazuje stabilnost i rizik trgovanja akcijom.
* All-Time High (ATH) / All-Time Low (ATL): Najviša i najniža cena akcije ikada zabeležena u fajlu (kolone High i Low), zajedno sa datumima kada su se desile.
* Najveći jednodnevni skok/pad (Max Daily Volatility): Procentualna razlika između najviše i najniže cene u toku jednog dana.
* Formula za taj dan: (High - Low) / Low * 100
* Šta nit radi: Tokom petlje pamti najveći procenat i datum tog dana.
## 2. Likvidnost i Promet (Volume Metrics)
Ovo pokazuje koliko je kompanija popularna među investitorima.
* Ukupan obim trgovine (Total Shares Volume): Prosto sabiranje svih vrednosti iz kolone Volume kroz istoriju.
* Ukupan dolarni promet (Total Dollar Volume): Ukupna količina novca koja je prošla kroz akciju.
* Formula za svaki red: Volume * Close
* Šta nit radi: Akumulira ovu vrednost u promenljivu tipa double ili long long.
## 3. Tehnički Indikatori (Analitika)
Ovo su metrike koje profesionalni algoritmi za trgovanje zapravo koriste.
* Prosečan dnevni obim (Average Daily Volume): Total Shares Volume / Ukupan broj dana. Pomaže da se uoče anomalije u trgovanju.
* Istorijski pokretni prosek (Simple Moving Average - SMA): Prosečna cena zatvaranja kroz istoriju.
* Najduži uzastopni niz rasta (Longest Bull Run): Broj uzastopnih dana u kojima je cena zatvaranja (Close) bila veća nego prethodnog dana.
* *Šta nit radi*: Pamti cenu prethodnog reda. Ako je nova cena veća, brojač raste. Ako padne, brojač se resetuje, a maksimalni niz se čuva. Ovo je sjajan algoritamski zadatak za intervju!

```text
trading-analytics-mmap/
│
├── data/                       # Folder za podatke
│   └── stocks_daily.csv        # Spojeni gigabajtski CSV fajl za analizu
│
├── scripts/                    # Pomoćne skripte
│   └── merge_data.py           # Skripta koja spaja Yahoo CSV-ove i dodaje Ticker
│
├── include/                    # Zaglavlja (.hpp fajlovi)
│   ├── parser.hpp              # Funkcije za mmap i brzo tekstualno parsiranje
│   ├── analytics.hpp           # Strukture metrika i logika za obradu blokova
│   └── pipeline.hpp            # Menadžer niti (std::async, hardware_concurrency)
│
├── src/                        # Implementacija (.cpp fajlovi)
│   ├── main.cpp                # Ulazna tačka, Cache Check i CLI terminal meni
│   ├── parser.cpp              # Implementacija mmap-a i poravnanja pointera
│   ├── analytics.cpp           # Implementacija finansijskih kalkulacija
│   └── pipeline.cpp            # Pokretanje std::async i spajanje std::future-a
│
├── .gitignore                  # Ignoriše velike podatke i binarni folder
├── CMakeLists.txt              # Fajl za bildovanje projekta (moderni CMake)
├── README.md                   # Dokumentacija za CV (arhitektura, performanse)
└── izvestaj.txt                # Generiše se nakon prve analize (Cache fajl)
```

```bash
mkdir build && cd build

cmake -DCMAKE_BUILD_TYPE=Release ..

cmake --build .
```