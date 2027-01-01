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

