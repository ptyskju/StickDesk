![StickWatch Ptyskju version, smartwatch-firmware voor de M5Stack StickS3](docs/img/banner.jpg)

# StickWatch Ptyskju version

Een smartwatch voor de **M5Stack StickS3**, liggend op je pols of rechtop op je bureau. Met elf wijzerplaten, negen kleurenthema's, bewegende achtergronden, defensieve wifi- en bluetooth-hulpmiddelen, een tv-afstandsbediening en meer. In het Nederlands, Engels en Pools.

[English](README.md) · [Polski](README.pl.md)

![De elf wijzerplaten](docs/img/faces.gif)

![Bewegende achtergronden](docs/img/motion.gif)

## Wijzigingen ten opzichte van het hoofdproject

Vergeleken met [StickWatch van Badwordz](https://github.com/Badwordz/StickWatch) 1.1.0:

| | Hoofdproject | Deze versie |
|---|---|---|
| **Instellingen** | Op het horloge | Ook in je browser, via het wifi van het horloge of je eigen wifi |
| **Menu en wijzerplaten** | Altijd alles | Zet functies en wijzerplaten uit die je niet gebruikt |
| **Chromecast** | Niet aanwezig | Afspelen, pauzeren, spoelen en stoppen via wifi |
| **Weer** | Niet aanwezig | Het weer nu en de komende uren, met een hond die zich erop kleedt |
| **Pomodoro** | Niet aanwezig | Timer voor werk en pauze met drie keuzes die je in de browser wijzigt |
| **Dobbelen** | Niet aanwezig | Eén of twee dobbelstenen, een munt of een getal van 1 tot 100 |
| **Knoppen** | Eén vaste indeling | Twee knoppensets: `default`, zoals het hoofdproject, en `ptyskju-variation` |
| **Stand van het scherm** | Liggend, op twee manieren | Ook [rechtop](#rechtop-op-je-bureau), met een eigen indeling voor elke wijzerplaat en app |
| **Eigen stukjes op een wijzerplaat** | Niet aanwezig | Kies in je browser wat elke wijzerplaat toont |
| **Wijzerplaten en thema's** | Negen wijzerplaten, acht thema's | Twee extra wijzerplaten, Dubbele console en Systemen, en een LCARS-thema voor alle wijzerplaten die het thema volgen |

## Installeren
Open **https://ptyskju.github.io/StickWatch-Ptyskju-version/** in Chrome of Edge op een computer en druk op Install. Zo bijwerken bewaart je instellingen, zolang je "erase device" niet aanvinkt.

In het menu zitten twee afstandsbedieningen voor je tv naast Infrarood: **Google TV** via bluetooth, voor Google TV en Android TV, en [Chromecast](#chromecast) via wifi. Ze werken om de beurt: open je Google TV, dan stopt de verbinding met de Chromecast.

De pagina wordt door de GitHub Action gebouwd bij elke merge naar `main`, of met de hand via **Actions, Firmware, Run workflow**. Zie [Builds and releases](README.md#builds-and-releases).

Dit is een fork van [StickWatch van Badwordz](https://github.com/Badwordz/StickWatch).

Dit vervangt de firmware op je StickS3. De fabrieksfirmware zet je terug via de website van M5Stack, [burner.m5stack.com](https://burner.m5stack.com/).

Wordt de StickS3 niet gevonden? Maak hem bij de knoppenset `ptyskju-variation` wakker met KEY1, of zet hem aan, terwijl hij aan de USB-kabel zit, en probeer het opnieuw. Die set zet de downloadstand via de knop op slot. Volgens M5Stack gaat dat slot pas open als de voedingschip helemaal zonder stroom zit, dus ook niet als je `default` kiest of andere firmware installeert. Anders: houd de aan/uit-knop aan de zijkant ingedrukt tot de groene led knippert: ongeveer 2 seconden. Dat werkt als het horloge uit staat of slaapt. Blijft het scherm na het installeren zwart, druk dan één keer kort op de aan/uit-knop.

## Eerste keer starten
1. Scan de QR-code op het horloge met je telefoon.
2. Kies je wifi-netwerk op de pagina die opent en vul het wachtwoord in.
3. Het horloge zet de tijd goed. Tijdzone, 12- of 24-uursklok, taal en een globale plaats komen van je telefoon.

De taal wijzig je later bij Instellingen, Taal.

## Instellen in je browser

![De instellingenpagina: thema's, wijzerplaten en apps, elk met een voorbeeld](docs/img/settings-page.webp)

Open op het horloge **Instellingen, Wifi koppelen** en scan de QR-code. Tik op de pagina bovenaan op **Instellingen** (of ga naar `http://192.168.4.1/settings`).

- Alles uit het instellingenmenu staat er, plus de wijzerplaat, wektijd en wekdagen, je stappendoel en je plaats voor zonsopkomst en -ondergang. Wijzigingen gelden meteen.
- **Uiterlijk:** de pagina en alle voorbeelden krijgen de kleuren van het gekozen thema.
- **Wijzerplaten:** tik op een wijzerplaat om die op het horloge te zetten. Wijzerplaten die uit staan, slaat het horloge over bij het doorbladeren. Je zet ze aan of uit in het bewerkscherm, achter de pen, of meerdere tegelijk bij **Wijzerplaten aan- of uitzetten**. Er blijft er altijd minstens één aan.
- **Stukjes:** elke wijzerplaat behalve Nixie heeft 2 tot 5 genummerde plekken, voor bijvoorbeeld stappen, accu, temperatuur, wind, datum of wekker. Tik op de pen naast een wijzerplaat voor het bewerkscherm, ook als die nu niet op het horloge staat. Het plaatje daar komt van het horloge zelf en toont de nummers; kies per nummer een stukje uit de lijst. De stukjes staan bij elkaar per bron: tijd en datum, weer en zon, apps en accu. In meters, ringen en balken passen alleen stukjes met een schaal. Rechtop geldt dezelfde keuze, op eigen plekken; Systemen heeft daar één extra plek in plaats van de datumbalk. Voor de weerstukjes is je plaats nodig. Een daarvan is de **weerhond**: de hond uit de app Weer, maar kleiner, voor plekken die hoog genoeg zijn.
- **Apps:** zet functies uit die je niet gebruikt. Ze verdwijnen uit het menu op het horloge; Instellingen blijft altijd staan. Wat bij een app hoort staat er direct onder: tv-merk, stappendoel, de drie Pomodoro-keuzes en de controle op trackers, die doorloopt als je de app Trackers uitzet.
- **Voorbeelden** laadt je telefoon of computer van de GitHub Pages van dit project, niet het horloge. Zonder internet, zoals vaak op het wifi van het horloge zelf, zie je eenvoudige plaatjes in de kleuren van het thema. De rest werkt gewoon. Staat het scherm rechtop, dan staan de voorbeelden en de tekening van de knoppen dat ook.
- De pagina werkt zolang het koppelscherm open staat. Dat sluit 5 minuten na je laatste wijziging.

**Via je eigen wifi:** is het horloge gekoppeld, ga dan naar **Instellingen, Web** en druk op KEY1. Op de tegel verschijnt het IP-adres van het horloge; typ dat in de browser van een apparaat op hetzelfde netwerk. Ga gerust terug naar de klok, daar zie je wijzigingen meteen. Druk op de tegel weer op KEY1 om het uit te zetten.

- Het gaat vanzelf uit 5 minuten nadat je de pagina voor het laatst opende of iets wijzigde, en als je een functie opent die de radio nodig heeft, zoals Wifi-scan. Het horloge blijft zolang wakker en dat kost accu.
- Er is geen wachtwoord: zolang het aan staat kan iedereen op je wifi de instellingen wijzigen. Je wifi-netwerken en wachtwoorden zijn daar niet te zien of te wijzigen.

## Knoppen
KEY1 is de grote knop voorop. Houd je de StickS3 rechtop met KEY1 onder het scherm, dan zit KEY2 rechts en de aan/uit-knop links. Kies een knoppenset bij **Instellingen, Knoppen** of op de instellingenpagina, waar een tekening laat zien wat elke knop doet. In beide sets gaat **lang KEY2** vanuit elk ander scherm naar de klok, tenzij je een sneltoets kiest.

**Sneltoets:** **lang KEY2** kan in beide sets vanaf elk scherm een app naar keuze openen. Druk in die app nog eens lang om naar de klok te gaan. Of kies **Klok**: dan ga je altijd meteen naar de klok. Je kiest dit op de instellingenpagina bij **Knoppen**; het horloge toont alleen de huidige keuze, bij **Instellingen, Sneltoets**. Een app die je in het menu hebt uitgezet kan ook.

**Stippen** laten zien dat je ergens doorheen kunt lopen: elke druk zet de actieve stip een plek verder. Tot en met vijf keuzes hebben elk een stip. Bij meer komt de actieve stip terug naar het midden en schuift de rij mee, zo kun je blijven rondgaan. Je ziet ze in het menu en bij Instellingen, Weer, Leren en lijsten. In `ptyskju-variation` ook bij de wifi-details, waar KEY2 naar het volgende netwerk gaat.

**Lang drukken op KEY1 of KEY2** laat onderaan het scherm een dunne lijn vollopen. Dat duurt een halve seconde: is de lijn vol, dan kun je loslaten. Zie je geen lijn, dan doet lang drukken met die knop daar niets bijzonders.

**Voordat het scherm uitgaat** op de accu, dimt het anderhalve seconde. Druk je dan op een knop, dan blijft het horloge alleen wakker en gebeurt er verder niets.

![Instellingen als tegels, met stippen in de balk](docs/img/settings.png)

**`ptyskju-variation`**
- **KEY1** kiest, schakelt, start en stopt, en opent op de klok het menu. Houd hem bij Instellingen ingedrukt om naar de volgende pagina te springen.
- **KEY2** gaat naar de volgende wijzerplaat, menukeuze, instelling of optie. Bij Memo: afspelen. Stopwatch: ronde of wissen. Timer en Pomodoro: andere tijd, als hij stilstaat. Dobbelen: volgende keuze. Trackers: tag negeren.
- **Aan/uit-knop** gaat één scherm terug. Houd hem 3 seconden vast en laat los om het horloge uit te zetten.

**`default`** werkt zoals het hoofdproject. De aan/uit-knop herstart dan het horloge, dubbel drukken zet het uit en 2 seconden vasthouden start de downloadstand.

| Waar | KEY1 | Lang KEY1 | KEY2 |
|---|---|---|---|
| Klok | menu | volgend kleurenthema | volgende wijzerplaat (lang: sneltoets, of zonder sneltoets de volgende cijferstijl) |
| Menu | openen | openen | volgende |
| Lijsten | volgende regel | details (wifi) | terug |
| Infrarood | versturen | terug | volgende functie |
| Google TV | versturen | terug (niet verbonden: opnieuw koppelen) | volgende functie |
| Chromecast | versturen, apparaat kiezen | terug | volgende functie, volgend apparaat |
| Knop leren | volgende knop | volgende knop | terug |
| Memo | opnemen / stop | afspelen | terug |
| Weer | nu bijwerken | volgende: hoogste en laagste, gevoel, wind, regen | terug |
| Stopwatch | start / stop | ronde / wissen | terug |
| Timer | start / pauze | andere tijd | terug |
| Pomodoro | start / stop | volgende keuze | terug |
| Dobbelen | gooien | volgende keuze | terug |
| Trackers | zoeken | tag negeren | terug |
| Instellingen | wijzigen | terug | volgende |

**Aan/uit-knop bij `ptyskju-variation`:** vasthouden start nooit de downloadstand, ook niet als het horloge slaapt of uit staat; de webflasher regelt dat zelf via USB. Slaapt het horloge (scherm uit), dan herstart een druk op deze knop in beide sets het horloge; een lopende Pomodoro gaat door. Wekken gaat sneller met KEY1 of KEY2. Heeft de voedingschip firmware ouder dan 6 (onderaan de instellingenpagina, `PM1 hardware.firmware`), dan zet niet vasthouden maar **dubbel drukken** het horloge uit.

## Chromecast
![Het scherm Chromecast](docs/img/chromecast.png)

Bedient via wifi wat er gecast wordt, welke telefoon of app het ook startte: start/pauze, 10 seconden terug, 30 seconden verder en stoppen met casten. Met de laatste knop kies je een ander apparaat.

- Het horloge moet gekoppeld zijn met hetzelfde wifi-netwerk als de Chromecast.
- Bij één enkel apparaat verbindt het vanzelf. Zijn er meer, dan kies je er één; de volgende keer gaat het horloge daar meteen naartoe.
- Een grijze knop kan nu niet: er speelt niets, of de app staat het niet toe. Spoelen werkt bij de meeste live-uitzendingen niet.
- **Stop casten** sluit de app op de Chromecast.
- De eerste keer verbinden duurt een paar seconden. Daarna onthoudt het horloge je router en de Chromecast, en hoeft het die niet meer te zoeken.
- Na 45 seconden zonder knopdruk gaat het scherm uit, maar de verbinding blijft tot 10 minuten na je laatste druk staan, ook als je teruggaat naar de klok. Druk op een knop of draai je pols om verder te gaan. Dit kost extra batterij. Schermen die de radio nodig hebben, zoals Wifi-scan, verbreken de verbinding.
- Tot een uur nadat je een verbonden Chromecast hebt gebruikt, verbindt het horloge alvast als je het wekt. Een mislukte poging start dat uur niet, en lukt alvast verbinden niet, dan stopt het daarmee tot je Chromecast weer gebruikt.
- Zolang het horloge verbonden is, staat er linksboven in het menu een klein Chromecast-icoon, op de plek van de accu.
- Onder 15% batterij blijft het horloge niet verbonden en verbindt het ook niet alvast.
- Getest op een echte Chromecast.

## Weer
![De app Weer: zon, regen en sneeuw, en de hond die het weer ververst](docs/img/weather.gif)

![Het weer bij verschillende temperaturen, liggend en staand](docs/img/weather-screens.png)

- **Vul eerst je plaats in**, op de instellingenpagina bij **Systeem**: typ een plaatsnaam, druk op **Zoek** en kies hem uit de lijst, of vul breedtegraad en lengtegraad in. Zoeken heeft internet nodig, dus open de pagina dan via je eigen wifi; je browser zoekt de naam op bij Open-Meteo. Het horloge toont je keuze bij **Instellingen, Plaats**. De schatting uit de tijdzone van je telefoon wordt niet voor het weer gebruikt.
- De achtergrondkleur volgt de temperatuur, in acht stappen van onder −10 °C tot 30 °C en hoger. Elk thema heeft eigen kleuren; Zwart-wit blijft zwart.
- De hond draagt een grijze trui bij 5 °C en lager, en een rode jas onder 0 °C. Hij kan ook op elke wijzerplaat behalve Nixie staan, in dezelfde kleren: kies het stukje **Weerhond** op de instellingenpagina. Zonder weer zie je daar alleen zijn silhouet.
- **Meer schermen:** houd **KEY1** ingedrukt (`ptyskju-variation`: druk op **KEY2**) voor de hoogste en laagste temperatuur van vandaag, de gevoelstemperatuur, de wind, de kans op regen of sneeuw, en terug naar de temperatuur. Elk scherm toont grote getallen, een advies en nog een feit. De stippen in de balk laten zien waar je bent.

  ![Hoogste en laagste, gevoelstemperatuur, wind en regen, liggend en staand](docs/img/weather-more.png)

- De kleur van die schermen zegt hoe erg het is: bij wind van groen naar rood, bij regen van droog naar zeer waarschijnlijk. De gevoelstemperatuur heeft de kleuren van de temperatuur. De kans op regen geldt voor dit uur; "weer droog" betekent minstens twee droge uren achter elkaar.
- Onderaan het hoofdscherm staan de komende uren, elk in de eigen kleur.
- Het horloge ververst het weer elke 30 minuten, ook als het slaapt. Bij **Apps** op de instellingenpagina kies je elke 15 minuten, elk uur, elke 3 uur of alleen bij openen. Vaker kost meer accu.
- Met **Nachtrust** aan ververst het niet van 23 tot 7 uur. **KEY1** in de app werkt het weer altijd meteen bij: het weer blijft in beeld en de hond toont puntjes zolang het bezig is, daarna een vinkje of een kruisje. Op de andere weerschermen staan die onderaan.
- Zonder wifi gaat het verder met de laatste verwachting, tot ongeveer een dag. Staat er een tijd achter het weer, zoals "Regen · 14:05", dan is het sindsdien niet bijgewerkt. Is je wifi niet te vinden, dan probeert het horloge het steeds minder vaak, tot elke 2 uur, totdat je de app opent.
- Zet je de app uit in het menu, dan stopt ook het verversen, behalve als het je sneltoets is of als je wijzerplaat het weer toont.
- °C of °F kies je bij **Instellingen, Temperatuur**, en km/u, m/s of mph bij **Instellingen, Windsnelheid**. Het weer beweegt ook op de accu als **Beweging** alleen aan de lader mag. Het stopt onder 20% accu, of met Beweging uit.
- Het weer komt van [Open-Meteo](https://open-meteo.com/) (CC BY 4.0). Het horloge stuurt je plaats, afgerond op ongeveer 1 km, en verder niets over jou. Net als elke website ziet het ook je IP-adres.

## Pomodoro
![De Pomodoro-timer](docs/img/pomodoro-timeline.png)

- **KEY1** start en stopt. Na een stop gaat hij verder waar hij was.
- **Lang KEY1** (`ptyskju-variation`: **KEY2** als hij stilstaat) kiest de volgende keuze: 25/5, 50/10 of 90/15 minuten werk en pauze. De tijd begint dan opnieuw.
- **KEY2** (`ptyskju-variation`: de aan/uit-knop) gaat terug naar het menu.
- De pauze begint vanzelf. Na de pauze wacht het horloge op KEY1. De ring om de tijd vult zich van bovenaf met de klok mee: eerst het werk, dan de pauze in een eigen kleur.
- De drie keuzes wijzig je op de instellingenpagina bij **Apps**, Pomodoro: 1 tot 99 minuten.

## Dobbelen
![Dobbelen, met twee stenen](docs/img/dice.png)

- **KEY1** gooit. De uitslag is helder; tijdens het rollen en voor de eerste worp is hij gedimd.
- **Lang KEY1** (`ptyskju-variation`: **KEY2**) kiest de volgende: één steen, twee stenen, munt (K is kop, M is munt) of een getal van 1 tot 100.
- Het horloge onthoudt je keuze en de laatste uitslag tot het herstart of uitgaat.

## Uiterlijk
- **Thema** en **Cijfers** kies je bij Instellingen, of met lang drukken op de klok. Het thema kleurt ook het menu en alle apps. Nixie en Horizon houden hun eigen kleuren.
- **LCARS:** de wijzerplaten Dubbele console en Systemen lijken op de panelen uit Star Trek. Ze werken met elk thema; het thema LCARS geeft ze de kleuren uit de serie.
- **Achtergrond:** Sterren, Golven, Sneeuw, Coderegen of Noorderlicht, op Toeren, Digitaal, Ringen en Woorden.
- **Beweging** loopt alleen als het scherm aan is en kost iets extra accu. Je kunt het uitzetten of alleen aan de lader toestaan. Onder 20% stopt het vanzelf. De beperking tot de lader geldt niet voor de app Weer, de grens van 20% wel. De korte bewegingen tussen schermen en het licht dat langzaam aan- en uitgaat werken altijd, behalve met Beweging uit: dan wisselt alles in één keer, en zie je ook de lijn bij lang drukken en het gedimde scherm voor het slapen niet.
- **Nachtrood** maakt het scherm van 23 tot 7 uur rood. Kies je 's nachts zelf een thema, dan blijft het uit tot de volgende nacht.

## Rechtop op je bureau
![Twaalf staande schermen: wijzerplaten, het menu en apps](docs/img/upright.png)

Zet **Instellingen, Scherm draaien** op 90° of 270°, op het horloge of in je browser. Elke wijzerplaat, het menu en elke app krijgen dan een eigen staande indeling. De knoppen doen hetzelfde als eerst:

| Scherm draaien | KEY1 | KEY2 | Aan/uit |
|---|---|---|---|
| **0°** liggend | rechts van het scherm | boven | onder |
| **90°** rechtop | onder het scherm | rechts | links |
| **180°** liggend | links van het scherm | onder | boven |
| **270°** rechtop | boven het scherm | links | rechts |

- Aan de USB-kabel blijft de klok aan; na een minuut zonder knopdruk wordt hij gedimd. Op de accu gaat het scherm gewoon uit.
- Pols optillen draait mee. Rechtop is dat nog niet op een pols geprobeerd.

## Dragen
- Schijnt de infrarood-led tegen je arm? Draai de StickS3 om in de houder en zet **Scherm draaien** van 0° op 180°, of terug. Pols optillen draait dan mee en werkt alleen als het beeld niet ondersteboven staat.
- **Pols optillen** heeft drie standen: normaal, gevoelig en extra (standaard). Met Nachtrust aan staat het 's nachts uit, net als trackerscans en het verversen van het weer. Kies een lagere stand als het horloge te vaak aangaat.
- **Stappen** tellen vanaf ongeveer 8 stappen achter elkaar, ook als het horloge slaapt.

## Infrarood
- Getest met een Samsung UE47ES7200 en een LG-tv. De andere merken gebruiken bekende codes, maar zijn nog niet geprobeerd.
- Tv-merk wijzigen (Instellingen) stuurt meteen aan/uit van dat merk. Gaat je tv aan of uit, dan is dat het goede merk.
- Richt de kant met de IR-led (waar je het licht ziet) op de tv.
- Leren: houd de afstandsbediening op ongeveer 30 cm en druk kort. Bij Samsung, LG en de meeste andere merken is één keer genoeg, bij de rest twee keer.
- Leren: een groen bolletje bij een knop betekent dat je eigen code gebruikt wordt.
- Een Google TV-kastje heeft geen infrarood: gebruik **Google TV** in het menu (bluetooth).

## Licentie
MIT, zie [LICENSE](LICENSE). Lettertypen en bibliotheken hebben hun eigen licentie, zie [THIRD_PARTY.md](THIRD_PARTY.md).
