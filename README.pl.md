![StickWatch Ptyskju version, oprogramowanie zegarka dla M5Stack StickS3](docs/img/banner.jpg)

# StickWatch Ptyskju version

Smartwatch na **M5Stack StickS3**, noszony poziomo na nadgarstku albo ustawiony pionowo na biurku. Jedenaście tarcz, dziewięć motywów kolorystycznych, ruchome tła, defensywne narzędzia Wi-Fi i Bluetooth, pilot do telewizora i nie tylko. Po polsku, angielsku i niderlandzku.

[English](README.md) · [Nederlands](README.nl.md)

![Jedenaście tarcz](docs/img/faces.gif)

![Ruchome tła](docs/img/motion.gif)

## Różnice względem głównego projektu

W porównaniu ze [StickWatch autorstwa Badwordz](https://github.com/Badwordz/StickWatch) 1.1.0:

| | Główny projekt | Ta wersja |
|---|---|---|
| **Ustawienia** | Na zegarku | Także w przeglądarce, przez Wi-Fi zegarka lub Twoje własne |
| **Menu i tarcze** | Zawsze wszystko | Wyłączasz funkcje i tarcze, których nie używasz |
| **Chromecast** | Brak | Odtwarzanie, pauza, przewijanie i zatrzymanie przez Wi-Fi |
| **Pogoda** | Brak | Pogoda teraz i w najbliższych godzinach, z psem ubranym stosownie do temperatury |
| **Pomodoro** | Brak | Minutnik pracy i przerw z trzema opcjami, które zmieniasz w przeglądarce |
| **Kości** | Brak | Jedna lub dwie kości, moneta albo liczba od 1 do 100 |
| **Przyciski** | Jeden stały układ | Dwa układy: `default`, jak w głównym projekcie, i `ptyskju-variation` |
| **Położenie ekranu** | Poziomo, na dwa sposoby | Także [pionowo](#pionowo-na-biurku), z osobnym układem każdej tarczy i aplikacji |
| **Własne elementy na tarczy** | Brak | Wybierasz w przeglądarce, co pokazuje każda tarcza |
| **Tarcze i motywy** | Dziewięć tarcz, osiem motywów | Dwie dodatkowe tarcze, Podwójna konsola i Systemy, oraz motyw LCARS dla wszystkich tarcz, które używają motywu |

## Instalacja
Otwórz **https://ptyskju.github.io/StickWatch-Ptyskju-version/** w Chrome lub Edge na komputerze i naciśnij Install. Taka aktualizacja zachowuje ustawienia, o ile nie zaznaczysz „erase device”.

Oprócz Podczerwieni w menu są dwa piloty do telewizora: **Google TV** przez Bluetooth, do Google TV i Android TV, oraz [Chromecast](#chromecast) przez Wi-Fi. Działają na zmianę: otwarcie Google TV kończy połączenie z Chromecastem.

GitHub Action buduje stronę przy każdym scaleniu z `main` albo ręcznie przez **Actions, Firmware, Run workflow**. Zobacz [Builds and releases](README.md#builds-and-releases).

To fork projektu [StickWatch autorstwa Badwordz](https://github.com/Badwordz/StickWatch).

Instalacja zastępuje oprogramowanie na StickS3. Fabryczne przywrócisz na stronie M5Stack, [burner.m5stack.com](https://burner.m5stack.com/).

Komputer nie widzi StickS3? Przy układzie `ptyskju-variation` podłącz zegarek kablem USB, wybudź go przyciskiem KEY1 lub włącz i spróbuj ponownie. Ten układ blokuje tryb pobierania uruchamiany przyciskiem. Według M5Stack blokada znika dopiero, gdy układ zasilania całkiem straci prąd, więc nie pomoże wybranie `default` ani instalacja innego oprogramowania. W pozostałych przypadkach przytrzymaj boczny przycisk zasilania, aż zacznie migać zielona dioda: około 2 sekund. Działa to, gdy zegarek jest wyłączony lub uśpiony. Jeśli po instalacji ekran pozostaje czarny, naciśnij raz krótko przycisk zasilania.

## Pierwsze uruchomienie
1. Zeskanuj telefonem kod QR z zegarka.
2. Na stronie, która się otworzy, wybierz swoją sieć Wi-Fi i wpisz hasło.
3. Zegarek ustawi czas. Strefę czasową, zegar 12- lub 24-godzinny, język i przybliżone położenie pobiera z telefonu.

Język zmienisz później w **Ustawienia, Język**. Jeśli zegarek działa teraz po angielsku, to **Settings, Language**, a po niderlandzku **Instellingen, Taal**.

## Ustawienia w przeglądarce

![Strona ustawień: motywy, tarcze i aplikacje, każda z podglądem](docs/img/settings-page.webp)

Na zegarku otwórz **Ustawienia, Połącz z Wi-Fi** i zeskanuj kod QR. Na górze strony dotknij **Ustawienia** (albo przejdź do `http://192.168.4.1/settings`).

- Jest tam wszystko z menu ustawień, a do tego tarcza, godzina i dni budzika, cel kroków oraz położenie do wschodu i zachodu słońca i do pogody. Zmiany działają od razu.
- **Wygląd:** strona i wszystkie podglądy przyjmują kolory wybranego motywu.
- **Tarcze:** dotknij tarczy, aby ustawić ją na zegarku. Zegarek pomija wyłączone tarcze przy przełączaniu. Tarczę włączysz lub wyłączysz na ekranie edycji, pod ołówkiem, a kilka naraz w sekcji **Włącz lub wyłącz tarcze**. Co najmniej jedna zawsze zostaje włączona.
- **Elementy:** każda tarcza oprócz Nixie ma od 2 do 5 ponumerowanych pól, na przykład na kroki, baterię, temperaturę, wiatr, datę lub budzik. Dotknij ołówka obok tarczy, aby otworzyć ekran edycji, także dla tarczy, której teraz nie ma na zegarku. Obrazek na nim pochodzi z samego zegarka i pokazuje numery; dla każdego wybierz element z listy pod nim. Elementy są pogrupowane według źródła: czas i data, pogoda i słońce, aplikacje oraz bateria. Do wskaźników, pierścieni i pasków pasują tylko elementy ze skalą. W pionie obowiązuje ten sam wybór, ale w innych miejscach; Systemy mają tam jedno dodatkowe pole zamiast paska z datą. Elementy pogodowe wymagają podania położenia. Jednym z nich jest **pies pogodowy**: pies z aplikacji Pogoda, tylko mniejszy, do pól, które są wystarczająco wysokie.
- **Aplikacje:** wyłącz funkcje, których nie używasz. Znikną z menu na zegarku; same Ustawienia zostają zawsze. Ustawienia danej aplikacji są tuż pod nią: marka TV, cel kroków, trzy opcje Pomodoro i kontrola trackerów w tle, która działa dalej także po wyłączeniu aplikacji Trackery.
- **Podglądy** pobiera z GitHub Pages tego projektu telefon lub komputer, nie zegarek. Bez internetu, a tak zwykle jest w sieci Wi-Fi samego zegarka, widzisz proste obrazki w kolorach motywu. Reszta działa normalnie. Gdy ekran jest ustawiony pionowo, podglądy i rysunek przycisków też są pionowe.
- Strona działa, dopóki na zegarku jest otwarty ekran parowania. Zamyka się on 5 minut po ostatniej zmianie.

**Przez własne Wi-Fi:** gdy zegarek jest już połączony z siecią, przejdź do **Ustawienia, Web** i naciśnij KEY1. Na kafelku pojawi się adres IP zegarka; wpisz go w przeglądarce na urządzeniu w tej samej sieci. Możesz wrócić do zegara i oglądać zmiany na żywo. Aby wyłączyć stronę, naciśnij KEY1 na tym kafelku jeszcze raz.

- Strona wyłącza się sama 5 minut po ostatnim otwarciu lub zmianie oraz gdy otworzysz funkcję, która potrzebuje radia, np. Skan Wi-Fi. Przez ten czas zegarek nie zasypia, co zużywa baterię.
- Nie ma hasła: dopóki strona jest włączona, każdy w Twojej sieci Wi-Fi może zmienić ustawienia. Zapisanych sieci i haseł nie da się tam zobaczyć ani zmienić.

## Przyciski
KEY1 to duży przycisk z przodu. Gdy trzymasz StickS3 pionowo, z KEY1 pod ekranem, KEY2 jest po prawej, a przycisk zasilania po lewej. Układ wybierasz w **Ustawienia, Przyciski** albo na stronie ustawień, gdzie rysunek pokazuje, co robi każdy przycisk. W obu układach **przytrzymanie KEY2** wraca z każdego innego ekranu do zegara, chyba że wybierzesz skrót.

**Skrót:** w obu układach **przytrzymanie KEY2** może otwierać z dowolnego ekranu wybraną aplikację. Przytrzymaj ponownie w tej aplikacji, aby wrócić do zegara. Możesz też wybrać **Zegar**: wtedy zawsze wracasz prosto do zegara. Skrót ustawiasz na stronie ustawień w części **Przyciski**; zegarek pokazuje tylko bieżący wybór, w **Ustawienia, Skrót**. Może to być także aplikacja wyłączona w menu.

**Kropki** pokazują, że możesz przechodzić dalej: każde naciśnięcie przesuwa aktywną kropkę o jedno miejsce. Do pięciu pozycji każda ma swoją kropkę. Gdy jest ich więcej, aktywna kropka wraca na środek, a rząd przesuwa się razem z nią, więc możesz krążyć bez końca. Zobaczysz je w menu, Ustawieniach, Pogodzie, Nauce i na listach. W `ptyskju-variation` także w szczegółach Wi-Fi, gdzie KEY2 przechodzi do następnej sieci.

**Przytrzymanie KEY1 lub KEY2** wypełnia cienką linię na dole ekranu. Trwa to pół sekundy: gdy linia jest pełna, możesz puścić. Brak linii oznacza, że przytrzymanie tego przycisku nie robi na tym ekranie nic szczególnego.

**Zanim ekran zgaśnie** na baterii, przyciemnia się na półtorej sekundy. Naciśnięcie przycisku w tym momencie tylko podtrzymuje działanie zegarka i nic więcej nie robi.

![Ustawienia jako kafelki, z kropkami na pasku](docs/img/settings.png)

**`ptyskju-variation`**
- **KEY1** wybiera, przełącza, uruchamia i zatrzymuje, a na zegarze otwiera menu. Przytrzymaj go w Ustawieniach, aby przejść do następnej strony.
- **KEY2** przechodzi do następnej tarczy, pozycji menu, ustawienia lub opcji. Memo: odtwarzanie. Stoper: okrążenie lub zerowanie. Minutnik i Pomodoro: inny czas, gdy odliczanie stoi. Kości: następna opcja. Trackery: ignorowanie trackera.
- **Przycisk zasilania** cofa o jeden ekran. Przytrzymaj go 3 sekundy i puść, aby wyłączyć zegarek.

**`default`** działa jak główny projekt. Przycisk zasilania restartuje wtedy zegarek, dwa naciśnięcia go wyłączają, a przytrzymanie przez 2 sekundy uruchamia tryb pobierania.

| Gdzie | KEY1 | Przytrzymaj KEY1 | KEY2 |
|---|---|---|---|
| Zegar | menu | następny motyw | następna tarcza (przytrzymaj: skrót, a bez skrótu inny styl cyfr) |
| Menu | otwórz | otwórz | następna pozycja |
| Listy | następny wiersz | szczegóły (Wi-Fi) | wstecz |
| Podczerwień | wyślij | wstecz | następna funkcja |
| Google TV | wyślij | wstecz (bez połączenia: sparuj ponownie) | następna funkcja |
| Chromecast | wyślij, wybierz urządzenie | wstecz | następna funkcja, następne urządzenie |
| Nauka przycisku | następny przycisk | następny przycisk | wstecz |
| Memo | nagraj / stop | odtwórz | wstecz |
| Pogoda | odśwież teraz | dalej: najwyższa i najniższa, odczuwalna, wiatr, deszcz | wstecz |
| Stoper | start / stop | okrążenie / wyzeruj | wstecz |
| Minutnik | start / pauza | inny czas | wstecz |
| Pomodoro | start / stop | następna opcja | wstecz |
| Kości | rzuć | następna opcja | wstecz |
| Trackery | szukaj | ignoruj tracker | wstecz |
| Ustawienia | zmień | wstecz | następne |

**Przycisk zasilania w `ptyskju-variation`:** przytrzymanie nigdy nie uruchamia trybu pobierania, także gdy zegarek śpi lub jest wyłączony; instalator w przeglądarce robi to sam przez USB. Gdy zegarek śpi (ekran wyłączony), naciśnięcie tego przycisku w obu układach go restartuje; trwające Pomodoro działa dalej. Szybciej wybudzisz go przyciskiem KEY1 lub KEY2. Jeśli układ zasilania ma oprogramowanie starsze niż 6 (na dole strony ustawień, `PM1 hardware.firmware`), zegarek wyłącza nie przytrzymanie, lecz **dwukrotne naciśnięcie**.

## Chromecast
![Ekran Chromecast](docs/img/chromecast.png)

Steruje przez Wi-Fi tym, co jest przesyłane, niezależnie od telefonu lub aplikacji, z której to uruchomiono: start/pauza, 10 sekund wstecz, 30 sekund naprzód i zakończenie przesyłania. Ostatni przycisk wybiera inne urządzenie.

- Zegarek musi być połączony z tą samą siecią Wi-Fi co Chromecast.
- Z jedynym urządzeniem łączy się sam. Jeśli jest ich więcej, wybierasz jedno; następnym razem zegarek od razu połączy się z nim.
- Szary przycisk jest chwilowo niedostępny: nic nie jest odtwarzane albo aplikacja na to nie pozwala. Przewijanie nie działa przy większości transmisji na żywo.
- **Zakończ przesył** zamyka aplikację na Chromecaście.
- Pierwsze połączenie trwa kilka sekund. Potem zegarek pamięta router i Chromecasta i nie musi ich już szukać.
- Po 45 sekundach bez naciśnięcia przycisku ekran gaśnie, ale połączenie trwa do 10 minut od ostatniego naciśnięcia, także po powrocie do zegara. Naciśnij przycisk lub obróć nadgarstek, aby kontynuować. Zużywa to więcej baterii. Ekrany, które potrzebują radia, np. Skan Wi-Fi, przerywają połączenie.
- Przez godzinę od użycia połączonego Chromecasta zegarek łączy się z nim zawczasu, gdy go wybudzisz. Nieudana próba nie uruchamia tej godziny, a jeśli łączenie zawczasu się nie powiedzie, ustaje do następnego użycia Chromecasta.
- Gdy zegarek jest połączony, w lewym górnym rogu menu zamiast baterii widać małą ikonę Chromecasta.
- Poniżej 15% baterii zegarek nie utrzymuje połączenia i nie łączy się zawczasu.
- Przetestowano na prawdziwym Chromecaście.

## Pogoda
![Aplikacja Pogoda: słońce, deszcz i śnieg oraz pies odświeżający pogodę](docs/img/weather.gif)

![Pogoda przy różnych temperaturach, w poziomie i w pionie](docs/img/weather-screens.png)

- **Najpierw wpisz położenie** na stronie ustawień w części **System**: wpisz miejscowość, naciśnij **Szukaj** i wybierz ją z listy albo podaj szerokość i długość geograficzną. Wyszukiwanie wymaga internetu, więc otwórz wtedy stronę przez własne Wi-Fi; nazwę sprawdza w Open-Meteo przeglądarka, nie zegarek. Zegarek pokazuje wybór w **Ustawienia, Położenie**. Przybliżenie na podstawie strefy czasowej telefonu nie jest używane do pogody.
- Kolor tła zależy od temperatury, w ośmiu stopniach od poniżej −10 °C do 30 °C i więcej. Każdy motyw ma własne kolory; motyw czarno-biały pozostaje czarny.
- Pies nosi szary sweter przy 5 °C i mniej, a czerwoną kurtkę poniżej 0 °C. Może też stać na każdej tarczy oprócz Nixie, w tym samym ubraniu: wybierz element **Pies pogodowy** na stronie ustawień. Gdy nie ma danych o pogodzie, widać tam tylko jego sylwetkę.
- **Więcej ekranów:** przytrzymaj **KEY1** (`ptyskju-variation`: naciśnij **KEY2**), aby zobaczyć najwyższą i najniższą temperaturę dnia, odczuwalną, wiatr, szansę na deszcz lub śnieg i wrócić do temperatury. Każdy ekran pokazuje duże liczby, radę i jeszcze jedną informację. Kropki na pasku pokazują, gdzie jesteś.

  ![Najwyższa i najniższa, odczuwalna, wiatr i deszcz, w poziomie i w pionie](docs/img/weather-more.png)

- Kolor tych ekranów mówi, jak bardzo jest źle: dla wiatru od zielonego do czerwonego, dla deszczu od suchej pogody do bardzo prawdopodobnych opadów. Odczuwalna ma kolory temperatury. Szansa na deszcz dotyczy bieżącej godziny; „znów sucho” oznacza co najmniej dwie suche godziny z rzędu.
- Na dole głównego ekranu widać najbliższe godziny, każdą w jej własnym kolorze.
- Zegarek odświeża pogodę co 30 minut, także gdy śpi. Na stronie ustawień w części **Aplikacje** możesz wybrać co 15 minut, co godzinę, co 3 godziny albo tylko po otwarciu. Częstsze odświeżanie zużywa więcej baterii.
- Gdy włączony jest **Tryb nocny**, pogoda nie odświeża się od 23 do 7. **KEY1** w aplikacji zawsze odświeża ją od razu: pogoda zostaje na ekranie, a pies pokazuje kropki w trakcie pobierania, potem ptaszek albo krzyżyk. Na pozostałych ekranach pogody pojawiają się one na dole.
- Bez Wi-Fi zegarek korzysta z ostatniej prognozy, najwyżej przez około dobę. Godzina obok opisu, np. „Deszcz · 14:05”, oznacza, że od tego czasu nie było aktualizacji. Jeśli nie ma w pobliżu Twojego Wi-Fi, zegarek próbuje coraz rzadziej, w końcu co 2 godziny, dopóki nie otworzysz aplikacji.
- Wyłączenie aplikacji w menu zatrzymuje też odświeżanie, chyba że jest ona Twoim skrótem albo pogodę pokazuje Twoja tarcza.
- °C lub °F wybierasz w **Ustawienia, Temperatura**, a km/h, m/s lub mph w **Ustawienia, Wiatr**. Pogoda jest animowana także na baterii, gdy **Animacja** jest ograniczona do ładowania. Zatrzymuje się poniżej 20% baterii lub po wyłączeniu animacji.
- Dane pochodzą z [Open-Meteo](https://open-meteo.com/) (CC BY 4.0). Zegarek wysyła tam Twoje położenie, zaokrąglone do około 1 km, i nic więcej o Tobie. Jak każda strona, serwis widzi też Twój adres IP.

## Pomodoro
![Minutnik Pomodoro](docs/img/pomodoro-timeline.png)

- **KEY1** uruchamia i zatrzymuje. Po zatrzymaniu odliczanie rusza od tego samego miejsca.
- **Przytrzymanie KEY1** (`ptyskju-variation`: **KEY2**, gdy odliczanie stoi) wybiera następną opcję: 25/5, 50/10 lub 90/15 minut pracy i przerwy. Czas zaczyna się wtedy od nowa.
- **KEY2** (`ptyskju-variation`: przycisk zasilania) wraca do menu.
- Przerwa zaczyna się sama. Po przerwie zegarek czeka na KEY1. Ramka wokół czasu wypełnia się od góry zgodnie z ruchem wskazówek zegara: najpierw praca, potem przerwa w osobnym kolorze.
- Trzy opcje zmienisz na stronie ustawień w części **Aplikacje**, Pomodoro: od 1 do 99 minut.

## Kości
![Kości, dwie sztuki](docs/img/dice.png)

- **KEY1** rzuca. Wynik jest jasny; podczas rzutu i przed pierwszym rzutem jest przygaszony.
- **Przytrzymanie KEY1** (`ptyskju-variation`: **KEY2**) wybiera następną opcję: jedna kość, dwie kości, moneta (O to orzeł, R to reszka) lub liczba od 1 do 100.
- Zegarek pamięta opcję i ostatni wynik do restartu lub wyłączenia.

## Wygląd
- **Motyw** i **Cyfry** wybierasz w Ustawieniach albo przytrzymując przycisk na zegarze. Motyw koloruje też menu i wszystkie aplikacje. Nixie i Horyzont zachowują własne kolory.
- **LCARS:** tarcze Podwójna konsola i Systemy przypominają panele ze Star Treka. Działają z każdym motywem; motyw LCARS nadaje im kolory z serialu.
- **Słowa:** podaje czas tak, jak się go mówi, np. „za pięć wpół do piątej”, z dokładnością do pięciu minut. Kropki po prawej liczą minuty pomiędzy.
- **Tło:** Gwiazdy, Fale, Śnieg, Deszcz kodu lub Zorza, na tarczach Obrotomierz, Cyfrowa, Pierścienie i Słowa.
- **Animacja** działa tylko przy włączonym ekranie i zużywa nieco więcej baterii. Możesz ją wyłączyć albo zezwolić na nią tylko przy ładowaniu. Poniżej 20% zatrzymuje się sama. Ograniczenie do ładowania nie dotyczy aplikacji Pogoda, ale próg 20% już tak. Krótkie przejścia między ekranami i płynne zapalanie oraz gaszenie ekranu działają zawsze, chyba że wyłączysz animację: wtedy wszystko przełącza się od razu, a linia przy przytrzymaniu i przyciemnienie przed uśpieniem się nie pojawiają.
- **Czerwień nocą** zmienia ekran na czerwony od 23 do 7. Jeśli w nocy wybierzesz inny motyw, wyłączy się do następnej nocy.

## Pionowo na biurku
![Dwanaście pionowych ekranów: tarcze, menu i aplikacje](docs/img/upright.png)

Ustaw **Ustawienia, Obrót ekranu** na 90° lub 270°, na zegarku albo w przeglądarce. Każda tarcza, menu i każda aplikacja mają wtedy własny układ pionowy. Przyciski działają tak samo jak wcześniej:

| Obrót ekranu | KEY1 | KEY2 | Zasilanie |
|---|---|---|---|
| **0°** poziomo | na prawo od ekranu | na górze | na dole |
| **90°** pionowo | pod ekranem | po prawej | po lewej |
| **180°** poziomo | na lewo od ekranu | na dole | na górze |
| **270°** pionowo | nad ekranem | po lewej | po prawej |

- Przy zasilaniu z USB zegar pozostaje włączony, a po minucie bez naciśnięcia przycisku przygasa. Na baterii ekran wyłącza się jak zwykle.
- Budzenie gestem też się obraca. W pionie nikt go jeszcze nie sprawdził na nadgarstku.

## Noszenie
- Dioda podczerwieni świeci Ci w rękę? Odwróć StickS3 w uchwycie i zmień **Obrót ekranu** z 0° na 180° lub z powrotem. Budzenie gestem obraca się razem z nim i działa tylko wtedy, gdy obraz jest ustawiony prosto.
- **Budzenie gestem** ma trzy poziomy: normalne, czułe i maks. (domyślny). Gdy włączony jest Tryb nocny, w nocy nie działa, podobnie jak szukanie trackerów i odświeżanie pogody. Wybierz niższy poziom, jeśli zegarek włącza się zbyt często.
- **Kroki** są liczone od około 8 kroków z rzędu, także gdy zegarek śpi.

## Podczerwień
- Przetestowano z telewizorem Samsung UE47ES7200 i telewizorem LG. Pozostałe marki używają znanych kodów, ale nie zostały jeszcze sprawdzone.
- Zmiana marki TV (w Ustawieniach) od razu wysyła kod włączania/wyłączania tej marki. Jeśli telewizor zareaguje, to właściwa marka.
- Skieruj na telewizor stronę z diodą podczerwieni (tę, na której widać światło).
- Nauka: trzymaj pilota w odległości około 30 cm i naciśnij krótko. Przy Samsungu, LG i większości innych marek wystarczy raz, przy pozostałych dwa razy.
- Nauka: zielona kropka przy przycisku oznacza, że używany jest Twój własny kod.
- Przystawka Google TV nie ma podczerwieni: użyj **Google TV** w menu (Bluetooth).

## Licencja
MIT, zobacz [LICENSE](LICENSE). Czcionki i biblioteki mają własne licencje, zobacz [THIRD_PARTY.md](THIRD_PARTY.md).
