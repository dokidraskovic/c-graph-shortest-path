# Graf - Pronalaženje Najkraćeg Puta

Konzolna aplikacija u C-u koja modeluje usmereni graf pomoću matrice susednosti i implementira igru za dva igrača u kojoj svaki igrač traži najkraći put od čvora X do čvora Y, ali prema različitim pravilima kretanja.

# Opis igre

Graf ima fiksni početni čvor **X** i krajnji čvor **Y**. Dva igrača, **Maja** i **Sanja**, kreću se od X ka Y, svako prema svojoj strategiji:

| Igrač | Pravilo kretanja |
|-------|-----------------|
| **Maja** | Pomera se jedan čvor po potezu (klasičan BFS) |
| **Sanja** | Naizmenično: jedan potez = jedan čvor, sledeći potez = preskok kroz dva čvora odjednom |

Pobednik je igrač koji stigne do Y u manjem broju poteza. Program ispisuje sve moguće najkraće puteve za oba igrača.

# Označavanje čvorova

- **X** - početni čvor (uvek na poziciji 0 u matrici)
- **Y** - krajnji čvor (uvek na poslednjoj poziciji)
- Međučvorovi se označavaju abecednim sistemom: A, B, C, ... Z, AA, AB, ...

# Algoritmi

- `nadjimin()` - BFS koji pronalazi minimalnu dužinu puta za Maju
- `nadjiputM()` - BFS koji pronalazi sve najkraće puteve za Maju
- `nadjiputS()` - modifikovani BFS koji pronalazi najkraći put za Sanju uz naizmenično kretanje (1 čvor / 2 čvora)

# Struktura podataka

Graf je predstavljen **matricom susednosti** (`int**`) sa dinamičkom alokacijom memorije. Dimenzija matrice se menja pri dodavanju i uklanjanju čvorova pomoću `realloc`.

# Pokretanje

# Zahtevi
- Windows operativni sistem
- Visual Studio (preporučuje se 2022)

# Koraci
1. Otvori `graf_najkraci_put.sln` u Visual Studio-u
2. Kompajliraj projekat (`Ctrl+Shift+B`)
3. Pokreni sa `Ctrl+F5`

# Opcije menija

```
1. Kreiranje matrice susednosti
   - 0 → Primer 1 (unapred definisan graf)
   - 1 → Primer 2 (unapred definisan graf)
   - 2 → Nasumično generisan graf
   - >2 → Prazna matrica zadatog broja čvorova

2. Dodavanje čvora u graf
3. Uklanjanje čvora iz grafa
4. Dodavanje grane u graf
5. Uklanjanje grane iz grafa
6. Ispis matrice susednosti
7. Brisanje grafa iz memorije
8. Pokretanje igre
0. Izlaz
```

# Primer ispisa

```
Maja je pobedila! Majin broj poteza je 3, a Sanjin broj poteza je 4
Majini potezi:
X-->A-->B-->Y
Sanjini potezi:
X-->(A-->B)-->Y
```

# Struktura projekta

```
graf_najkraci_put/
├── graf_najkraci_put.sln
└── graf_najkraci_put/
    └── Source.c        # Sva logika programa
```

