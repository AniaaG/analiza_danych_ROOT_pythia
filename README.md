# Symulacja i analiza rozkładów cząstek dla pp (Pythia 8 + ROOT)

### Generowanie danych - *script.cpp*
Plik *script.cpp* generuje zdarzenia proton proton (pp).
Na wejściu nie przyjmuje żadnych parametrów, natomiast zwraca plik events.root, który następnie jest wykorzystywany do tworzenia histogramów w kolejnym etapie. W analizie i zbieraniu danych brane pod uwagę są jedynie cząstki finalne. Co więcej, cząstki są filtrowane i badane są jedynie te posiadające ładunek, w tym piony ($\pi^+$, $\pi^-$), kaony ($K^+$, $K^-$) oraz protony ($p$, $\bar{p}$).  
Skrypt pobiera następujące informacje na temat zderzeń:
- ilość powstałych cząsteczek na zdarzenie $N$ (Multiplicity),
- pęd poprzeczny $pT$,
- pseudorapidity $\eta$,
- kąt azymutalny $\phi$.

Zmienne można grupować według identyfikatorów cząstek (id): 2212, -2212, 211, -211, 321, -321. Wartości domyślne użyte w skrypcie generującym zderzenia to: energia zderzeń równa 13,6 TeV, ilość wygenerowanych zderzeń równa 100 000 oraz tryb zderzeń ustawiony na minimum bias (SoftQCD). W celu uzyskania reprodukcyjności w skrypcie ustawiono random seed równy 123.

Aby uruchomić program napisany w pliku *script.cpp*, należy w pierwszej kolejności skompilować kod źródłowy przy użyciu kompilatora g++. W komendzie uwzględniamy nagłówki i biblioteki dynamiczne Pythia 8 oraz flagi konfiguracji ROOT:
```bash
g++ script.cpp -o script -I/sciezka_do_pythia8318/include -L/sciezka_do_pythia8318/lib -Wl,-rpath,/sciezka_do_pythia8318/lib -lpythia8 $(root-config --cflags --libs)
```
*W poniższym poleceniu zamień /sciezka_do_pythia8318 na rzeczywistą ścieżkę do katalogu instalacyjnego Pythii w Twoim systemie.

Po pomyślnym zakończeniu procesu kompilacji uruchamiamy utworzony plik wykonywalny *script*:
```bash
./script
```
### Plik tworzący histogramy w ROOT - *analysis.C*
Makro *analysis.C* wczytuje dane wygenerowane przez *script.cpp* i na ich podstawie tworzy histogramy rozkładów cząstek. Funkcja `analysis()` nie przyjmuje żadnych parametrów. Domyślnie otwiera plik *events.root*, a wyniki zapisuje w nowym pliku *analysis.root* (tryb `recreate`, więc istniejący plik zostanie nadpisany).

Makro korzysta z dwóch drzew znajdujących się w pliku *events.root*:
- `tree1` – dane na poziomie zdarzenia, czyli krotności (multiplicity) cząstek: `N` (wszystkie cząstki naładowane) oraz `N_<id>` / `N_m<id>` (cząstki o danym id; prefiks `m` oznacza id ujemne, np. `N_m2212` dla $\bar{p}$),
- `tree2` – dane na poziomie cząstki: `id`, `pT`, `eta`, `phi`.

Dla każdego rodzaju cząstki tworzone są histogramy wcześniej wspomnianych zmiennych, z zakresami i ilością binów:

| Zmienna | Gałąź w drzewie | Liczba binów | Zakres |
|---|---|---|---|
| pęd poprzeczny $pT$ | `pT` | 100 | 0 – 10 GeV |
| pseudorapidity $\eta$ | `eta` | 100 | -5 – 5 |
| kąt azymutalny $\phi$ | `phi` | 64 | 0 – $\pi$ rad |
| krotność $N$ | `N`, `N_<id>`, `N_m<id>` | 400 | 0 – 400 |

Makro otwiera plik *events.root* i pobiera z niego oba drzewa, a następnie dla każdego rodzaju cząstki oraz dla każdej zmiennej tworzy odpowiedni histogram i wypełnia go danymi z drzew. Parametry cząstek i zmiennych zdefiniowane są w dwóch listach na początku funkcji, dzięki czemu dodanie nowej cząstki lub zmiennej wymaga jedynie dopisania jednego wpisu. Histogramy rozkładów $pT$, $\eta$ i $\phi$ są wypełniane z `tree2` z cięciem na id cząstki (dla wszystkich cząstek łącznie cięcie nie jest stosowane), a histogramy krotności z `tree1`. Wszystkie histogramy zapisywane są na końcu do pliku *analysis.root*.

Makro uruchamiamy w terminalu poleceniem:
```bash
root -l -q analysis.C
```
Opcja `-q` powoduje zakończenie działania ROOT-a po wykonaniu makra. Plik *events.root* musi znajdować się w katalogu, z którego uruchamiamy makro.


### Makro rysujące - *draw_plots.C*
Makro rysujące składa się z funkcji rysującej histogramy. Plik *analysis.root* nie stanowi parametru funkcji lecz domyślnie jest plikiem otwieranym przez *draw_plots.C*. Makro działa w następujący sposób: tworzone są canvy o stałej wielkości dla wszystkich par (cząsteczka,zmienna). Następnie pobierane są kolejne histogramy z pliku i umieszczane są one na canvie. Warto zaznaczyć, że histogramy krotności $N$ są rysowane w skali logarytmicznej na osi Y, ponieważ rozkłady te są silnie skupione przy małych wartościach i mają długi ogon, który w skali liniowej byłby niewidoczny. Na koniec kanwa jest eksportowana jako pliki pdf i png. Domyślnie makro wyświetla na ekranie wszystkie narysowane histogramy. 
Aby skompilować makro należy wpisać w termianlu komendę:
```bash
root -l draw_plots.C
```
W celu wywołania komendy bez dodatkowego wyświetlania histogramów, należy dodać flagę `-b`.
