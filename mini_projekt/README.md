# ÁLLÍTHATÓ DIGITÁLIS VISSZASZÁMLÁLÓ IDŐZÍTŐ OLED KIJELZŐVEL

## A PROJEKT CÉLJA

A projekt egy önálló, állítható digitális időzítő megvalósítása ADC, I2C, GPIO és TIM1 perifériák integrálásával.
A felhasználó potenciométerrel 5 és 120 másodperc közötti időt állíthat be, az OLED kijelző a hátralévő időt perc:másodperc formátumban, grafikus folyamatjelző sávval és állapotfelirattal jeleníti meg, az idő lejáratát villogó LED jelzi.

## FELHASZNÁLT PERIFÉRIÁK

| Periféria | Feladat | Konfiguráció |
| --- | --- | --- |
| ADC1 | Potenciométer kiolvasása | IN10, 12 bit, polling, 25 mintás átlagolás |
| I2C2 | SSD1306 OLED kezelése | 100 kHz, 7 bites cím: `0x3C`, 128×64 pixel |
| GPIO | Három nyomógomb és egy LED kezelése | Bemenetek: pull-down; LED: push-pull kimenet |
| TIM1 | Megszakításos időalap | 168 MHz, PSC = 16799, ARR = 99, 10 ms periódus |

## HARDVERES ÖSSZEÁLLÍTÁS

- Nucleo lap, OLED, 10 kΩ-os potenciométer, három nyomógomb és egy jelző LED szükséges.

| Eszköz | STM32 láb / táp |
| --- | --- |
| Potenciométer középső lába | `PC0` (`ADC1_IN10`) |
| Potenciométer szélső lábai | GND és 3,3 V |
| OLED SDA | `PF0` (`I2C2_SDA`) |
| OLED SCL | `PF1` (`I2C2_SCL`) |
| OLED tápellátása | 3,3 V és GND |
| START gomb | `PE2` (`BTN_START`) |
| PAUSE / RESUME gomb | `PE3` (`BTN_PAUSE`) |
| RESET gomb | `PE6` (`BTN_RESET`) |
| LED | `PD7` (`HMI_LED_1`) |

A gombok lenyomva 3,3 V-ra kapcsolják a bemenetet. A külső LED anódja a `PD7` lábra, katódja soros áramkorlátozó ellenálláson keresztül GND-re csatlakozik. Az I2C buszhoz 3,3 V-ra felhúzó ellenállások szükségesek. Minden eszköz közös GND-re csatlakozik.

## A RENDSZER 

| Állapot | Kijelzőfelirat | Működés |
| --- | --- | --- |
| Időbeállítás | `SET TIME` | A potenciométerrel kiválasztható az idő. |
| Visszaszámlálás | `RUNNING` | START után csökken a hátralévő idő; a potenciométer állása nem módosítja. |
| Szünet | `PAUSED` | PAUSE megállítja, újabb PAUSE folytatja a számlálást. |
| Lejárat | `TIME IS UP!` | A kijelző 00:00 értéket mutat, a LED 500 ms-onként állapotot vált. |

A RESET gomb bármely állapotból visszatér az időbeállításhoz, újra beolvassa a potenciométert és kikapcsolja a LED-et.

## A RENDSZER MŰKÖDÉSE

A rendszer bekapcsolásakor inicializálódnak a mikrovezérlő perifériái, az OLED kijelző és a visszaszámláláshoz szükséges időzítő.

- **Időbeállítás:** A potenciométer elforgatásával megváltozik az ADC bemenetére érkező analóg feszültség, az ADC a mért értéket digitalizálja, a program 25 mintát átlagol, majd az eredményt 5 és 120 másodperc közötti időértékké alakítja. A beállított idő az I2C kommunikáción keresztül megjelenik az OLED kijelzőn, perc:másodperc formátumban.

- **Visszaszámlálás indítása:** A START nyomógomb lenyomásakor a rendszer eltárolja a kiválasztott időt, és elindítja a visszaszámlálást. A TIM1 időzítő 10 ms-onként megszakítást generál, amely a visszaszámlálás időalapját biztosítja. Az OLED kijelzőn folyamatosan frissül a hátralévő idő és a grafikus folyamatjelző sáv.

- **Szüneteltetés és folytatás:** A PAUSE nyomógomb lenyomásakor a visszaszámlálás megáll, a rendszer megőrzi a hátralévő időt, a kijelzőn pedig a `PAUSED` felirat jelenik meg, majd a gomb ismételt lenyomásakor a visszaszámlálás a megállított értéktől folytatódik.

- **Az idő lejárata:** Amikor a hátralévő idő eléri a nullát, az OLED kijelzőn a `00:00` érték és a `TIME IS UP!` felirat jelenik meg. A GPIO kimenetre csatlakoztatott LED 500 ms-onként állapotot vált, tehát villogni kezd, ezzel jelezve az idő lejáratát.

- **Alaphelyzetbe állítás:** A RESET nyomógomb lenyomásakor a rendszer visszatér az időbeállítási állapotba, kikapcsolja a LED-et, ismét beolvassa a potenciométer aktuális értékét, és lehetővé teszi egy új visszaszámlálás indítását.


## A RENDSZER MŰKÖDÉSÉNEK BEMUTATÁSA

Az alábbi videó a megvalósított digitális visszaszámláló
rendszer működésének egy részletét szemlélteti.

[Működési videó megtekintése](./mukodes_reszlet.mp4)