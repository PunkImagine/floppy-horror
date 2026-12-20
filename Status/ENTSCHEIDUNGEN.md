# Entscheidungen

## Auftrag 1B

- Die Originalfassungen liegen unter dem Namenszusatz `-v1`, damit der Bau der aktuellen Fassung sie nicht ersetzen kann.
- Beide Pfeilachsen und WASD bewegen dieselbe Auswahl. Die Steuerungstafel kehrt mit Enter zu Spielen zurück, damit Esc überall dieselbe Wirkung hat.

## Auftrag 1

- Schauplatz ist ein stillgelegtes Hallenbad bei Nacht. Wasser, Fliesen und die Akustik eines leeren Bades verbinden Bild, Ton und Bedrohung.
- Das Zielsystem ist Windows 11 mit x86-32, x87 und SSE2. Ein Software-Rasterizer ermöglicht freie Kameraneigung und echte dreidimensionale Einbauten.
- Prüfläufe schreiben nur auf ausdrücklichen Schalter ins Arbeitsverzeichnis. Unbeaufsichtigte Proben dürfen weder Eingaben abfangen noch Ton über die Lautsprecher ausgeben.
- Das Innenbild hat 960 × 540 Pixel und wird im Seitenverhältnis 16:9 ausgegeben. Acht CPU-Arbeitsbereiche teilen sich Tiefentest und Schattierung.
- Für nasse Böden gibt es einen eigenen gespiegelten Durchgang bei halber Kantenlänge. Die Beleuchtung statischer Flächen wird beim Start auf einem 8-cm-Raster berechnet.
- Schrift, Zeichnungen, Farbpaletten und Materialstrukturen sind Eigenarbeit. Keine Assets oder Laufzeitbibliotheken von Dritten.
- Die Prüfung kopiert bei belegt gemeldetem Rechner per GDI auf eine Speicherfläche in der vom F11-Fenster gemeldeten Größe. Die getrennte sichtbare Probe holt keinen Fokus und bricht bei Eingabe ab.
- Befund M1: Der Virenschutz hielt die erste 61.440-Byte-Datei exklusiv, danach war sie weg. Ein unveränderter Neubau mit demselben SHA-256-Anfang `b1c16e1ee61f0de2` lief anschließend regulär. Keine Schutzänderung. Rohverzeichnis des Fehlversuchs `Build/20261218-012202-746973`.
- Die Bankprüfung berücksichtigt den Kreiskontakt an der Ecke. Der erste Prüfer erwartete nur den Abstand zur Seitenfläche und meldete für `Build/20261218-013015-154132` einen Fehlalarm. Die Gegenprobe liegt im Innern der Bank.
- Bei 60 Spielschritten pro Sekunde erzeugt jeder Schritt 800 Stereopaare, also 48 kHz. Die reale Windows-Ausgabe nutzt `waveOut`. Die Prüfschalter schreiben denselben Mix und öffnen das Gerät pausiert.
- Der erste Kassenknall erreichte −32.768. Eine weichere Pegelbegrenzung hält den neuen Spitzenwert bei 20.335. Kein nachträgliches Normalisieren.
- Die drei Ventile können in jeder Reihenfolge geöffnet werden. Zwei Zugänge pro Flügel und ein Lageplan erlauben Rückzüge. Das Spiel pausiert beim Blick auf den Plan nicht.
- Der Bademeister hört Schritte und Ventile, prüft Sicht und findet Wege im aus der Kollision abgeleiteten Raster. Eine Pfeife hält ihn kurz an und verrät die Position. Die ersten Probewege endeten an den Ventilen. Ein geringeres Anfangstempo mit Zunahme pro Ventil ließ eine zweite Reihenfolge zu.
- Die Außenansicht beim Sieg trennt das Schlussbild räumlich vom großen Ausgangsschild. Die Kamera ändert dafür nicht die gespeicherte Spielerposition.
- SSE2 mit FTZ und DAZ lässt ausklingende Filterzustände zu Null werden. Das vermeidet einen messbaren Einbruch bei langer Stille.
- M4: Der alte Dauerlauf in `Build/20261218-020105-324008` kam nur auf 15 Neustarts. R im Versteck hatte keine Wirkung. Die Randroute verlässt nun die Ecke und pfeift. Der Prüfer verlangt alle 20 Spielenden in Reihenfolge und kontrolliert beide Figuren je Schritt.
- M4: Zusätzliche Kollisionskörper schützen die Rohre, Kesselarmaturen und Rettungsringe. Abstand zur Steigleitung im Eingang vorher 2,34 cm (`Build/20261218-081312-450138`), danach 36,60 cm (`Build/20261218-081417-413649`).
- Im alten 25-cm-Raster fehlten Ziele am Pfeiler und in den Kabinen. `-corner` belegte 1.047 Suchfehler (`Build/20261218-081828-660282`). 20 cm Zellweite und 24 cm quadratischer Freiraum verbinden auch die Nischen. Der erste Nachtest endete vor dem Zugriff (`20261218-082028-951798`).
- Das neue Raster bringt den Gegner auf dem Umweg früher ans Becken. Nach zwei Niederlagen (`20261218-082100-092571`, `20261218-082157-553951`) weicht die Prüffigur seitlich aus und pfeift beim Drehen von A. Die Spielregeln bleiben gleich.
- Ein Sprint auf den Bademeister verringerte den Abstand auf 1,37 cm (`Build/20261218-082456-794021`). Die Figuren wahren jetzt 62 cm Abstand. Für den Zugriff muss Platz am Pfeiler sein, damit die Schulter die Kamera nicht verdeckt. Das Absinken folgt dem Gesicht.
- Die Kopfdrehung hinterließ Teile der dritten Achse im nächsten Körper oder Handrad. Die Drehung um die Hochachse setzt nun alle Komponenten neu. `grab.bmp` und `sink.bmp` zeigen den Zugriff vor und nach dem Absinken.
- Der Vergleich von `-journey` und `-replay` fand 8.322 abweichende Pixel (`Build/20261218-082914-698949`, `20261218-082921-925451`). Beim Handrad belegte `loadi` das Register des Flächenindex neu. Die Farbbytes landeten in der Decke. Geometrievergleich in `20261218-083237-950146`. Der Prüflauf kontrolliert die statischen Flächen nach jeder regulären Bildberechnung.
- Rohdaten werden nur unter neuen Dateinamen angelegt. Ein direkter Prüflauf braucht daher ein leeres Verzeichnis. Das Bauskript trennt die Durchgänge automatisch.
- Die Datendiskette enthält den Windows-Langnamen und den DOS-Namen `FLOPPY~1.EXE`. Festes Datum und eine aus dem Inhalt abgeleitete Datenträgernummer ermöglichen gleiche Abbilder. Eine andere Dateilänge im letzten Cluster kann korrektes FAT12 sein. Deshalb prüft der Test diesen Fall beim Bytevergleich.
- `-north` traf den breiteren Kesselrand in `Build/20261218-083559-511532`. Die Folge tritt zur Seite und kehrt zum bisherigen Ziel zurück. Der Prüfer erwartete dafür zunächst 100 Kontakte, tatsächlich sind 95 der 199 Schritte blockiert (`20261218-083638-001507`).
- Bei früher Ankunft lag der Start des Bademeisters 1,77 cm vor der Kamera (`Build/20261218-084502-485704`). Ist der Platz besetzt, erscheint er rechts vom Turm. `-dive` belegt jetzt 436,50 cm beim Erscheinen und 85,94 cm beim Zugriff (`20261218-084633-696706`). Der Prüfer kontrolliert den Abstand bei jedem aktiven Schritt.
- Zusatzdiagnose in `Build/20261218-084852-200580` mit eigenem Einstieg und unveränderten `.inc`-Dateien. Je Zelle ein stehendes, durchgehend hörbares Randziel, damit Aufgeben und Steckenbleiben unterscheidbar sind. Bei gerundeten Zentimeterpositionen 24.873 Ziele, davon 1.351 mit Ausweichzelle. Alle nach 18.345.821 Schritten erreicht. Die geometrische Prüfung mit beiden Rundungen an Zellgrenzen erfasst 24.964 Zellen. Gegenproben mit Ziel im Becken und angehaltener Bewegung in `084833-594401` und `084842-590078`.
- Beide alten Fluchtwege beginnen bei B. Die vier übrigen Reihenfolgen wurden erst mit eigenen Eingabefolgen erprobt. Bei C–A–B kam der Gegner auf dem Rückweg zuvor an die Figur heran (`131725-445733`). Ein Pfiff beim Verlassen der Dusche half (`131738-350759`). Der Dauerlauf prüft jetzt alle sechs Folgen im selben Spielprozess.
- Dauer, Tasten und Blickänderungen der Probewege passen in je 16 Bit. Damit kostet die Erweiterung auf sechs Ventilfolgen insgesamt 512 Bytes mehr als `bedc839`. Die zwölf unveränderten Wege liefern dieselben 134 Bilder, Tonspuren und Spielprotokolle.
- Im ersten erweiterten Dauerlauf `132119-832631` scheiterte C–A–B in Runde neun. Das Aufladen der Ausdauer hing vom globalen Takt ab. Die Sprintstrecke wich ab Schritt 63.003 vom Einzellauf ab. Die Erholung nutzt nun den Rundentakt. In `132555-551273` entsprechen alle 22.060 verglichenen Schritte der vier Zusatzwege den Einzelversuchen. Der Prüfer berechnet die Ausdauer für jeden Spielschritt neu.

## Auftrag 1B · E1

- Auswahl auf Tastenkanten mit WASD und beiden Pfeilachsen. Gedrückte Bewegungstasten dürfen nach einer Niederlage keine Menüauswahl verschieben.
- Im Licht sieht der Bademeister bis 19,4 m weit, ohne Lampe höchstens 5,1 m und beim Schleichen 2,75 m. Wände verdecken weiterhin die Sicht. Bei durchgehender Verfolgung holt er in den Erholungspausen auf.
- Q prüft die Sicht vor dem Löschen des Lichts. Der Körper bleibt auf der zuletzt begehbaren Stelle und nur die Kamera wechselt. Damit gibt es keinen Sprung in eine Wand beim Verlassen.
- Die in Auftrag 1 gewonnenen sechs Wege scheiterten mit der neuen Wahrnehmung. Die Eingaben wurden mit der unveränderten Spiellogik neu erprobt, einschließlich des Vorabversuchs am verschlossenen Ausgang. Die vorige Ruheposition der Randprobe ist jetzt früher einsehbar.
- Der eigene Testbau unter `Build` nimmt nur Dauer, Tasten und Blickänderungen entgegen. Die ausgelieferte Datei enthält diesen Anschluss nicht.
- Die Erscheinungen richten sich nach der Bewegung. Zwei gleiche Eingabefolgen mit anderem Startzeitpunkt prüfen die Variation, genaue Wiederholungen prüfen die Reproduzierbarkeit. Der Beobachter am normalen Spielfenster liest nur fertige Bildzustände.
- `A2150` beim ersten Bau des Schlunds kam von einem unzulässigen Register bei `fidiv`. Der Divisor liegt jetzt im Speicher. Die erste Hand hatte in 142121-095834 einen offenen Übergang. Beide angrenzenden Ringe teilen nun dieselbe Achse, die Überbelichtung durch die Lampe ist behoben.
- Vorhänge und Rohre sind eigene Verdeckungen vor der ruhenden Kamera. Gedämpfter Schall im Spind und hinter der Gummibahn erhält die Richtung der Schritte. Hinter den Rohren bleibt der Raum offen.
- Ein zweiter Link mit `GAME_ONLY` entfernt auch die außerhalb des Prüfblocks bedingten Fenster- und Messpfade. Die Differenz beider Dateigrößen berücksichtigt die Auswirkungen auf Importtabellen und Ausrichtung.
- Vor dem echten Eingabelauf wird die Wegwahl mit verzögerten Tastenwechseln geprüft. Bei langem Stehen vor der Kasse wurde der Einstieg beobachtet. Der Prüfer nutzt dann den Sprint zur Halle und geht am nördlichen Ende des Spinds hinein. Alle 26 Vorproben erreichten den Ausgang.
- Beim fensterlosen Durchgang 182905-163353 während weiterer Arbeiten gab es zwei Ausreißer über 500 ms. Im getrennten Lauf 183031-435683 betrug das Maximum 13,654 ms. Die Ursache des ersten Befunds ist unklar. Beide waren DIB-Läufe, der sichtbare Nachweis bleibt separat.
- Die E1-Programmfassung ist unter `ac29aac` gesichert und separat aus Git gebaut. Solange die Anwesenheit `fragen` meldet, wird parallel zur ausstehenden Fensterprüfung der nächste unabhängige Schritt bearbeitet.

## Auftrag 1B · E2

- Vor dem ersten Titelbild entstehen Geometrie, Licht und Wege im Speicher. Die Schleuse wechselt den Raum in einem Spielschritt und behält die gemessene Spielzeit. Nicht initialisierter Speicher kostet keinen Platz auf der Diskette.
- Die eigenen Motive werden mit vierfacher Kantenlänge gezeichnet und als Differenzen zu den schon bekannten Nachbarfarben codiert. Der Wandabzug und die vergrößerte Lesefassung verwenden dieselben Daten. Die Schrift stammt aus dem Spiel.
- Für die Stimme und die Markenmechanik rechnet das Bauskript mit 96 kHz. Die gespeicherten Differenzen sind mono mit 24 kHz. Das Spiel erzeugt Richtung und Nachhall auf dem 48-kHz-Stereobus. Alle Quellen liegen in `Content`. Das vorhandene [NumPy](https://numpy.org/) (BSD-3-Clause) dient nur den eigenen Rechnungen beim Bau.
- Die erzeugte Datei heißt `trackdata.inc`. Der vorige Name verdeckte `tracks.inc` und löste eine Doppeldeklaration `A2005` aus. Bei den Fachschildern wird der variable Zeilenversatz nach der konstanten Texturkoordinate gesetzt, da `MASM` die Differenz im Makro mit `A2032` ablehnte.
- Die Probe des Bildprüfers 184759-989974 meldete den lesbaren Lageplan als leer. Sie betrachtete nur Blau. Jetzt muss in mindestens einem der drei Farbkanäle echte Bildvariation vorhanden sein, eine leere Aufnahme scheitert weiterhin. Der überlange Bedienhinweis kam vom vorzeichenbehafteten Stationswert −1 und ist behoben. Die Warnlampe sitzt über der Beschriftung.
- Die erste Handrechnung zur Tonprüfsumme verwechselte beim Rotieren den Übertrag. Die drei Werte −2, 3 und 7 ergeben mit fünf Stellen Linksrotation und XOR `FFFFFB98`. Die Gegenprobe ändert einen Tonwert, die Bildprobe einen Farbkanal eines Pixels.

## Auftrag 1B · E3

- Der Sucher hinter der Rufanlage folgt Schall und dem Summen der Lampe. Nur in Armlänge prüft er den direkten Kontakt. Die Rufhörner tragen jeden Pfiff, das Betäuben bleibt an die ursprüngliche Erholungszeit gebunden.
- Die Rufreihenfolge steht auch auf dem gezeichneten Schaltplan. Farbe, Wort und Nummer bleiben unterscheidbar. Falsche Pfiffe verbauen die Lösung nicht.
- Das Messprotokoll der normalen Fensterfassung enthält jetzt Abschnitt, Aufgabe und ausgelösten Inhalt. Für E1 gilt das alte Format in dessen separatem Neubau.
- Ab dem zweiten Inhaltsabschnitt speichert die Bildkodierung nur noch benutzte Palettenfarben. Arbeitsflächen haben zwei Bildpunkte je Zentimeter und eigene Verkleinerungsstufen. Der Lageplan, das Versteck und die vergrößerten Abzüge zählen nicht als Beleg für die Sichtbarkeit eines Materials.
- Der Spiegel bekommt eine weitere CPU-Ansicht mit gespiegelter Kamera. Genau dieselbe Ebene und die drei Metallstege begrenzen den Lichtweg. Eine sichtbare Figur im Spiegel soll sich durch Ausrichten des Kegels festhalten lassen.
- Der erste Nahblick 221857-475242 war überbelichtet. Die Patientin hat deshalb einen eigenen gerichteten Lichtanteil, der sie im Spiegel auch im Nebel erkennbar hält. Die feineren Oberflächen werden vor der Ganzzahlrundung skaliert, da sonst jede zweite Zeile und Spalte verloren geht.
- Der Hilfstest akzeptiert E1 und E2 anhand des Git-Objekts, protokolliert den Fensterstatus und darf beim Start einmal für das eigene sichtbare Spiel den Vordergrund anfragen. Jede fremde Eingabe bricht ab. Die HUD-Definitionen der Station müssen vor dem Schlussmenü stehen (A2006/A2114 beim ersten Laborbau).
- Nach einem Tod in den Technikräumen wiederholt Enter den Abschnitt. Die bisherige Zeit und geräumte Etagen bleiben erhalten. R beginnt mit allen Ventilen von vorn.
- Die Wache nutzt denselben geöffneten Gang wie der Spieler. Deshalb berechnet der Start beide Wegnetze und tauscht sie erst nach dem Hochziehen des Gitters. Der Motor lockt die Wache durch den Ostgang.
- A2008 durch den reservierten Namen LOW und A2006 durch CELLS vor der Definition beim Laborbau behoben. Abbruch 13 im Lichtaufbau (223015-840739) blieb auch mit größerem Puffer bestehen. Die Koordinaten an den Kästen und 96 Flächen der Streben waren durch flüchtige Register verfälscht. Nach Korrektur wieder ursprünglicher Puffer und unabhängige Prüfung aller Flächenecken. Die Kessel tragen Manometer mit sichtbaren Zeigern.
- Vom ersten bis zum letzten blauen Takt kann man mit voller Ausdauer übersetzen. An den anderen Ufern zeigen Farbe, Schrift und Balken die nächste Welle an. Die handgebaute Wasserkante benutzt dieselben Koordinaten wie die tödliche Zone.
- Vier physikalisch vorausberechnete Lichtfelder mit je zwölf Phasen werden im Bild interpoliert. Die senkrechten Wasserkanten tragen durchgehendes Beckenmaterial. Die Namenskollision A2005 ist mit `tideSignal` behoben.
- Windows verweigerte dem Titel den Vordergrund. Der Prüfer blendet kurz nur das eigene Fenster oben ein und darf ausschließlich auf seiner freien, aktiven Titelfläche am vorhandenen Zeigerstand klicken. Prüfpunkte, Fensterklasse, Prozess, Fokus und letzte Eingabe sichern das ab. Die Prüfung wartet auf den tatsächlichen Vordergrund.
- Auf Bahn 17 bestimmt der Weg rückwärts zwischen den Linien, wie viel Leine eingeholt ist. Wer den Blick verliert, kann am Becken erneut werfen. Die Nummer der Geretteten hängt sichtbar an ihrem Armband.
- Beim ersten Bau kollidierte `laneName` mit einer Beschriftung (A2005). Die Eckprüfung 075200-598558 fand vier Vorhangstützen weit draußen, weil `eax` nach dem Bau der Schiene einen Flächenzeiger enthielt. Jede Stütze erhält ihre eigene Koordinate.
- 075213-329513 enthielt einen lesbaren, vom Farbtest abgewiesenen Lageplan. Der Prüfer zählt auf Plänen jetzt Wand, Boden, Standort, Blickrichtung, Legende und die Markierungen beider Seiten. Leere Bilder, Bilder ohne Positionspunkt und eine normale Spielansicht werden verworfen. Die Leine wurde nach Sichtung der Nahaufnahme in einzelnen Windungen über den Haken gelegt.
- Der Südpunkt trägt den Pfiff den ganzen Hauptgang entlang. Nur die Wache auf der Platte löst die Presse aus, 224 Takte lang steht sie still. Das Licht verrät die Flucht durch den Nordgang. Die Ausgabe verwendet erneut das Blatt aus dem Westen und zeigt auf der zweiten Fassung den Stempelabdruck.
- E3 · Der Eintrag 03:17 wird an der Kasse mit dem Blick auf einer richtigen Uhr eingestellt. Die eine Marke öffnet einen von zwei Ausgängen. Bild und Ton tragen die Folge der Entscheidung bis ins Menü.
- E3 · Die Uhr lässt sich nur an der Station verstellen. Bei einer falschen Minute hilft die Akte, davor das Gedächtnis. Die Fenster zeigen vor dem Einwurf die jeweils Zurückbleibenden.
- E3 · Die statischen Bauteile werden vor dem Aufbau im Ganzzahlraum versetzt. So benutzen Spinde, Fenster, Ringe und Lampen je eine Routine. Auch Figuren und Abdruck benutzen Laufzeitschleifen. Der Platz kommt der Geschichte der Wache zugute.
- E3 · Die Kasse zeigt die Rolle des Spielers erst nach dem Zusammensetzen. Halten von E schaltet die Bewegungstasten nur am Betrachter um. Loslassen gibt den Weg sofort frei, die Streifen bleiben liegen.
- E3 · Der schnelle Weg benutzt andere Kurven, Ventilfolge B–A–C, knappe Aktionsradien, Spinde und Pfiffe. Eine zweite MASM-Instanz liest dieselben Eingaben Takt für Takt. Titel, Bildpausen, Tode und Schlussmenü zählen nicht.
- Die Linkbereiche beginnen schon vor den Windows-Funktionen. Die zweite Fassung lässt auch die Zähler an den Spielstellen aus, damit der Mindestumfang ohne einzelne Messanweisungen nachweisbar ist. Für das Vollbild zählen zusätzlich alle gleitenden Sekunden ab einem präsentierten Bild.
- Für den Größenvergleich konkurrieren Auflösung und Farbreduktion im selben Format. Bei Tönen hat die 12-kHz-Gegenprobe die gleiche Dauer und Bandbegrenzung vor der Halbierung. Der Vergleich im Spiel ändert im betrachteten Ausschnitt je eine Oberflächen- oder Lichtquelle, damit sich Unterschiede zuordnen lassen.
