# Dokumentation der Raumstruktur und Raumelemente

Ein Raum wird aus einem Array erstellt, das 21x31 Integer speichert.

Somit ist ein Raum (momentan) 21 Tiles hoch und 31 breit, wobei ein Tile 32x32 Pixel groß ist.

Die folgenden Integer im Array stehen für die entsprechenden Raum-Elemente:
- 0 = Boden
- 1 = Wand
- 2 = Tür
- 3 = Stein
- 4 = Gegner Spawn
- 5 = Chest Spawn
- 6 = Händler Spawn
- 7 = Trainer Spawn
- 8 = Spieler Spawn

In dem Ordner *rooms*, welcher sich in *assets* befindet, ist eine Text-Datei aus der wir Räume lesen und in einen Vektor speichern können.

Grundsätzlich hat ein Raum immer eine Reihe von Wänden außen herum, wobei in 1 bis 4 der Himmelsrichtungen Türen vorliegen. Dann gibt es, innerhalb der Räume, Steine statt Wände als Hindernis und sonstige Entitäten werden an den für sie vorgegebenen Stellen gespawned.