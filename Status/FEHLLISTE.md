# Offene Befunde

- Die alte sichtbare Messung mit `DwmFlush` hatte 27,8 ms am 95. Perzentil. Für E3 sind höchstens 16,7 ms über einen vollständigen Durchgang gefordert.
- 134836-531259, `-replay` ohne Fenster. P95 27,126 ms, Maximum 115,084 ms und längere langsame Abschnitte ab etwa Bild 24.000. Vorlauf 085727-794518 auf demselben Weg mit P95 6,357 ms. 140442-901376 zeigt Fremdlast. Prüfen, ob ein verspäteter Arbeitsfaden das ganze Bild aufhält. Der Vergleich benutzt weder die Freigabe noch ein sichtbares Fenster.
