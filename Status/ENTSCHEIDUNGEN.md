# Entscheidungen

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
