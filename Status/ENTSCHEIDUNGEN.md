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
