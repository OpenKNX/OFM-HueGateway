# Applikationsbeschreibung Philips Hue Gateway Modul

Das OFM-HueGatewayModule verbindet Philips Hue Leuchten mit dem KNX-Bus.
Die Kommunikation erfolgt über die Hue Bridge (Hue API v2).

# Applikationsprogramm

## Inhaltsverzeichnis

- [Allgemein](#allgemein)
- [Unterstützte Geräte](#unterstützte-geräte)
- [Bridge-Konfiguration](#bridge-konfiguration)
- [Inbetriebnahme](#inbetriebnahme)
- [Kanal 1-n (Hue Ziele)](#kanal-1-n-hue-ziele)
- [Lichtmanager](#lichtmanager)
- [Kommunikationsobjekte](#kommunikationsobjekte)
- [Projektierungsbeispiele](#projektierungsbeispiele)
- [Performance-Empfehlungen](#performance-empfehlungen)
- [Häufige Fehler und Lösungen](#häufige-fehler-und-lösungen)
- [Inbetriebnahme-Checkliste](#inbetriebnahme-checkliste)

### ETS Konfiguration

Übersicht der Konfigurationsseiten der ETS-Applikation und Links zur jeweiligen Detailbeschreibung:

* [**Bridge-Konfiguration**](#bridge-konfiguration)
  * [Bridge Erkennung](#bridge-erkennung) / [Bridge IP-Adresse](#bridge-ip-adresse)
  * [Erstinbetriebnahme und Authentifizierung](#erstinbetriebnahme-und-authentifizierung)
  * [Nächste Schritte nach dem Pairing](#nächste-schritte-nach-dem-pairing)
  * [LED-Signale](#led-signale)
  * [Zugriff auf das Webinterface](#zugriff-auf-das-webinterface)
  * [Authentication zurücksetzen](#authentication-zurücksetzen)
  * [Pairing-Zeitfenster](#pairing-zeitfenster)
  * [Status Verbindung](#status-verbindung)
  * [Einschaltverhalten](#einschaltverhalten)
  * [Korrektur nach weichem Ausschalten](#korrektur-nach-weichem-ausschalten)
  * [Relatives Dimmen](#relatives-dimmen)
  * [Hue Szenen aktivieren](#hue-szenen-aktivieren)
* [**Inbetriebnahme**](#inbetriebnahme)
  * [Räume und Zonen zuordnen](#räume-und-zonen-zuordnen)
* [**Kanalauswahl**](#kanalauswahl)
* [**Kanal 1-n (Hue Ziele)**](#kanal-1-n-hue-ziele)
  * [Beschreibung](#beschreibung)
  * [Suspendiert](#suspendiert)
  * [Zieltyp](#zieltyp)
  * [Hue Ziel (Light-/Room-/Zone-ID)](#hue-ziel-light-room-zone-id)
  * [Hue Ziel (Geräte-ID)](#hue-ziel-geräte-id)
  * [Hue Lampen-ID (UUID)](#hue-lampen-id-uuid)
  * [Gerätetyp](#gerätetyp)
  * [Optionale Kommunikationsobjekte](#optionale-kommunikationsobjekte)
    * [Gerät erreichbar verwenden](#gerät-erreichbar-verwenden) / [Batterie verwenden](#batterie-verwenden) / [Temperatur verwenden](#temperatur-verwenden) / [Helligkeit verwenden](#helligkeit-verwenden) / [Sabotage verwenden](#sabotage-verwenden)
  * [**Taster/Schalter – Konfiguration**](#tasterschalter--konfiguration)
    * [Taste Kurzdruck](#taste-kurzdruck) / [Taste Langdruck](#taste-langdruck)
    * [Drehregler](#drehregler)
  * [Lampentyp](#lampentyp)
  * [Synchronisationsrichtung](#synchronisationsrichtung)
  * [Polling-Intervall](#polling-intervall)
  * [Statusverhalten bei Zieltyp Raum/Zone](#statusverhalten-bei-zieltyp-raumzone)
  * [Minimale Helligkeit](#minimale-helligkeit)
  * [**Szenensteuerung**](#szenensteuerung)
  * [**Szenensteuerung Steckdose**](#szenensteuerung-steckdose) / [Szenen Steckdose](#szenen-steckdose)
  * [Lichtmanager Zuordnung](#lichtmanager-zuordnung)
  * [Sperre (kanal-spezifisch)](#sperre-kanal-spezifisch)
  * [Lichtmanager nach manueller Verstellung sperren](#lichtmanager-nach-manueller-verstellung-sperren)
* [**Lichtmanager**](#lichtmanager)
  * [Hue Szenen (global)](#hue-szenen-global)
  * [Human Centric Lighting](#human-centric-lighting)

<!-- DOC -->
## Allgemein

(c) OpenKNX, Steffen Rittmeier 2026

Die vollständige Projektdokumentation ist unter https://github.com/OpenKNX/OFM-HueGateway verfügbar.

Das Modul übernimmt die Kopplung:

`KNX Telegramm` → `OFM-HueGatewayModule` → `Hue Bridge API` → `Hue-Leuchte`

und für Rückmeldungen:

`Hue-Leuchte/Bridge` → `OFM-HueGatewayModule` → `KNX Status-KO`

**Wichtig:**
- Das Modul verwendet Hue API v2.
- Parameter und KOs müssen in ETS konsistent projektiert werden.
- Logikfunktionen (Szenenlogik, Zentralfunktionen) gehören in dedizierte Logikmodule.

<!-- DOC -->
## Unterstützte Geräte

Das Modul arbeitet generisch auf Basis der Hue API v2 Ressourcentypen.
Es werden **alle Geräte** unterstützt, die an einer Hue Bridge (Zigbee) angelernt sind und dort die entsprechenden API-Ressourcen bereitstellen.
Eine Prüfung auf bestimmte Modell- oder Herstellernamen findet nicht statt – entscheidend ist ausschließlich der vom Bridge gemeldete Ressourcentyp.

### Gerätekategorien im Modul

| ETS-Gerätetyp | Hue API v2 Ressource | Erkennung | KNX-Funktionen |
|---|---|---|---|
| **Licht** | `light` | Alle Light-Ressourcen ohne Steckdosen-Archetype | Schalten, Dimmen, Farbtemperatur, RGB (je nach Fähigkeit) |
| **Steckdose** | `light` + Archetype enthält *plug*, *socket* oder *outlet* | Archetype-Substring-Prüfung | Schalten Ein/Aus |
| **Taster/Schalter** | `button`, `relative_rotary` | Service-Typ einer Geräte-Ressource | Tastenereignisse (Kurz-/Langdruck), Drehregler |
| **Bewegungsmelder** | `motion` | Service-Typ einer Geräte-Ressource | Präsenz, optional Temperatur, Helligkeit, Batterie |
| **Kontaktsensor** | `contact_sensor` | Service-Typ einer Geräte-Ressource | Kontaktstatus, optional Manipulation, Batterie |
| **Raum/Zone** | `grouped_light` | Aggregierte Lichtressource eines Raumes oder einer Zone | Schalten, Dimmen, Farbtemperatur, RGB (je nach enthaltenen Leuchten) |

Die Fähigkeiten einer Leuchte (dimmbar, Farbtemperatur, Farbe) werden automatisch anhand der von der Bridge gemeldeten JSON-Felder erkannt:

| Lampentyp in ETS | Voraussetzung auf Bridge-Seite |
|---|---|
| Ein/Aus | Nur `on/off`-Feld vorhanden |
| Dimmbar | `dimming`-Feld vorhanden |
| Farbtemperatur | `color_temperature`-Feld vorhanden (Mirek 153–500) |
| Farbe (RGB) | `color`-Feld vorhanden (CIE 1931 XY) |

### Philips Hue Produkte (Signify)

#### Leuchten

| Produktreihe | Typ | Lampentyp in ETS | Getestet |
|---|---|---|---|
| Hue White | E27, E14, GU10, A19, BR30, PAR38 | Dimmbar | Ja |
| Hue White Ambiance | E27, E14, GU10, A19, BR30, Lightstrip | Farbtemperatur | Ja |
| Hue White and Color Ambiance | E27, E14, GU10, A19, BR30, Lightstrip Plus | Farbe (RGB) | Ja |
| Hue Filament | ST64, G93, G125, A60, ST72, T75 | Farbtemperatur | Nein |
| Hue Lightguide | Ellipse, Triangle, Globe | Farbe (RGB) | Nein |
| Hue Gradient Lightstrip | Lightstrip, Signe Tisch-/Stehleuchte, Tube | Farbe (RGB) | Ja |
| Hue Play | Light Bar | Farbe (RGB) | Nein |
| Hue Go | Portable | Farbe (RGB) | Nein |
| Hue Iris | Tischleuchte | Farbe (RGB) | Nein |
| Hue Bloom | Tischleuchte | Farbe (RGB) | Nein |
| Hue Centura | Einbaustrahler | Farbe (RGB) | Nein |
| Hue Fugato | Deckenstrahler | Farbe (RGB) | Nein |
| Hue Perifo | Schienensystem | Farbe (RGB) | Nein |
| Hue Xamento | Badezimmer-Einbaustrahler | Farbe (RGB) | Nein |
| Hue Aurelle | Deckenleuchte (Panel) | Farbtemperatur | Ja |
| Hue Being, Fair, Still | Deckenleuchten | Farbtemperatur | Nein |
| Hue Cher, enrave | Pendelleuchten | Farbtemperatur | Nein |
| Hue Outdoor (Lily, Calla, Appear, Nyro, Impress, Econic, Resonate, Attract, Lucca, Turaco, Daylo) | Außenleuchten | je nach Modell: Farbtemperatur oder Farbe (RGB) | Nein |

#### Smart Plugs

| Produkt | Archetype | Lampentyp | Getestet |
|---|---|---|---|
| Hue Smart Plug (EU) | `plug` | Steckdose (Ein/Aus) | Nein |

#### Sensoren

| Produkt | Hue API Ressource | Zusatzdaten | Getestet |
|---|---|---|---|
| Hue Motion Sensor (Indoor) | `motion` | Temperatur, Helligkeit, Batterie | Nein |
| Hue Outdoor Sensor | `motion` | Temperatur, Helligkeit, Batterie | Nein |
| Hue Secure Contact Sensor | `contact_sensor` | Temperatur, Manipulation, Batterie | Nein |

#### Taster und Schalter

| Produkt | Tasten | Drehregler | Hue API Ressource | Getestet |
|---|---|---|---|---|
| Hue Dimmer Switch (V1/V2) | 4 | – | `button` | Ja |
| Hue Tap Dial Switch | 4 | 1 | `button` + `relative_rotary` | Ja |
| Hue Wall Switch Module | 2 | – | `button` | Nein |
| Hue Tap Mini | 4 | – | `button` | Nein |

### Friends of Hue (Zigbee Green Power)

Friends-of-Hue-Schalter werden vom Modul als **Taster/Schalter** mit `button`-Ressourcen erkannt.

| Hersteller | Produkt | Tasten | Getestet |
|---|---|---|---|
| Busch-Jaeger | Friends of Hue (1-fach, 2-fach) | 1–4 | Nein |
| Gira | Friends of Hue (1-fach, 2-fach) | 1–4 | Nein |
| JUNG | Friends of Hue (1-fach, 2-fach) | 1–4 | Nein |
| Niko | Friends of Hue (1-fach, 2-fach) | 1–4 | Nein |
| Vimar | Friends of Hue | 1–4 | Nein |
| Feller | Friends of Hue (Schweiz) | 1–4 | Nein |
| illumra | EnOcean/Zigbee Green Power Schalter | 1–4 | Nein |
| Senic / Nuimo | Friends of Hue Smart Switch | 1–4 | Nein |
| RunLessWire | Friends of Hue Click | 1–4 | Nein |

### Drittanbieter-Leuchten und -Steckdosen

Folgende Hersteller bieten Zigbee-Leuchtmittel und -Steckdosen an, die sich mit der Hue Bridge koppeln lassen.
Nach erfolgreicher Kopplung an der Bridge werden sie vom Modul wie native Hue-Leuchten bzw. -Steckdosen behandelt.

> **Hinweis:** Die Kompatibilität mit der Hue Bridge hängt vom jeweiligen Gerätemodell und der Firmware-Version ab.
> Offiziell von Signify unterstützte Drittanbieter sind mit (✓) markiert; bei übrigen Einträgen ist die Kopplung erfahrungsgemäß möglich, aber nicht von Signify garantiert.

#### Leuchten

| Hersteller | Beispiele | Hue-Bridge-Kompatibilität | Lampentyp | Getestet |
|---|---|---|---|---|
| innr | E27, E14, GU10, LED-Strips, Deckenleuchten | ✓ offiziell | je nach Modell: Dimmbar / CT / RGB | Nein |
| IKEA TRÅDFRI (DIRIGERA) | E27, E14, GU10, LED-Panels | erfahrungsgemäß (Touchlink) | je nach Modell: Dimmbar / CT / RGB | Nein |
| OSRAM/LEDVANCE Smart+ | E27, E14, GU10, LED-Strips (ältere ZLL-Modelle) | teilweise | je nach Modell: Dimmbar / CT / RGB | Nein |
| Müller-Licht tint | E27, E14, GU10, LED-Panels | teilweise | je nach Modell: Dimmbar / CT | Nein |
| GLEDOPTO | Zigbee LED-Controller (RGB, RGBW, CCT) | erfahrungsgemäß | CT / RGB | Nein |
| Sengled | Smart LED Bulbs (E27, BR30) | teilweise | Dimmbar / CT | Nein |
| Paulmann | SmartHome Zigbee Leuchtmittel | teilweise | je nach Modell: Dimmbar / CT | Nein |

#### Steckdosen

| Hersteller | Produkt | Hue-Bridge-Kompatibilität | Archetype | Getestet |
|---|---|---|---|---|
| innr | Smart Plug (SP 120, SP 220, SP 224) | ✓ offiziell | `plug` | Nein |
| OSRAM/LEDVANCE | Smart+ Plug | teilweise | `plug` | Nein |
| IKEA TRÅDFRI | ASKVADER Steckdose | erfahrungsgemäß (Touchlink) | `plug` | Nein |

### Hinweise zur Gerätekompatibilität

- **Entscheidend ist die Kopplung an der Hue Bridge**: Sobald ein Gerät dort angelegt ist, stellt die Bridge es über die API v2 bereit und das Gateway-Modul kann es nutzen.
- **Keine Modellprüfung im Code**: Das Modul prüft weder `model_id`, `manufacturer_name` noch `product_name`. Es arbeitet ausschließlich mit den API-Ressourcentypen (`light`, `button`, `motion`, `contact_sensor`, `relative_rotary`, `grouped_light`).
- **Steckdosen-Erkennung**: Smart Plugs werden an der Bridge als `light`-Ressource geführt. Das Modul unterscheidet sie anhand des Archetype-Feldes (Substring `plug`, `socket` oder `outlet`).
- **Zukünftige Geräte**: Neue Hue- oder Zigbee-Produkte, die sich an der Bridge anlernen lassen und Standard-Ressourcentypen verwenden, werden automatisch unterstützt – ohne Firmware-Update des Moduls.

<!-- DOC -->
## Bridge-Konfiguration

<!-- DOC Skip="1" -->
<kbd>![Seite Philips Hue, Allgemein](pics/hue-allgemein.png)</kbd>

<!-- DOC -->
### Bridge Erkennung

Legt fest, wie die Hue Bridge gefunden wird:
- **Automatisch (mDNS)**: empfohlener Standard.
- **Manuelle IP-Adresse**: für VLAN-/mDNS-Sonderfälle oder feste IP.

<!-- DOC -->
### Bridge IP-Adresse

Nur sichtbar bei **Manuelle IP-Adresse**.

Beispiel: `192.168.1.100`

<!-- DOC -->
### Erstinbetriebnahme und Authentifizierung

Die Inbetriebnahme kann auf drei Arten erfolgen:

#### Variante 1: Pairing auf der ETS-Seite Inbetriebnahme (empfohlen)
1. ETS-Download ausführen.
2. Auf der Seite **Inbetriebnahme** den Button **Pairing starten** drücken (Busverbindung erforderlich).
3. Innerhalb des Pairing-Fensters den Link-Button an der Hue Bridge drücken. Die ETS zeigt die verbleibende Zeit und meldet den Erfolg.
4. Das Modul speichert den App-Key persistent.

Ist die Bridge bereits gekoppelt, startet der Button kein neues Pairing. Für ein erneutes Pairing zuerst **Authentication zurücksetzen** oder eine der folgenden Varianten nutzen.

#### Variante 2: Pairing per ETS (Pairing Trigger KO)

1. ETS-Download ausführen.
2. Warten, bis das Modul die Bridge gefunden hat bzw. zur Bridge verbunden ist.
3. Auf das KO **Pairing Trigger** eine `1` senden.
4. Innerhalb des Pairing-Fensters den Link-Button an der Hue Bridge drücken.
5. Das Modul speichert den App-Key persistent.

#### Variante 3: Pairing per Webinterface

1. Webinterface öffnen: `http://<IP-des-OpenKNX-Geräts>/hue`
2. **Kopplung starten** aufrufen (`/hue/pair`).
3. Innerhalb des Pairing-Fensters den Link-Button an der Hue Bridge drücken.
4. Auf der Statusseite den Verbindungsaufbau prüfen (`/hue/status`).
5. Das Modul speichert den App-Key persistent.

Hinweise zu Zuständen und Fortschritt finden Sie unter [LED-Signale](#led-signale).

<!-- DOC -->
### Nächste Schritte nach dem Pairing

Nach erfolgreicher Kopplung (LED grün dauerhaft) erfolgt die eigentliche Gerätezuordnung:

1. In der ETS die Seite [**Inbetriebnahme**](#inbetriebnahme) öffnen, **Hue-Geräte laden** ausführen, Kanäle zuordnen und **Zuordnungen übernehmen**.
   Alternativ im WebUI **Hue-Geräte laden** öffnen (`http://<IP-des-OpenKNX-Geräts>/hue/scan`) und je Kanal **Zieltyp** und **Hue Ziel (Light-/Room-/Zone-ID)** von Hand eintragen.
2. Pro Kanal Lampentyp, Synchronisationsrichtung und Polling prüfen.
3. Download ausführen und Funktion testen (Schalten, ggf. Helligkeit/Farbtemperatur/RGB).

Empfehlungen für robuste Inbetriebnahme:
- Primär die jeweilige **ID (RID)** verwenden, nicht den Namen.
- Namen nur verwenden, wenn sie im Hue-System eindeutig sind.
- Bei Namen, die für Licht, Raum und Zone gleich lauten, kann ein Präfix die Suche eingrenzen: `room:<name>` bzw. `zone:<name>`. Eine ID braucht kein Präfix, sie ist eindeutig (zudem passt `room:`/`zone:` plus ID nicht in das 40-Zeichen-Feld).

Empfehlung: Erst mit 1-2 Kanälen testen, danach auf alle Kanäle ausrollen.

<!-- DOC -->
### LED-Signale

Die Status-LED zeigt den aktuellen Zustand während der Inbetriebnahme:

- **Blau schnell blinkend (~0,2 s):** Bridge-Suche aktiv (typisch bei mDNS).
- **Blau langsam blinkend (~1 s):** Pairing-Fenster aktiv, Link-Button jetzt drücken.
- **Cyan schnell blinkend (~0,2 s):** Authentifizierung läuft.
- **Grün dauerhaft:** Verbindung zur Bridge steht, Modul betriebsbereit.
- **Rot blinkend (~0,5 s):** Verbindung zur Bridge verloren.
- **Rot blinkend (~1,5 s):** Bridge nicht erreichbar / nicht konfiguriert.

<!-- DOC -->
### Zugriff auf das Webinterface

Für Inbetriebnahme und Diagnose steht die Hue-Seite im OpenKNX WebUI bereit.

**Aufruf:**
- `http://<IP-des-OpenKNX-Geräts>/hue`

**Beispiel:**
- `http://192.168.1.100/hue`

Von dort aus sind die Seiten für Pairing, Status und Gerätescan direkt erreichbar.

**So finden Sie die Geräte-IP:**
- DHCP-/Client-Liste im Router
- ETS Diagnose / Netzwerkansicht
- Serielle Konsole (Ausgabe beim Start)

<!-- DOC -->
### Authentication zurücksetzen

Löscht den gespeicherten App-Key.
Anschließend ist eine erneute Authentifizierung erforderlich.

<!-- DOC -->
### Pairing-Zeitfenster

Legt fest, wie lange das Modul nach einem Pairing-Trigger auf den Link-Button der Hue Bridge wartet.

Hinweise:
- Bereich: `5..120 s`
- Standard: `30 s`
- Gilt sowohl für Pairing per ETS-KO als auch für das Pairing über das Webinterface.

<!-- DOC -->
### Status Verbindung

Blendet das KO **Bridge Verbindungsstatus** ein.
- `0`: keine Verbindung
- `1`: verbunden

<!-- DOC -->
### Einschaltverhalten

Globale Einstellung für die Übergangszeit bei Zustandswechseln aller Hue-Kanäle.

- **Einschaltgeschwindigkeit (Sekunden)**: Übergangszeit beim Wechsel von `Aus` nach `Ein`
- **Ausschaltgeschwindigkeit (Sekunden)**: Übergangszeit beim Wechsel von `Ein` nach `Aus`

Hinweise:
- Die Werte gelten für alle Kanäle (keine kanal-spezifische Einstellung).
- Die Einstellungen wirken sowohl mit als auch ohne aktive Lichtmanager-Zuordnung.
- Die Zeiten werden insbesondere beim Schalten sowie bei Helligkeitswerten verwendet, die ein automatisches Ein- oder Ausschalten auslösen.
- Reine Dimmänderungen ohne Zustandswechsel verwenden diese Parameter nicht automatisch.
- Standardwerte: `2 s` für Ein, `6 s` für Aus.
- Für typische Praxisanforderungen: Einschalten eher kurz, Ausschalten eher länger.
- Nach einem Ausschalten mit Überblendung merkt sich die Hue Bridge als letzte Helligkeit den Wert am Ende der Rampe, etwa 1 %. Beim Einschalten über KNX sendet das Gateway deshalb die zuletzt bekannte Helligkeit mit. Das Gateway speichert diesen Wert je Kanal im Flash, damit er auch nach einem Neustart oder Stromausfall gilt (bei Kanälen mit Lichtmanager nicht nötig, sie übernehmen dessen Wert). Ausschaltgeschwindigkeit `0 s` vermeidet die 1 % ganz, die Lampen gehen dann aber hart aus.

<!-- DOC -->
### Korrektur nach weichem Ausschalten

Nur sichtbar, wenn die **Ausschaltgeschwindigkeit** größer als `0 s` ist. Standard: deaktiviert.

Wird eine Lampe über KNX mit Überblendung ausgeschaltet und danach über die Hue-App, einen Hue-Schalter, eine Hue-Automation oder einen Sprachassistenten eingeschaltet, geht sie mit den von der Bridge gemerkten etwa 1 % an. Das Gateway ist an diesem Einschalten nicht beteiligt.

- **Deaktiviert**: Die Lampe bleibt bei etwa 1 %. Das Gateway übernimmt diesen Wert auch als zuletzt bekannte Helligkeit, bis die Helligkeit geändert wird.
- **Aktiviert**: Meldet die Bridge danach eine Helligkeit von höchstens 2 %, schickt das Gateway sofort die zuletzt bekannte Helligkeit (bei Kanälen mit Lichtmanager dessen Wert) mit der Einschaltgeschwindigkeit hinterher. Die Lampe geht kurz mit etwa 1 % an und blendet dann hoch.

Hinweise:
- Gilt für alle Kanäle, auch für Räume und Zonen.
- Die Korrektur greift nur, wenn das letzte Ausschalten ein Ausschalten mit Überblendung über KNX war. Nach einem Neustart des Gateways ist diese Information verloren; das erste Einschalten von außen wird dann nicht korrigiert.
- Wer eine Lampe von außen bewusst mit 1 % einschaltet (z. B. Hue-Szene als Nachtlicht), bekommt nach einem weichen Ausschalten über KNX ebenfalls die zuletzt bekannte Helligkeit.

<!-- DOC -->
### Relatives Dimmen

Legt fest, wie schnell ein relatives Dimmkommando (DPT 3.007) pro Schritt übernommen wird.

- **Dimmgeschwindigkeit (ms)**: Pause in Millisekunden zwischen zwei Dimm-Schritten.

Hinweise:
- Kleinere Werte = schnelleres Dimmen.
- Gilt für alle Kanäle mit Lampentyp `Dimmbar` oder höher.
- Standardwert: `120 ms`. Typischer Richtwert: `80..150 ms`.

<!-- DOC -->
### Hue Szenen aktivieren

Aktiviert die globale Szenen-Zuordnungsseite (Reiter **Hue Szenen**), auf der bis zu 8 Hue-Szenen-RIDs hinterlegt werden können.

- **Deaktiviert**: Der Szenen-Reiter ist ausgeblendet.
- **Aktiviert**: Der Reiter **Hue Szenen** erscheint und ermöglicht die Zuordnung von Hue-Szenen-RIDs zu den 8 globalen Szenen-Slots.

Hinweis: Kanalspezifische Szenensteuerung (DPT 18.001) wird separat je Kanal unter **Szenensteuerung** konfiguriert.

<!-- DOC -->
## Inbetriebnahme

Auf dieser Seite wird die Hue-Bridge gekoppelt, die Hue-Geräte werden direkt aus der ETS von der Bridge geladen und den Kanälen bzw. Szenen-Slots zugeordnet. Das WebUI wird dafür nicht benötigt.

Voraussetzungen:
- Das Gerät ist mit dieser Applikation programmiert.
- Die ETS hat eine Busverbindung zum Gerät.

Ablauf:
1. **Pairing starten**: Startet die Kopplung mit der Bridge. Innerhalb des Pairing-Zeitfensters den Link-Button an der Hue-Bridge drücken; die ETS zeigt die verbleibende Zeit und meldet den Erfolg im Pairing-Status. Ist die Bridge bereits gekoppelt, entfällt dieser Schritt (der Button startet dann kein neues Pairing).
2. **Hue-Geräte laden**: Das Gerät fragt die Bridge ab und überträgt Lichter, Schalter/Sensoren/Steckdosen und Szenen in die Tabellen. Die Abfrage dauert einige Sekunden. Bereits in den Kanälen eingetragene Ziel-IDs werden erkannt und in den Spalten *Kanal*, *Steuern als* und *Szenen-Slot* vorbelegt.
3. **Zuordnen**: Pro Gerät den Hue-Kanal wählen. Bei Lichtern zusätzlich wählen, ob das Licht selbst, sein Raum oder seine Zone gesteuert wird. Szenen werden einem der 8 Szenen-Slots zugeordnet.
4. **Zuordnungen übernehmen**: Überträgt in jeden gewählten Kanal den Gerätetyp, bei Licht den Zieltyp und die Ziel-ID. Leere Kanalbeschreibungen erhalten den Hue-Namen. Szenen-IDs werden in die Szenen-Slots geschrieben, die Hue Szenen werden dabei aktiviert.

<!-- DOC Skip="1" -->
Die Screenshots in dieser Beschreibung zeigen eine Beispielinstallation mit erfundenen Namen und IDs.

<!-- DOC Skip="1" -->
<kbd>![Seite Inbetriebnahme nach Pairing und Laden](pics/inbetriebnahme-uebersicht.png)</kbd>

Die Tabellen:

| Tabelle | Spalten |
|---|---|
| Lichter | Name, Licht-ID, Raum, Raum-ID, Zone, Zone-ID, Kanal, Steuern als (Licht/Raum/Zone) |
| Schalter, Sensoren und Steckdosen | Name, Typ, ID, Kanal |
| Szenen | Name, Raum, Szenen-ID, Szenen-Slot |

<!-- DOC Skip="1" -->
<kbd>![Tabelle Lichter mit Raum, Zone, Kanal und Steuern als](pics/inbetriebnahme-lichter.png)</kbd>

<!-- DOC Skip="1" -->
<kbd>![Tabelle Schalter, Sensoren und Steckdosen](pics/inbetriebnahme-zubehoer.png)</kbd>

<!-- DOC Skip="1" -->
<kbd>![Tabelle Szenen](pics/inbetriebnahme-szenen.png)</kbd>

### Räume und Zonen zuordnen

Räume und Zonen haben in der Tabelle *Lichter* **keine eigene Zeile**. Sie stehen als Spalten *Raum*, *Raum-ID*, *Zone* und *Zone-ID* bei jeder Lampe, die zu ihnen gehört.

Um einen Raum oder eine Zone auf einen Kanal zu legen:
1. Eine beliebige Lampe aus diesem Raum bzw. dieser Zone auswählen.
2. Bei dieser Lampe den Kanal wählen und *Steuern als* auf **Raum** bzw. **Zone** stellen.
3. Bei den übrigen Lampen desselben Raums bzw. derselben Zone den Kanal auf „–“ lassen.

Beim Übernehmen wird dann die Raum- bzw. Zonen-ID in den Kanal geschrieben, nicht die ID der Lampe. Im Beispiel oben steuert *Hue 2* über die Stehleuchte den ganzen Raum *Wohnzimmer* und *Hue 5* über die Leselampe die Zone *Erdgeschoss*.

Ein Raum oder eine Zone belegt nur einen Kanal, egal wie viele Lampen darin sind. Lampen, die immer gemeinsam geschaltet werden, sollten deshalb besser über ihren Raum oder ihre Zone angesteuert werden; das spart Kanäle.

<!-- DOC Skip="1" -->
<kbd>![Kanal Hue 2 mit Zieltyp Raum-ID nach dem Übernehmen](pics/kanal-raum-wohnzimmer.png)</kbd>

Das **Übernahme-Resultat** listet jeden geänderten Kanal und Slot auf. Ist ein Kanal oder Slot doppelt belegt, fehlt einem Licht der gewählte Raum bzw. die gewählte Zone oder ist ein Gerätetyp nicht zuordenbar, wird **nichts** übernommen und die Ursache angezeigt. Wird ein Licht über einen eigenen Kanal und zusätzlich über seinen Raum bzw. seine Zone gesteuert, erscheint ein Hinweis; die Zuordnung wird trotzdem übernommen.

<!-- DOC Skip="1" -->
<kbd>![Übernahme-Resultat mit Hinweis auf doppelte Steuerung](pics/inbetriebnahme-resultat.png)</kbd>

Hinweise:
- Die Tabellen werden nur im ETS-Projekt gespeichert und nicht in das Gerät geladen. Die übernommenen Werte werden erst mit dem nächsten Download wirksam.
- Namen und IDs in den Tabellen lassen sich markieren und kopieren (Strg+C), z. B. um eine ID von Hand in einen Kanal einzutragen. Änderungen in den Tabellen werden beim nächsten „Hue-Geräte laden" überschrieben; ID-Felder nehmen nur eine gültige Hue-ID an.
- Eine abgewählte Zuordnung (Kanal auf „–“) löscht keinen Kanal; bestehende Kanäle bleiben unverändert.
- Es werden bis zu 64 Lichter, 32 Schalter/Sensoren/Steckdosen und 64 Szenen angezeigt. Größere Installationen bitte über das WebUI (`http://<IP-des-OpenKNX-Geräts>/hue/scan`) einrichten.
- Hue-Steckdosen erscheinen nur unter *Schalter, Sensoren und Steckdosen*.
- Die Hue-Bridge selbst erscheint in der Tabelle *Schalter, Sensoren und Steckdosen* mit dem Typ *Sonstiges*, weil sie sich in der Hue API als Gerät meldet. Sie wird keinem Kanal zugeordnet und kann ignoriert werden.

## Kanalauswahl

Auf der Seite **Kanalauswahl** werden die Kanäle aktiviert. Sie steht direkt über dem ersten Kanal und zeigt je Kanal eine Zeile:

| Spalte | Bedeutung |
|---|---|
| **Kanal** | Feste Bezeichnung des Kanals (`Hue 1` … `Hue 64`) |
| **Gerätetyp** | `Deaktiviert` oder der Gerätetyp des Kanals (Licht, Bewegungsmelder, Taster/Schalter, Kontaktsensor, Steckdose) |
| **Beschreibung** | Freier Text des Kanals, auch bei `Deaktiviert` eingebbar |

Hinweise:
- Ein Kanal erscheint erst im Baum links, wenn ein Gerätetyp ungleich `Deaktiviert` gewählt ist. Beim ersten Öffnen ist kein Kanal aktiv.
- Der Gerätetyp lässt sich hier oder im Kanalkopf ändern; beide Felder sind synchron. Im Kanalkopf fehlt der Wert `Deaktiviert`, dort wird ein Kanal über die Kanalauswahl abgeschaltet.
- Suspendierte Kanäle (siehe [Suspendiert](#suspendiert)) bleiben in der Liste und im Baum, sind dort aber mit einem Sperrsymbol gekennzeichnet.
- Nur aktive Kanäle belegen Kommunikationsobjekte und werden von der Firmware verarbeitet.

<!-- DOC Skip="1" -->
<kbd>![Kanalauswahl mit den Kanälen der Beispielinstallation](pics/hue-kanalauswahl.png)</kbd>

<!-- DOC HelpContext="Kanal" -->
## Kanal 1-n (Hue Ziele)

Jeder Kanal steuert genau ein Hue-Ziel.

Mögliche Zieltypen:
- **Licht**
- **Raum**
- **Zone**

Die Zielzuordnung erfolgt primär über **Hue Ziel (Light-/Room-/Zone-ID)**.

<!-- DOC -->
### Beschreibung

Text des Kanals. Er steht im Kanalkopf an erster Stelle, erscheint im Baum links, in der Kanalauswahl und in den KO-Bezeichnungen.

Beispiele:
- Wohnzimmer
- Küche Decke
- Flur Spots

<!-- DOC -->
### Suspendiert

Nimmt einen projektierten Kanal vorübergehend außer Betrieb, ohne die Parametrierung zu verlieren.

- **Nein**: Der Kanal arbeitet normal.
- **Ja**: Die Firmware legt für diesen Kanal kein Gerät an, verarbeitet keine Telegramme und fragt die Bridge nicht ab. Kanalseite, Kommunikationsobjekte und alle Einstellungen bleiben erhalten.

Der Kanal bleibt im Baum sichtbar und wird dort mit einem Sperrsymbol (⛔) vor der Beschreibung gekennzeichnet. Wer einen Kanal dauerhaft nicht braucht, setzt den Gerätetyp in der [Kanalauswahl](#kanalauswahl) stattdessen auf `Deaktiviert`.

<!-- DOC -->
### Zieltyp

Legt fest, ob der Kanal ein **Licht**, einen **Raum** oder eine **Zone** steuert. Die Auswahl in der ETS lautet `Licht-ID`, `Raum-ID` oder `Zone-ID`.

Hinweis:
- Bei **Raum/Zone** wird intern auf `grouped_light` aufgelöst.
- Der Kanal bleibt damit auch bei Änderungen innerhalb des Raums/der Zone nutzbar.

<!-- DOC Skip="1" -->
<kbd>![Kanal mit Zieltyp Raum-ID](pics/kanal-raum-wohnzimmer.png)</kbd>

<!-- DOC -->
### Hue Ziel (Light-/Room-/Zone-ID)

Primäres Zielfeld für alle Zieltypen.

Verwenden Sie je nach Zieltyp:
- Light-ID oder Light-Name
- Room-ID oder Room-Name
- Zone-ID oder Zone-Name

Ermittlung über:
- ETS: Seite **Inbetriebnahme** (Hue-Geräte laden und zuordnen)
- Webinterface: `http://<IP-des-OpenKNX-Geräts>/hue/scan`
- Konsole: `hue scan`

Empfehlung:
- Für produktive Projekte bevorzugt die ID (RID) eintragen.
- Namen nur bei eindeutiger Benennung verwenden.

Hinweis: Die Scan-Seite listet Hue-Szenen gesondert auf. Deren IDs sind **keine** gültigen Ziele — ein Kanal mit einer Szenen-ID als Ziel wird nicht angelegt. Hue-Szenen werden über die Szenensteuerung eines Kanals abgerufen. Ein nicht auflösbares Ziel zeigt der Diagnosebericht (`/hue/diagnose.txt`) in der Kanalzeile mit `targetUnresolved=1`.

<!-- DOC HelpContext="Hue-Ziel-Light-Room-Zone-ID-oder-Name" -->
Primäres Zielfeld für alle Zieltypen. Akzeptiert sowohl eine numerische ID (RID) als auch einen eindeutigen Namen.

Verwenden Sie je nach Zieltyp:
- Light-ID oder Light-Name
- Room-ID oder Room-Name
- Zone-ID oder Zone-Name

Ermittlung über:
- ETS: Seite **Inbetriebnahme** (Hue-Geräte laden und zuordnen)
- Webinterface: `http://<IP-des-OpenKNX-Geräts>/hue/scan`
- Konsole: `hue scan`

Empfehlung:
- Für produktive Projekte bevorzugt die ID (RID) eintragen.
- Namen nur bei eindeutiger Benennung verwenden.

Hinweis: Die Scan-Seite listet Hue-Szenen gesondert auf. Deren IDs sind **keine** gültigen Ziele — ein Kanal mit einer Szenen-ID als Ziel wird nicht angelegt. Hue-Szenen werden über die Szenensteuerung eines Kanals abgerufen. Ein nicht auflösbares Ziel zeigt der Diagnosebericht (`/hue/diagnose.txt`) in der Kanalzeile mit `targetUnresolved=1`.
<!-- DOCEND -->

<!-- DOC -->
### Hue Ziel (Geräte-ID)

Zielfeld für Gerätetypen, die direkt auf ein einzelnes Hue-Gerät zeigen, insbesondere:

- Bewegungsmelder
- Taster/Schalter
- Kontaktsensor
- Steckdose

Verwenden Sie hier die von der Hue Bridge gemeldete Geräte-ID oder einen eindeutigen Gerätenamen.

Ermittlung über:
- ETS: Seite **Inbetriebnahme** (Hue-Geräte laden und zuordnen)
- Webinterface: `http://<IP-des-OpenKNX-Geräts>/hue/scan`
- Konsole: `hue scan`

Empfehlung:
- Für produktive Projekte bevorzugt die ID (RID) eintragen.
- Namen nur bei eindeutiger Benennung verwenden.

Hinweis:
- Im Unterschied zu **Hue Ziel (Light-/Room-/Zone-ID)** wird hier kein Raum/Zone-Ziel aufgelöst, sondern ein konkretes Hue-Gerät adressiert.

<!-- DOC HelpContext="Hue-Ziel-Geraete-ID-oder-Name" -->
Zielfeld für direkte Gerätezuordnung. Akzeptiert sowohl eine numerische Geräte-ID (RID) als auch einen eindeutigen Gerätenamen.

Gerätetypen:
- Bewegungsmelder
- Taster/Schalter
- Kontaktsensor
- Steckdose

Ermittlung über:
- ETS: Seite **Inbetriebnahme** (Hue-Geräte laden und zuordnen)
- Webinterface: `http://<IP-des-OpenKNX-Geräts>/hue/scan`
- Konsole: `hue scan`

Empfehlung:
- Für produktive Projekte bevorzugt die ID (RID) eintragen.
- Namen nur bei eindeutiger Benennung verwenden.
<!-- DOCEND -->

<!-- DOC -->
### Hue Lampen-ID (UUID)

Legacy-/Fallback-Feld für bestehende Projektierungen.

Für neue Projektierungen bitte **Hue Ziel (Light-/Room-/Zone-ID)** verwenden.

Gilt nur für Zieltyp **Licht**.

Hinweis:
- Dieses Feld dient primär der Migration älterer ETS-Projekte.

Ermittlung über:
- Webinterface: `http://<IP-des-OpenKNX-Geräts>/hue/scan`
- Konsole: `hue scan`
- Hue API v2 (`/clip/v2/resource/light`)

Wichtig: Die UUID muss je Kanal exakt zur gewünschten Leuchte passen.

<!-- DOC -->
### Gerätetyp

Legt fest, welche Art von Hue-Gerät der Kanal steuert. Je nach Gerätetyp werden unterschiedliche Parameter und KOs sichtbar. Der Wert steht sowohl in der [Kanalauswahl](#kanalauswahl) als auch im Kanalkopf; in der Kanalauswahl kommt zusätzlich der Wert `Deaktiviert` hinzu.

| Gerätetyp | Beschreibung | Verfügbare Funktionen |
|---|---|---|
| **Deaktiviert** *(nur Kanalauswahl)* | Kanal wird nicht verwendet | keine; der Kanal erscheint nicht im Baum |
| **Licht** | Hue-Leuchte (On/Off, Dimmbar, CT, RGB) | Schalten, Dimmen, CT, RGB, Szenen, HCL |
| **Steckdose** | Smart Plug | Schalten, Szenen |
| **Taster/Schalter** | Hue-Schalter mit Tasten | KOs je Taste (Kurz/Lang), Drehregler |
| **Bewegungsmelder** | Hue-Bewegungssensor | Präsenz-KO, optional Lux/Temperatur |
| **Kontaktsensor** | Hue-Tür-/Fensterkontakt | Kontakt-KO |

<!-- DOC -->
### Optionale Kommunikationsobjekte

Je nach Gerätetyp können zusätzliche Kommunikationsobjekte eingeblendet werden.

Typische optionale KOs sind:
- Gerät erreichbar
- Batterie
- Temperatur
- Helligkeit
- Sabotage

Die Sichtbarkeit hängt vom gewählten Gerätetyp und den von der Hue Bridge bereitgestellten Eigenschaften ab.

<!-- DOC -->
### Gerät erreichbar verwenden

Blendet ein zusätzliches Status-KO ein, das die Erreichbarkeit des Hue-Geräts signalisiert.

- `0`: Gerät nicht erreichbar
- `1`: Gerät erreichbar

Sinnvoll für:
- Diagnose
- Visualisierung
- Meldelogik

Hinweise:
- Bei Leuchten nur für einzelne Leuchten (Zieltyp *Licht-ID*), nicht für Räume und Zonen.
- Die Bridge meldet eine stromlose Leuchte verzögert. Das KO zeigt nur, ob die Bridge die Leuchte erreicht, nicht ob sie leuchtet.
- Batterielose Taster (z. B. Friends of Hue) melden eventuell keine Erreichbarkeit. Das KO bleibt dann ohne Wert.

<!-- DOC -->
### Batterie verwenden

Blendet ein zusätzliches Kommunikationsobjekt für den Batteriestatus des Geräts ein.

Sinnvoll für batteriebetriebene Geräte wie:
- Bewegungsmelder
- Kontaktsensoren
- Taster/Schalter

Hinweis:
- Das KO ist nur sinnvoll, wenn die Hue Bridge für das jeweilige Gerät tatsächlich Batteriedaten bereitstellt.

<!-- DOC -->
### Temperatur verwenden

Blendet ein zusätzliches Kommunikationsobjekt für die vom Hue-Gerät gemeldete Temperatur ein.

Typisch bei:
- Bewegungsmeldern

Hinweis:
- Nicht jedes Gerät mit Präsenz- oder Kontakterkennung liefert auch Temperaturwerte.

<!-- DOC -->
### Helligkeit verwenden

Blendet ein zusätzliches Kommunikationsobjekt für den vom Hue-Gerät gemeldeten Helligkeits- bzw. Luxwert ein.

Typisch bei:
- Bewegungsmeldern

Hinweis:
- Der Wert dient der Auswertung des Umgebungslichts und ist nicht mit der Helligkeit einer Leuchte zu verwechseln.

<!-- DOC -->
### Sabotage verwenden

Blendet ein zusätzliches Kommunikationsobjekt ein, das einen Manipulations- bzw. Sabotagezustand des Geräts meldet.

Typisch bei:
- Kontaktsensoren

Hinweis:
- Das KO ist nur verfügbar, wenn das jeweilige Hue-Gerät diesen Zustand über die Bridge bereitstellt.

<!-- DOC -->
### Taster/Schalter – Konfiguration

Bei Gerätetyp **Taster/Schalter** werden Tastenereignisse (Kurz-/Langdruck) vom Hue-System empfangen und als KNX-Telegramme auf den Bus gesendet.

#### Anzahl Tasten

Legt fest, wie viele Tasten des Hue-Geräts konfiguriert werden (1–4). Entsprechend viele Taste-N-Sektionen werden eingeblendet.

#### Native Hue Aktion

Steuert, ob das Hue-Gerät zusätzlich seine eigene Hue-Nativaktion ausführt, wenn eine Taste gedrückt wird:

- **Beibehalten**: Das Gerät führt seine native Hue-Aktion UND das KNX-Telegramm aus (Parallelausführung).
- **Deaktivieren**: Das Gerät führt nur das KNX-Telegramm aus – die native Hue-Aktion wird über die API unterdrückt.

Empfehlung: **Deaktivieren**, wenn die Hue-Leuchten vollständig über KNX gesteuert werden sollen, um Doppelreaktionen zu vermeiden.

#### Beispielkonfigurationen

#### 2-Tasten-Dimmer

- Taste 1: Kurzdruck = **Schalten (DPT 1.001)**, Langdruck = **Dimmen Start/Stop (DPT 3.007)**
- Taste 2: Kurzdruck = **Schalten (DPT 1.001)**, Langdruck = **Dimmen Start/Stop (DPT 3.007)**

Geeignet für kompakte Wandtaster mit Auf/Ab-Logik.

<!-- DOC Skip="1" -->
<kbd>![Taster/Schalter als 2-Tasten-Dimmer](pics/taster-2-tasten-dimmer.png)</kbd>

#### 4-Tasten-Szenentaster

- Taste 1–4: Kurzdruck = **Szenennummer (DPT 18.001)**, Langdruck = **Kein Langdruck**

Geeignet für Raumsteuerungen mit fester Szenenzuordnung wie `Arbeiten`, `Entspannen`, `Abend`, `Aus`.

<!-- DOC Skip="1" -->
<kbd>![Taster/Schalter als 4-Tasten-Szenentaster](pics/taster-4-tasten-szenen.png)</kbd>

#### Jalousie-Taster

- Kurzdruck = **Schritt/Stop (DPT 1.007)** (Richtung: Auf oder Ab)
- Langdruck = **Fahren (DPT 1.008)** (Richtung: Auf oder Ab)

Sinnvoll, wenn ein Hue-Taster nicht für Licht, sondern für eine KNX-Jalousie-Funktion genutzt werden soll.

<!-- DOC Skip="1" -->
<kbd>![Taster/Schalter als Jalousie-Taster](pics/taster-jalousie.png)</kbd>

<!-- DOC -->
### Taste Kurzdruck

Bestimmt die Aktion beim kurzen Tastendruck. Je nach Wahl werden zusätzliche Sub-Parameter eingeblendet:

| Option | DPT | Sub-Parameter |
|---|---|---|
| **Keine Aktion** | — | — |
| **Schalten** | DPT 1.001 | **Schaltwert**: Toggle / Ein / Aus |
| **Dimmen relativ** | DPT 3.007 | **Richtung** (Heller / Dunkler), **Schrittweite** (2–25 %) |
| **Szenennummer** | DPT 18.001 | **Szenennummer** (1..64) |
| **Schritt/Stop** | DPT 1.007 | **Richtung** (Auf / Ab) |
| **Prozentwert** | DPT 5.001 | **Prozentwert** (0..100 %) |
| **Temperaturwert** | DPT 9.001 | **Temperatur** (5..40 °C) |
| **1-Byte Wert** | DPT 5.010 | **Wert** (0..255) |
| **2-Byte Wert** | DPT 7.001 | **Wert** (0..65535) |

Hinweis: Bei **Keine Aktion** wird für diese Taste kein Kurzdruck-KO in ETS eingeblendet.

<!-- DOC -->
### Taste Langdruck

Bestimmt die Aktion beim langen Tastendruck. Je nach Wahl werden zusätzliche Sub-Parameter eingeblendet:

| Option | DPT | Sub-Parameter |
|---|---|---|
| **Kein Langdruck** | — | — |
| **Schalten** | DPT 1.001 | **Schaltwert**: Ein / Aus |
| **Dimmen Start/Stop** | DPT 3.007 | **Richtung** (Heller / Dunkler), **Schrittweite** (2–25 %) |
| **Szenennummer** | DPT 18.001 | **Szenennummer** (1..64) |
| **Fahren** | DPT 1.008 | **Richtung** (Auf / Ab) |
| **Schritt/Stop** | DPT 1.007 | **Richtung** (Auf / Ab) |
| **Prozentwert** | DPT 5.001 | **Prozentwert** (0..100 %) |
| **Temperaturwert** | DPT 9.001 | **Temperatur** (5..40 °C) |
| **1-Byte Wert** | DPT 5.010 | **Wert** (0..255) |
| **2-Byte Wert** | DPT 7.001 | **Wert** (0..65535) |

Hinweis: Bei **Kein Langdruck** wird für diese Taste kein Langdruck-KO in ETS eingeblendet.

<!-- DOC -->
### Drehregler

Wenn der Hue-Schalter über einen Drehregler verfügt (z. B. Hue Tap Dial):

- **Drehregler vorhanden**: Aktiviert die Drehregler-Konfiguration
- **Funktion**: Legt fest, welche KNX-Funktion der Drehregler auslöst:
  - **Dimmen** (DPT 3.007): Relatives Dimmen
  - **Wertgeber** (DPT 5.001): Absoluter Prozentwert
  - **Lautstärke** (DPT 3.007): Lautstärkeregelung (relatives Dimmen auf Medien-KO)
  - **Farbtemperatur** (DPT 7.600): Farbtemperatur in Kelvin
- **Schrittweite**: Prozentwert je Rastschritt, wählbar `2 %`, `3 %`, `6 %`, `13 %` oder `25 %` (Standardwert: `13 %`)

<!-- DOC Skip="1" -->
<kbd>![Hue Tap Dial mit Drehregler](pics/taster-drehregler.png)</kbd>

<!-- DOC -->
### Lampentyp

Der Lampentyp bestimmt, welche KOs sichtbar/aktiv sind:
- **Ein/Aus (On/Off)**: Schalten + Status Schalten
- **Dimmbar (Dimmable)**: zusätzlich Helligkeit/Dimmen + Status Helligkeit
- **Farbtemperatur (White Ambiance)**: zusätzlich Farbtemperatur + Status Farbtemperatur
- **Farbe RGB (Color Ambiance)**: zusätzlich RGB + Status RGB

Hinweis: Sichtbar nur bei Gerätetyp **Licht**.

Hinweise:
- Für Zieltyp **Raum/Zone** sind Schalten, Dimmen, Farbtemperatur und RGB grundsätzlich nutzbar.
- Die tatsächliche Wirkung hängt von den Fähigkeiten der im Raum/der Zone enthaltenen Leuchten und der Bridge-Antwort ab.

<!-- DOC -->
### Synchronisationsrichtung
Es stehen drei Betriebsarten zur Verfügung:

1. **Nur KNX zu Hue**: Telegramme steuern Hue, Statusrückmeldungen aus Hue werden ignoriert. Sichtbar sind nur die Steuer-KOs.
2. **Nur Hue zu KNX**: KNX-Kommandos werden blockiert, Status wird aus Hue übernommen. Sichtbar sind die Status-KOs; das KO **Schalten** bleibt ebenfalls eingeblendet.
3. **Bidirektional**: KNX-Kommandos und Hue-Statusübernahme aktiv. Sichtbar sind Steuer- und Status-KOs. (Standardempfehlung)

Hinweis:
- Für relatives Dimmen gibt es kein separates KO `Status Dimmen`. Die Rückmeldung des aktuellen Dimmstands erfolgt über `Status Helligkeit`.

Latenz-Hinweis:
- `Nur KNX zu Hue`: direkte KNX-Steuerung, aber keine Hue-Rückmeldung.
- `Nur Hue zu KNX`: Statusänderungen meldet die Bridge über ihren Eventstream; sie erscheinen ohne Abfrageintervall auf KNX.
- `Bidirektional`: meist beste Alltagswahl; Änderungen aus App oder Direktbedienung kommen ebenfalls über den Eventstream.
- Nur solange der Eventstream nicht verbunden ist, gilt das [Polling-Intervall](#polling-intervall); Änderungen erscheinen dann erst mit der nächsten Abfrage.

Empfehlung: Für einzelne Leuchten meist `Bidirektional`, für reine Statusobjekte oder Monitoring-Kanäle auch `Nur Hue zu KNX`.

<!-- DOC -->
### Polling-Intervall

Status-Abfrageintervall in Sekunden für den Fall, dass der Eventstream der Bridge nicht verfügbar ist.
Empfehlung: `5..30 s` je nach Kanalzahl und Netzlast.

So kommt der Status vom Hue-System auf KNX:
- **Normalbetrieb (Eventstream)**: Das Gateway hält eine Verbindung zum Eventstream der Bridge offen. Die Bridge meldet darüber jede Änderung von sich aus (Push), auch Änderungen aus der Hue-App oder von Hue-Schaltern. Es wird nicht zyklisch abgefragt.
- **Rückfallebene (Polling)**: Nur solange der Eventstream nicht verbunden ist, liest das Gateway die Kanäle zyklisch im hier eingestellten Intervall.
- **Nach KNX-Kommandos**: Das Gateway liest den betroffenen Kanal zusätzlich kurz nach (Fast-Track), weil der Eventstream z. B. nach einem einfachen Einschalten keine Helligkeit mitliefert.

Wichtig:
- `0` = zyklisches Polling für diesen Kanal deaktiviert. Fällt der Eventstream aus, wird dieser Kanal dann nicht mehr aktualisiert.
- Bei `>0` wird der Kanal in der Rückfallebene gemäß Intervall aus Hue gelesen (abhängig von Sync-Richtung).

Praxisempfehlungen:
- Einzelne Lampen: meist `5..15 s`
- Räume oder Zonen: meist `15..30 s`
- Viele aktive Kanäle: größere Werte wählen, um Bridge und Netzwerk zu entlasten

Zu kleine Werte bringen in großen Projekten oft keinen echten Mehrwert, erzeugen in der Rückfallebene aber mehr HTTP-Last auf der Hue-Bridge.

<!-- DOC -->
### Statusverhalten bei Zieltyp Raum/Zone

Für Raum/Zone wird intern über `grouped_light` gesteuert.

Praxisverhalten:
- KNX->Hue-Kommandos (Schalten/Dimmen/CT/RGB) werden auf das Gruppen-Ziel gesendet.
- Status-KOs werden nach erfolgreichen Kommandos aktualisiert.
- Externe Änderungen (z. B. Hue App) kommen über den Eventstream der Bridge, ohne Eventstream über das Polling.
- **Status Schalten** ist „Ein", sobald mindestens eine Lampe des Raums bzw. der Zone eingeschaltet ist.
- **Status Helligkeit** ist der Mittelwert der eingeschalteten Lampen des Raums bzw. der Zone; Lampen ohne Dimmfunktion zählen nicht mit. Die Bridge selbst liefert für Räume und Zonen keinen verwertbaren Helligkeitswert, deshalb berechnet das Gateway ihn wie Home Assistant. Ändert sich eine einzelne Lampe, wird der Wert kurz darauf neu berechnet.
- Nach einem Befehl liest das Gateway den Raum bzw. die Zone erst nach dem Ende der Überblendung nach (längere der beiden Zeiten aus Einschalt- und Ausschaltgeschwindigkeit plus 1,5 s). Die Bridge meldet während der Überblendung Zwischenstände, die bis dahin ignoriert werden. **Status Schalten** kommt sofort mit dem Befehl, **Status Helligkeit** nach dem Ende der Überblendung.
- Beim Einschalten über KNX sendet das Gateway die zuletzt bekannte Helligkeit des Raums bzw. der Zone mit. Die Bridge setzt dabei alle Lampen auf diesen Wert; unterschiedliche Helligkeiten einzelner Lampen (z. B. aus einer Hue-Szene) gehen verloren. Ohne diesen Wert würde die Bridge die Lampen nach einem Ausschalten mit Überblendung mit etwa 1 % einschalten.

Hinweis:
- In bestimmten Konstellationen kann kein exakter physischer Gruppen-Istzustand aller Mitglieder abgebildet werden.
- Gehört eine Lampe zu mehreren Zonen, wird sie bei der Helligkeit nur einer dieser Zonen zugerechnet.
- Für streng deterministische Rückmeldung den gewünschten Sync-/Polling-Modus gezielt testen.

<!-- DOC -->
### Minimale Helligkeit

Mindestwert für Helligkeit >0, um Flackern bei niedrigen Dimmwerten zu vermeiden.

Beispiel: `5 %` für kritische Leuchten.

<!-- DOC -->
### Szenensteuerung

Ermöglicht die Zuordnung von KNX-Szenen (DPT 18.001) zu Hue-Aktionen. Bis zu **8 Szenen-Slots** je Kanal stehen zur Verfügung.

#### Szenensteuerung aktivieren

Aktiviert die Szenensteuerung für den Kanal und blendet das Szenen-KO sowie die Szenen-Konfigurationsseite ein.

#### Szene speichern

Legt fest, ob das Szenen-KO auch Speicherbefehle (DPT 18.001, Bit 7 = 1) auswertet.

- **Deaktiviert**: Nur Abruf (DPT 17.001-kompatibel, Bit 7 wird ignoriert)
- **Aktiviert**: Abruf und Speichern (DPT 18.001); ein Speicherbefehl sichert den aktuellen Istzustand in den jeweiligen Slot

#### Szene A..H (Slots)

Jeder Slot kann unabhängig parametriert werden. Ist die **Szenennummer** auf `0` (inaktiv) gesetzt, wird der Slot ignoriert.

<!-- DOC Skip="1" -->
<kbd>![Szenen-Slots eines Raum-Kanals](pics/hue-kanal-szenen.png)</kbd>

**Szenennummer**: KNX-Szenennummer 1..64 (entspricht Bit 0..5 im DPT, also KNX-intern 0..63)

**Aktion**: Legt fest, was beim Abruf dieser Szene passiert. Die verfügbaren Optionen hängen vom **Lampentyp** des Kanals ab.

**Helligkeit**: Prozentwert 0..100 % (wird bei Aktionen mit Helligkeit verwendet)

**Farbtemperatur**: Kelvin-Wert 2000..6500 K (wird bei Aktionen mit CT verwendet)

**Rot / Grün / Blau**: RGB-Werte 0..255 (werden bei Aktionen mit Farbe verwendet)

**Hue-Szene**: Referenz auf eine der 8 global konfigurierten Hue-Szenen (→ Abschnitt [Hue Szenen (global)](#hue-szenen-global)). Sichtbar nur bei Aktion „Hue Szene abrufen".

Die Hue-Szene wird über den Szenen-Slot dieses Kanals abgerufen. Der Kanal selbst muss dafür ein gültiges Licht-, Raum- oder Zonenziel haben; ein eigener Kanal mit der Szenen-ID als Ziel funktioniert nicht. Empfehlung: den Slot auf dem Raum- oder Zonen-Kanal der betroffenen Leuchten anlegen und eine Szenennummer wählen, die nicht schon für ETS-Presets verwendet wird.

#### Lichtmanager-Sperre bei Szenen

Wenn einem Kanal ein Lichtmanager zugeordnet ist, **sperrt ein Szenen-Abruf, der den Kanal einschaltet, automatisch die HCL-Kanalausgabe** für diesen Kanal. Damit behält das Licht nach dem Szenen-Abruf seinen Szenen-Wert, ohne dass der Lichtmanager ihn überschreibt. Szenen, die den Kanal ausschalten, setzen keine Sperre.

Die Sperre wird aufgehoben durch:
- **Aus-Befehl** per KNX-Schalten-KO → Sperre wird sofort zurückgesetzt
- Ablauf der konfigurierten Rückfallzeit (→ Abschnitt [Sperre (kanal-spezifisch)](#sperre-kanal-spezifisch))
- Globales Entsperren per KO

#### Szene speichern (Laufzeit)

Wenn **Szene speichern** aktiviert ist und ein Speicherbefehl (DPT 18.001, Bit 7 = 1) empfangen wird, wird der aktuelle Istzustand des Kanals (Schaltzustand, Helligkeit, CT, RGB) persistent gespeichert. Beim nächsten Abruf dieser Szenennummer wird der gespeicherte Wert anstelle des ETS-Preset verwendet.

Hinweis: Gespeicherte Szenen werden im Flash des Geräts abgelegt und überleben einen Neustart.

#### DPT 18.001 kurz erklärt

DPT 18.001 erweitert den reinen Szenenabruf um eine Speicherfunktion:

- Bit 7 = `0`: Szene abrufen
- Bit 7 = `1`: Szene speichern
- Bits 0..5: Szenennummer `1..64`

Beispiel:

- GA `2/1/10` sendet `Szene 4 abrufen` -> HueGateway führt den konfigurierten Slot 4 aus.
- Dieselbe GA sendet `Szene 4 speichern` -> HueGateway speichert den aktuellen Istzustand in Slot 4, wenn `Szene speichern` aktiviert ist.

#### Empfehlung für die Praxis

- Für klassische Tastszenen denselben GA-Typ konsequent für Abruf und optionales Speichern verwenden.
- Bei Kanälen mit Lichtmanager prüfen, ob nach dem Szenenabruf eine Sperre oder Rückfallstrategie gewünscht ist.
- Für Steckdosen gibt es eine eigene reduzierte Szenensteuerung mit Ein-/Aus-Aktionen.

<!-- DOC -->
### Szenensteuerung Steckdose

Aktiviert die Szenensteuerung für einen Kanal mit Gerätetyp **Steckdose**.

- **Szenensteuerung aktivieren**: Blendet das Szenen-KO sowie den Szenen-Unterreiter für die Steckdose ein.
- **Szene speichern**: Erlaubt zusätzlich zu Abrufbefehlen auch das Speichern des aktuellen Schaltzustands per DPT 18.001.

Hinweis:
- Bei Steckdosen werden nur Schaltzustände gespeichert und wieder abgerufen.
- Helligkeit, Farbtemperatur, RGB und Hue-Szenen sind für Steckdosen nicht verfügbar.

<!-- DOC -->
### Szenen Steckdose

Für Steckdosen stehen pro Kanal bis zu **8 Szenen-Slots** zur Verfügung.

Jeder Slot besitzt:
- **Szenennummer**: KNX-Szenennummer `1..64`
- **Aktion**: nur `Ausschalten` oder `Einschalten`

Hinweise:
- Es gibt keine zusätzlichen Parameter für Helligkeit, Farbtemperatur, RGB oder Hue-Szene.
- Wenn **Szene speichern** aktiviert ist, wird beim Speichern nur der aktuelle Ein-/Aus-Zustand der Steckdose persistent abgelegt.
- Die ETS-Hilfe für Steckdosen-Szenen ist bewusst getrennt von der Leuchten-Szenensteuerung, damit keine fachlich falschen Hinweise zu CT/RGB oder Hue-Szenen angezeigt werden.

<!-- DOC -->
### Lichtmanager Zuordnung

Ordnet den Kanal einem Lichtmanager (1..N) zu.
Bei `Kein Lichtmanager` arbeitet der Kanal ohne automatische Sollwert-Übernahme.
Wirksam sind nur Lichtmanager, die im Modul Lichtmanager in der **Kanalauswahl** aktiviert und nicht suspendiert sind. Ist ein anderer Lichtmanager zugeordnet, arbeitet der Kanal wie bei `Kein Lichtmanager` und das Gateway meldet dies im Log.
Verfügbar ab Lampentyp `Dimmbar`. Dimmbare Lampen folgen nur der Helligkeit des Lichtmanagers; dessen HCL-Achsen dürfen dafür nicht auf `Nur Farbtemperatur` stehen.

<!-- DOC Skip="1" -->
<kbd>![Kanal mit Lichtmanager-Zuordnung und Sperre](pics/hue-kanal-lichtmanager.png)</kbd>

<!-- DOC -->
### Sperre (kanal-spezifisch)

Sperrt die automatische Lichtmanager-Ausgabe nur für den jeweiligen Hue-Kanal.
Andere Kanäle mit gleicher Lichtmanager-Zuordnung bleiben unverändert aktiv.
Der zugeordnete Lichtmanager selbst läuft weiter und versorgt weiterhin alle anderen ihm zugeordneten Hue-Kanäle.

Sichtbarkeit:
- Ab Lampentyp `Dimmbar`; dimmbare Lampen folgen nur der Helligkeit.
- Nur wenn beim Kanal ein Lichtmanager `1..N` zugeordnet ist.

Option je Kanal:
- **Rückfallzeit nach Sperre** (inkl. Tageswechsel, `kein Rückfall` möglich)
- **Rückfallstrategie nach Sperre**: zentrale Vorgabe, siehe [Applikationsbeschreibung OFM-LightManager, Abschnitt Rückfallstrategie nach Sperre](https://github.com/OpenKNX/OFM-LightManager/blob/v1/doc/Applikationsbeschreibung-LightManager.md#rückfallstrategie-nach-sperre)

**Automatische Sperre durch Szenen-Abruf**: Wenn ein Kanal einem Lichtmanager zugeordnet ist und eine Szene abgerufen wird, die den Kanal einschaltet, wird die HCL-Kanalsperre automatisch aktiviert. Die Sperre wird aufgehoben durch:
- Einen **Aus-Befehl** (KNX-Schalten-KO, Wert 0) → sofortiges Aufheben
- Ablauf der konfigurierten **Rückfallzeit**
- Globales Entsperren per KO `Entsperren Trigger`

KOs je Kanal:
- `Sperre` (Eingang)
- `Status Sperre` (Ausgang)

Praxisbeispiel:
- Wohn-/Essbereich mit gemeinsamem Lichtmanager.
- Am Abend läuft im Essbereich der Lichtmanager weiter, im Wohnzimmer wird per Taster `Sperre` aktiviert, damit dort eine feste, warme Szene bleibt.
- Am nächsten Morgen hebt die konfigurierte Rückfallzeit die Sperre automatisch auf und der Kanal folgt wieder der Lichtmanager-Kurve.

<!-- DOC HelpContext="Lichtmanager-Auto-Standby" -->
### Lichtmanager nach manueller Verstellung sperren

Versetzt den Lichtmanager für diesen Hue-Kanal automatisch in den Standby, sobald der Kanal von Hand verstellt wird.
Ohne diese Option muss die Sperre jedes Mal von Hand über das KO `Sperre Lichtmanager` gesetzt werden.

Sichtbarkeit:
- Ab Lampentyp `Dimmbar`.
- Nur wenn beim Kanal ein Lichtmanager `1..N` zugeordnet ist.

Optionen:
- **Nein**: Der Lichtmanager führt den Kanal nach einer manuellen Verstellung unverändert weiter nach.
- **Bei Helligkeit und Dimmen**: Ein Helligkeitswert (1 Byte) oder ein relativer Dimmbefehl (4 Bit) löst den Standby aus.
- **Bei Helligkeit, Dimmen, Farbtemperatur und Farbe**: Zusätzlich lösen Farbtemperatur- und Farbbefehle den Standby aus. Dimmbare Lampen haben keine Farbbefehle; dort wirkt diese Stufe wie **Bei Helligkeit und Dimmen**.

Ein **Schaltbefehl** löst bewusst keinen Standby aus: Ausschalten hebt die Sperre auf, und beim Einschalten soll der Kanal den aktuellen Lichtmanager-Wert übernehmen.

Rückkehr aus dem Standby: Es gelten dieselben Einstellungen wie für die manuelle Sperre, also **Rückfallstrategie nach Sperre** und die zugehörige Rückfallzeit bzw. -uhrzeit. Jede weitere manuelle Verstellung zieht die Rückfallzeit neu auf. Zusätzlich heben ein Aus-Befehl und das globale KO `Entsperren Trigger` die Sperre sofort auf.
Der Zustand wird über das KO `Status Sperre Lichtmanager` gemeldet.

**Wichtig:** Die KNX-Statusobjekte des Lichtmanagers (`LM x: Status-Soll-Helligkeit` bzw. `Status-Soll-Farbtemperatur`) dürfen nicht auf die Eingangsobjekte desselben Hue-Kanals gelegt werden. Bei aktivem Auto-Standby käme sonst jeder Zyklus des Lichtmanagers als vermeintlich manueller Befehl an und würde den Kanal dauerhaft selbst sperren. Bei interner Zuordnung über `Zuordnung Lichtmanager` besteht diese Gefahr nicht.

Praxisbeispiel:
- Im Wohnzimmer folgt das Licht tagsüber der Lichtmanager-Kurve.
- Am Abend wird per Taster gedimmt; der Kanal geht dadurch selbsttätig in den Standby und behält den eingestellten Wert.
- Nach Ablauf der konfigurierten Rückfallzeit — oder nach dem Ausschalten — folgt der Kanal wieder automatisch dem Lichtmanager.

<!-- DOC -->
## Lichtmanager

<!-- DOC -->
### Hue Szenen (global)

Bis zu **8 Hue-Szenen** können global (auf Modulebene) als RID-Referenz hinterlegt werden. Diese werden in der Szenensteuerung der Kanäle bei Aktion **"Hue Szene abrufen"** ausgewählt.

- **Hue Szene 1..8 (RID)**: Ressourcen-ID der Szene aus dem Hue-System

<!-- DOC Skip="1" -->
<kbd>![Seite Hue Szenen mit zwei übernommenen Szenen](pics/hue-szenen-global.png)</kbd>

Ermittlung der Scene-RID:
- ETS: Seite **Inbetriebnahme** (Szene laden, Szenen-Slot wählen, übernehmen)
- Webinterface: `http://<IP-des-OpenKNX-Geräts>/hue/scan`
- Hue App → Szenen-Details (nicht immer direkt zugänglich)
- Hue API v2: `GET /clip/v2/resource/scene`

Hinweis: Eine Hue-Szene wird direkt über die Bridge aktiviert und kann beliebig viele Leuchten umfassen. Sie eignet sich für komplexe Beleuchtungseffekte, die nicht per ETS-Preset abgebildet werden können.

Wichtig: Eine Hue-Szene wird immer über den Szenen-Slot eines normalen Kanals mit gültigem Licht-, Raum- oder Zonenziel abgerufen (Aktion **"Hue Szene abrufen"**). Die Szenen-RID gehört ausschließlich in diese Liste — nicht als **Hue Ziel** eines Kanals.

<!-- DOC -->
### Human Centric Lighting

Die Konfiguration und Funktionsweise des Lichtmanagers (HCL-Kurven, Saison-Profil, adaptive Helligkeit, globale und manager-spezifische Sperren) ist im separaten Modul **OFM-LightManager** dokumentiert.

Siehe: [Applikationsbeschreibung OFM-LightManager](https://github.com/OpenKNX/OFM-LightManager/blob/v1/doc/Applikationsbeschreibung-LightManager.md)

Im HueGatewayModule wird der Lichtmanager pro Kanal über den Parameter **Lichtmanager Zuordnung** ausgewählt; die berechneten Sollwerte werden vom HueGatewayModule an die zugeordnete Hue-Leuchte ausgegeben.

<!-- DOC -->
#### Partial-Sink-Anbindung (ab 0.7.0)

Die HCL-Engine des Lichtmanagers ruft pro Tick die Bridge-Implementierung `HueLightManagerBridge::onLightManagerPartial(masterNum, kelvin, brightness, validMask, fade)` auf. Die Maske `validMask` zeigt achsenweise an, welche Werte aktuell gültig sind:

- **Bit 0** = Kelvin valide (gesperrte oder per `StatusKoOutput`/`HclAxes` ausgeblendete Kelvin-Achse → 0)
- **Bit 1** = Brightness valide (analog)

Nicht-valide Achsen werden in der Bridge aus dem letzten gecachten Wert aufgefüllt, sodass die Hue-Leuchte einen vollständigen Sollwert erhält, ohne dass eine gesperrte Achse fälschlich auf einen Defaultwert „springt". Die Bridge respektiert die per Lichtmanager projektierten Achsen (`HclAxes`) und überträgt nur tatsächlich konfigurierte Achsen an die Hue-Bridge.

Konsistenz mit dem KNX-Bus: Der Hue-Pfad konsumiert `appliedKelvin()` und `effectiveBrightness()`, also die bereits geslewten, adaptierten und ggf. mit externen Quellen gemischten Werte — identisch zu dem, was K00/K01/K08 auf den Bus senden.

## Performance-Empfehlungen

Die Last auf Hue-Bridge und OpenKNX-Gerät steigt vor allem durch viele aktive Kanäle, kurze Polling-Intervalle und häufige Statusabfragen.

Empfehlungen für typische Projekte:

| Szenario | Kanalzahl | Polling | Empfehlung |
|---|---|---|---|
| Einzelraum mit wenigen Leuchten | 1-5 | `5..10 s` | `Bidirektional` für Bedienkomfort |
| Mehrere Räume/Zonen | 6-15 | `10..20 s` | Räume/Zonen nur dort nutzen, wo Sammelstatus ausreicht |
| Große Installation | >15 | `15..30 s` | Nur wirklich benötigte Kanäle und Status-KOs aktivieren |

Faustregeln:
- Nicht benötigte Kanäle in der Kanalauswahl auf `Deaktiviert` setzen.
- Status-KOs nur einblenden, wenn sie im KNX-Projekt wirklich verwendet werden.
- Räume/Zonen bevorzugen, wenn nicht jede Einzelleuchte separat benötigt wird.
- Bei vielen HCL-Kanälen `Aktualisierungsintervall` und `Überblendzeit` konservativ wählen.

<!-- DOC -->
## Kommunikationsobjekte

### Übersicht

Die folgenden Tabellen fassen alle Kommunikationsobjekte zusammen. Details zu Sichtbarkeit und Verhalten stehen in den jeweiligen Abschnitten weiter unten.

#### Globale Kommunikationsobjekte

| KO | DPT | Bezeichnung | Erklärung |
|---:|---|---|---|
| 0 | 1.001 | [Bridge Verbindungsstatus](#bridge-verbindungsstatus) | Optionales Statusobjekt (0=offline, 1=online) |
| 1 | 1.017 | [Pairing Trigger](#pairing-trigger) | Eingang zum Auslösen des ETS-gestützten Pairings |
| (LMG) | 1.003 / 1.011 | [Sperre (global) / Status Sperre](#sperre-global--status-sperre) | Globale Lichtmanager-Sperre inkl. Statusrückmeldung |
| (LMG) | 1.017 | [Entsperren Trigger](#entsperren-trigger) | Hebt globale, manager- und kanal-spezifische Sperren gleichzeitig auf |
| (LMG) | 1.003 / 1.011 | [Sperre Lichtmanager 1..N / Status](#sperre-lichtmanager-1n--status) | Sperrobjekte je Lichtmanager; sichtbar nur für in der Kanalauswahl aktivierte Lichtmanager |
| (LMG) | 5.001 / 7.600 | [Lichtmanager Status Helligkeit Soll / Farbtemperatur Soll](#lichtmanager-status-helligkeit-soll--farbtemperatur-soll) | Je Lichtmanager zwei Sollwert-KOs; Sichtbarkeit abhängig von Option „Status-KOs je Lichtmanager" |

(LMG) = Objekt des Moduls [OFM-LightManager](https://github.com/OpenKNX/OFM-LightManager/blob/v1/doc/Applikationsbeschreibung-LightManager.md), das im kombinierten Gerät gemeinsam mit den Hue-spezifischen Objekten erscheint; KO-Nummer siehe dessen Applikationsbeschreibung.

#### Pro-Kanal Kommunikationsobjekte

Jeder Hue-Kanal belegt einen festen Block von 13 aufeinanderfolgenden KOs (Offset `+0`..`+12`, absolute Nummer abhängig vom Kanalindex). Je nach **Gerätetyp** werden dieselben Slots unterschiedlich belegt, teils mit anderem DPT. Welche KOs eingeblendet werden, steht in der Spalte Erklärung.

|  KO | Geräte-Typ | DPT | Bezeichnung | Erklärung |
|----:|---|---:|---|---|
|  +0 | Licht | 1.001 | [Schalten](#schalten) | Eingang Ein/Aus. Bei jeder Synchronisationsrichtung eingeblendet |
|  +0 | Steckdose | 1.001 | Schalten | Eingang Ein/Aus |
|  +0 | Bewegungsmelder | 1.008 | Status Bewegung | Ausgang, 1 = Bewegung erkannt |
|  +0 | Kontaktsensor | 1.009 | Status Kontakt offen | Ausgang, 1 = offen, 0 = geschlossen |
|  +0 | Taster/Schalter | ¹ | Taste 1: Kurzdruck | Ausgang, wenn Kurzdruck ≠ *Keine Aktion* |
|  +1 | Licht | 5.001 | [Helligkeit](#helligkeit) | Eingang 0..100 %. Ab Lampentyp *Dimmbar*, nicht bei *Nur Hue zu KNX* |
|  +1 | Taster/Schalter | ² | Taste 1: Langdruck | Ausgang, wenn Langdruck ≠ *Kein Langdruck* |
|  +2 | Licht | 3.007 | [Dimmen](#dimmen) | Eingang relatives Dimmen. Wie +1 |
|  +2 | Taster/Schalter | ¹ | Taste 2: Kurzdruck | Wie +0, ab 2 Tasten |
|  +3 | Licht | 1.001 | [Status Schalten](#status-schalten) | Ausgang Ein/Aus. Nicht bei *Nur KNX zu Hue* |
|  +3 | Steckdose | 1.001 | Status Schalten | Ausgang Ein/Aus |
|  +3 | Bewegungsmelder | 1.002 | Gerät erreichbar | Ausgang, 1 = erreichbar. Optional, siehe [Gerät erreichbar verwenden](#gerät-erreichbar-verwenden) |
|  +3 | Kontaktsensor | 1.001 | Sabotage | Ausgang, 1 = Sabotagekontakt ausgelöst. Optional, siehe [Sabotage verwenden](#sabotage-verwenden) |
|  +3 | Taster/Schalter | ² | Taste 2: Langdruck | Wie +1, ab 2 Tasten |
|  +4 | Licht | 5.001 | [Status Helligkeit](#status-helligkeit) | Ausgang 0..100 %. Ab Lampentyp *Dimmbar*, nicht bei *Nur KNX zu Hue* |
|  +4 | Bewegungsmelder, Kontaktsensor | 5.001 | Batterie | Ausgang Ladung 0..100 %. Optional, siehe [Batterie verwenden](#batterie-verwenden) |
|  +4 | Taster/Schalter | ¹ | Taste 3: Kurzdruck | Wie +0, ab 3 Tasten |
|  +5 | Licht | 7.600 | [Farbtemperatur](#farbtemperatur--status-farbtemperatur) | Eingang Kelvin. Ab Lampentyp *Farbtemperatur*, nicht bei *Nur Hue zu KNX* |
|  +5 | Bewegungsmelder | 9.001 | Temperatur | Ausgang °C. Optional, siehe [Temperatur verwenden](#temperatur-verwenden) |
|  +5 | Taster/Schalter | ² | Taste 3: Langdruck | Wie +1, ab 3 Tasten |
|  +6 | Licht | 7.600 | Status Farbtemperatur | Ausgang Kelvin. Ab Lampentyp *Farbtemperatur*, nicht bei *Nur KNX zu Hue* |
|  +6 | Bewegungsmelder | 9.004 | Helligkeit (Lux) | Ausgang Lux. Optional, siehe [Helligkeit verwenden](#helligkeit-verwenden) |
|  +6 | Taster/Schalter | ¹ | Taste 4: Kurzdruck | Wie +0, bei 4 Tasten |
|  +7 | Licht | 232.600 | [Farbe RGB](#farbe-rgb--status-rgb) | Eingang RGB. Nur Lampentyp *Farbe RGB*, nicht bei *Nur Hue zu KNX* |
|  +7 | Taster/Schalter | ² | Taste 4: Langdruck | Wie +1, bei 4 Tasten |
|  +8 | Licht | 232.600 | Status RGB | Ausgang RGB. Nur Lampentyp *Farbe RGB*, nicht bei *Nur KNX zu Hue* |
|  +8 | Taster/Schalter | 3.007 / 5.001 / 3.007 / 7.600 | Drehregler | Ausgang, DPT je Funktion Dimmen / Wertgeber / Lautstärke / Farbtemperatur. Nur mit [Drehregler](#drehregler) |
|  +9 | Licht | 1.003 | [Sperre Lichtmanager](#sperre-kanal-spezifisch--status-sperre) | Eingang, 1 = gesperrt. Ab Lampentyp *Dimmbar* mit Lichtmanager-Zuordnung |
|  +9 | Kontaktsensor, Steckdose, Taster/Schalter | 1.002 | Gerät erreichbar | Ausgang, 1 = erreichbar. Optional, siehe [Gerät erreichbar verwenden](#gerät-erreichbar-verwenden) |
| +10 | Licht | 1.011 | Status Sperre Lichtmanager | Ausgang. Wie +9 |
| +11 | Licht, Steckdose | 18.001 / 17.001 | [Szene](#szenen) | Eingang, nur mit Szenensteuerung. DPT 18.001 wenn *Szene speichern* aktiv, sonst 17.001 (nur Abruf) |
| +11 | Taster/Schalter | 5.001 | Batterie | Ausgang Ladung 0..100 %. Optional, siehe [Batterie verwenden](#batterie-verwenden) |
| +12 | Licht | 1.002 | Gerät erreichbar | Ausgang, 1 = erreichbar. Optional, siehe [Gerät erreichbar verwenden](#gerät-erreichbar-verwenden). Nur Zieltyp *Licht-ID*, nicht bei *Nur KNX zu Hue* |

¹ Kurzdruck, DPT je Option: 1.001 Schalten, 3.007 Dimmen relativ, 18.001 Szenennummer, 1.007 Schritt/Stop, 5.001 Prozentwert, 9.001 Temperaturwert, 5.010 1-Byte Wert, 7.001 2-Byte Wert — siehe [Taste Kurzdruck](#taste-kurzdruck).

² Langdruck, DPT je Option: wie ¹, zusätzlich 1.008 Fahren — siehe [Taste Langdruck](#taste-langdruck).

Slots, die für einen Gerätetyp nicht aufgeführt sind, bleiben dort ungenutzt.

### Globale Kommunikationsobjekte

<!-- DOC -->
#### Bridge Verbindungsstatus

Optionales 1-Bit Statusobjekt (0=offline, 1=online).

<!-- DOC -->
#### Pairing Trigger

1-Bit Triggerobjekt für ETS-gestützte Pairing-Auslösung.

<!-- DOC -->
#### Sperre (global) / Status Sperre

Globale Sperre inkl. Statusrückmeldung.

<!-- DOC -->
#### Entsperren Trigger

1-Bit Triggerobjekt zum gleichzeitigen Aufheben aller globalen, manager-spezifischen und kanal-spezifischen Sperren.

<!-- DOC -->
#### Sperre Lichtmanager 1..N / Status

Lichtmanager-spezifische Sperrobjekte inkl. Statusrückmeldung.
Sichtbar nur für Lichtmanager, die in der Kanalauswahl des Lichtmanagers aktiviert sind.

<!-- DOC -->
#### Lichtmanager Status Helligkeit Soll / Farbtemperatur Soll

Je Lichtmanager zwei Sollwert-KOs; Sichtbarkeit abhängig von Option **Status-KOs je Lichtmanager**.

### Pro-Kanal Kommunikationsobjekte

<!-- DOC -->
#### Schalten

1-Bit Eingang zum Ein-/Ausschalten.

<!-- DOC -->
#### Helligkeit

1-Byte Eingang (0..100%).

<!-- DOC -->
#### Dimmen

Relatives Dimmen (DPT 3.007).

Hinweis:
- Es gibt bewusst kein separates KO `Status Dimmen`, da der Rückmeldewert als absolute Helligkeit über `Status Helligkeit` bereitgestellt wird.

<!-- DOC -->
#### Status Schalten

1-Bit Statusausgang.

<!-- DOC -->
#### Status Helligkeit

1-Byte Statusausgang.

<!-- DOC -->
#### Farbtemperatur / Status Farbtemperatur

2-Byte Kelvin-Eingang/-Ausgang (2000..6500K).

<!-- DOC -->
#### Farbe RGB / Status RGB

3-Byte RGB-Eingang/-Ausgang.

<!-- DOC -->
#### Sperre (kanal-spezifisch) / Status Sperre

1-Bit Sperrobjekt mit 1-Bit Statusrückmeldung je Kanal.

Hinweise:
- Wirkt nur auf die automatische Ausgabe des einzelnen Kanals.
- Ein gemeinsam genutzter Lichtmanager bleibt für andere zugeordnete Hue-Kanäle weiterhin aktiv.
- Manuelle KNX-Kommandos für Schalten/Dimmen/CT/RGB bleiben möglich.
- Sichtbar nur bei aktivem Lichtmanager am Kanal und geeignetem Lampentyp.

<!-- DOC -->
#### Szenen

1-Byte KO (DPT 18.001) zum Abrufen und optionalen Speichern von Szenen.

- **Bit 7 = 0 (Abruf)**: Bits 0..5 = Szenennummer 0..63 (entspricht ETS-Szene 1..64)
- **Bit 7 = 1 (Speichern)**: Bits 0..5 = Szenennummer; nur wenn **Szene speichern** aktiviert ist

Sichtbar nur wenn **Szenensteuerung aktivieren** am Kanal gesetzt ist.

<!-- DOC -->
## Projektierungsbeispiele

### Beispiel 1: Schalten ohne Rückmeldung
- Lampentyp: Ein/Aus (On/Off)
- Sync: Nur KNX zu Hue
- Polling: entfällt; bei „Nur KNX zu Hue" blendet die ETS das Polling-Intervall aus, weil keine Rückmeldung von der Bridge gelesen wird

<!-- DOC Skip="1" -->
<kbd>![Beispiel 1: Schalten ohne Rückmeldung](pics/beispiel-1-schalten.png)</kbd>

### Beispiel 2: Standard-Wohnraum
- Lampentyp: Dimmbar (Dimmable)
- Sync: Bidirektional
- Polling: 10 s

<!-- DOC Skip="1" -->
<kbd>![Beispiel 2: Standard-Wohnraum](pics/beispiel-2-wohnraum.png)</kbd>

### Beispiel 3: Lichtmanager im Arbeitszimmer
- Lampentyp: Farbtemperatur (White Ambiance)
- Zuordnung Lichtmanager: Lichtmanager 1
- Aktualisierungsintervall des Lichtmanagers: 60 s
- Sperre Lichtmanager 1 via KO auf GA für Präsenz/Abwesenheit

<!-- DOC Skip="1" -->
<kbd>![Beispiel 3: Lichtmanager im Kanal](pics/hue-kanal-lichtmanager.png)</kbd>

### Beispiel 4: Raumsteuerung (Zone/Room) mit Rückmeldung
- Zieltyp: Raum-ID
- Hue Ziel-ID: ID des Raums
- Lampentyp: Dimmbar (Dimmable) oder höher
- Sync: Bidirektional
- Polling: 10 s

<!-- DOC Skip="1" -->
<kbd>![Beispiel 4: Raumsteuerung mit Rückmeldung](pics/beispiel-4-raum.png)</kbd>

### Beispiel 5: Zone mit Farbtemperatur/RGB
- Zieltyp: Zone-ID
- Hue Ziel-ID: ID der Zone
- Lampentyp: Farbe RGB (Color Ambiance)
- Sync: Bidirektional
- Polling: 5..15 s
- Hinweis: Wirkung abhängig von Fähigkeiten der enthaltenen Leuchten

<!-- DOC Skip="1" -->
<kbd>![Beispiel 5: Zone mit Farbe RGB](pics/beispiel-5-zone.png)</kbd>

### Beispiel 6: Lichtmanager mit Sommer- und Winter-Profil
- Lampentyp: Farbtemperatur (White Ambiance)
- Zuordnung Lichtmanager: Lichtmanager 1
- Lichtmanager 1: **Saisonale Umschaltung** `Automatisch (Astro + Offset)`, **Anzahl Profile** `2 Profile`
- Profil 1 „Winter", Saison `Winter`: SP1 `06:30 / 30 % / 3000 K`, SP2 `12:00 / 80 % / 5000 K`, SP3 `19:00 / 60 % / 2700 K`, SP4 `22:00 / 20 % / 2200 K`
- Profil 2 „Sommer", Saison `Sommer`: SP1 `06:30 / 40 % / 4000 K`, SP2 `12:00 / 90 % / 5500 K`, SP3 `19:00 / 70 % / 3800 K`, SP4 `22:00 / 25 % / 2700 K`
- Beide Profile gelten für alle Wochentage (**Gilt für** Mo–So).
- Hinweis: Im Sommer ist SP3 um 19 Uhr deutlich kühler (3800 K statt 2700 K), weil das Umgebungslicht noch hell ist.
- Details zu Profilen und Saison: [Applikationsbeschreibung OFM-LightManager](https://github.com/OpenKNX/OFM-LightManager/blob/v1/doc/Applikationsbeschreibung-LightManager.md#saison-profil)

### Beispiel 7: Saison-Umschaltung per KNX-Logik
- Lichtmanager 1: **Saisonale Umschaltung** `Kommunikationsobjekt`
- KO `LM 1: Eingang, Sommer=1` mit dem Ausgang einer Logik verbinden, die aus Datum/Uhrzeit den Sommer erkennt
- Oder: KO an einen Taster hängen, der manuell zwischen Sommer/Winter umschaltet
- Vorteil: Vollständige externe Kontrolle; z. B. auch Zwischensaison-Profile möglich

<!-- DOC -->
## Häufige Fehler und Lösungen

### Bridge wird nicht gefunden
- mDNS/VLAN prüfen oder auf manuelle IP wechseln.
- Bei getrennten Netzsegmenten funktioniert die automatische Suche meist nicht.

### Authentifizierung schlägt fehl
- Pairing-Fenster abgelaufen → neu triggern und Link-Button erneut drücken.

### Hue-Ziel reagiert nicht
- Zieltyp und **Hue Ziel (Light-/Room-/Zone-ID)** prüfen.
- Bei Legacy-Projektierung zusätzlich **Hue Lampen-ID (UUID)** prüfen.
- Kanal in der Kanalauswahl auf `Deaktiviert` gesetzt oder suspendiert?
- Sync-Richtung passend?
- Versehentlich eine Szenen-ID als Ziel eingetragen? Szenen-IDs sind keine gültigen Ziele.
- Diagnosebericht (`/hue/diagnose.txt`) prüfen: `targetUnresolved=1` in der Kanalzeile zeigt ein nicht auflösbares Ziel.

### Lichtmanager (HCL) — siehe OFM-LightManager

Troubleshooting zu Lichtmanager-Parametern, HCL-KOs, Saison-Profil und adaptiver Helligkeit ist in der [Applikationsbeschreibung OFM-LightManager](https://github.com/OpenKNX/OFM-LightManager/blob/v1/doc/Applikationsbeschreibung-LightManager.md) zusammengefasst.

Hinweis: Im HueGateway muss am Kanal mindestens der Lampentyp `Dimmbar` gewählt und der gewünschte Lichtmanager über **Lichtmanager Zuordnung** zugewiesen sein, damit HCL-Sollwerte wirken. Dimmbare Lampen übernehmen nur die Helligkeit.

### Status fehlt
- Sync auf **Nur Hue zu KNX** oder **Bidirektional** gesetzt?
- Polling-Intervall sinnvoll gesetzt? Es gilt nur, solange der Eventstream nicht verbunden ist (`0` deaktiviert das zyklische Polling).
- Status-KO mit GA verbunden?
- Zieltyp/Hue Ziel korrekt und auflösbar?
- Bei Raum/Zone: Rückmeldeverhalten mit Hue-App-Änderungen gesondert verifizieren.

### Raum/Zone meldet unerwartete Werte
- Bei Raum- und Zonen-Zielen bildet der Status nicht immer den exakten Zustand jedes Einzelgeräts ab.
- Dieses Verhalten ist systembedingt und sollte im Projekt mit dem gewünschten Zieltyp getestet werden.

### Hue-Status kommt stark verzögert an
- Im Normalbetrieb meldet die Bridge Änderungen über ihren Eventstream ohne Wartezeit, auch Änderungen aus der Hue-App. Kommt der Status verzögert, ist der Eventstream wahrscheinlich nicht verbunden; das Gateway arbeitet dann mit Polling. Der Diagnosebericht zeigt den Zustand im Abschnitt `[HttpEventStats]`.
- In diesem Fall: Polling-Intervall zu hoch? Bei vielen Kanälen bewusst größere Werte gesetzt?
- Ist ein Kanalziel nicht auflösbar (`targetUnresolved=1` im Diagnosebericht), verzichtet das Gateway für **alle** Kanäle auf die Live-Rückmeldung der Bridge und arbeitet nur mit Polling. Betroffene Kanäle korrigieren oder deaktivieren.

### Szenen reagieren nicht wie erwartet
- DPT 18.001 korrekt verwendet?
- Richtige Szenennummer im Slot hinterlegt?
- `Szene speichern` nur aktivieren, wenn Speicherbefehle wirklich genutzt werden.
- Für Steckdosen sind keine Szenen verfügbar.
- Hue-Szene abrufen: Liegt der Slot auf einem Kanal mit gültigem Ziel? Ein Kanal mit der Szenen-ID als Ziel funktioniert nicht.
- Dieselbe Szenennummer nicht gleichzeitig für ETS-Presets und eine Hue-Szene verwenden — sonst überschreiben sie sich gegenseitig.

<!-- DOC -->
## Inbetriebnahme-Checkliste

- Bridge-Erkennung passend gewählt: mDNS im selben VLAN oder manuelle IP bei Segmentierung
- Bridge gefunden, authentifiziert und Verbindungsstatus geprüft
- Benötigte Kanäle in der Kanalauswahl mit passendem Gerätetyp aktiviert
- Hue-Geräte auf der Seite Inbetriebnahme geladen und zugeordnet (oder Ziele über das WebUI von Hand eingetragen)
- Zieltyp und Hue Ziel pro Kanal geprüft
- Gerätetyp und Lampentyp passend zur realen Hardware
- Sync-Richtung und Polling passend zur Anwendung parametriert
- Benötigte Steuer- und Status-KOs mit GAs verbunden
- Bei Raum/Zone das gewünschte Rückmeldeverhalten getestet
- Lichtmanager global aktiviert, Manager-Anzahl geprüft und Kanäle sauber zugeordnet
- Lichtmanager-Funktion inkl. globaler, managerbezogener und kanalspezifischer Sperren getestet
- Szenensteuerung: Szenennummern, Aktionen, Preset-Werte und optionales Speichern geprüft
- Bei Szene + Lichtmanager: Verhalten nach Aus-Befehl bzw. Entsperren verifiziert
- Bei Taster/Schalter: Gewerk, Kurz-/Langdruck und Native-Hue-Aktion geprüft
- Bei aktivem Saison-Profil: Saison-Modus gewählt, Sommer-Stützpunkte eingetragen, Umschaltung im laufenden Betrieb verifiziert

<!-- DOC -->
## Lizenz und Haftung

Open-Source-Modul im OpenKNX-Umfeld.
Keine Gewährleistung; Nutzung in eigener Verantwortung.
Philips Hue ist ein Warenzeichen von Signify N.V.
