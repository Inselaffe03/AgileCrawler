# Sprint-Planung für Sprint 1

##### Sprint-Ziel

*Sprintziel:* Prototyp erstellen
Product Owner:
> *"In diesem Sprint steht die Entwicklung eines ersten spielbaren Prototyps unseres 2D Top-Down-Dungeoncrawlers im Fokus. Ziel ist es, die grundlegenden Kernfunktionen des Spiels umzusetzen, um eine solide Basis für die weitere Entwicklung zu schaffen. Der Prototyp soll die Steuerung des Spielcharakters ermöglichen, einen ersten spielbaren Helden beinhalten sowie ein einfaches, aber funktionales Inventarsystem integrieren. Zudem wird ein Testlevel erstellt, das als Umgebung für erste Tests dient. Mit diesem Sprint schaffen wir die Grundlage für zukünftige Iterationen und beginnen, das Spielgefühl greifbar zu machen."*

##### Was kann im Sprint abgeschlossen werden nach DoD? (*Sprint-Backlog*)

Folgende Issues wurden für den Sprint ausgewählt:

- #116 Testraum erstellen
- #115 Hero erstellen
- #63 Steuerung des Spiels
- #25 2D-Top-Down-Ansicht implementieren
- #23 Sprite-Zeichnung als Spielcharakter einbinden
- #55 Inventarsystem
- #99 Spieleinstellungen-System
- #22 Startbildschirm erstellen

##### Wie wird die ausgewählte Arbeit erledigt?

- #116 Testraum erstellen
	- #144 Kollisionserkennung implentieren
	- #143 Render die Textur über den gesamten Raum
	- #142 Hintergrundtextur einfügen
- #115 Hero erstellen
	- #141 Held kollidiert mit Hindernissen (z.B. Wände)
	- #140 Existenz einer Methode zur Darstellung des Helden auf dem Bildschirm (z.B. eine rote Box)
	- #139 Held kann Schaden nehmen und sterben (Lebenspunkte <= 0)
	- #138 Attribute: Lebenspunkte (HP)
	- #137 Implementierung des Helden als eigene C++-Klasse
- #63 Steuerung des Spiels
	- #125 Aktion über Aktionstaste (LMB)
	- #124 Hotbar mit 5 Slots Wählbar über 1/2/3/4/5 und Mausrad
	- #123 Pausieren über Menü (ESC)
	- #122 Zielen übner (RMB)
	- #121 Item per Drag & Drop im Inventar bewegen
	- #64 Charakter bewegen (WASD)
- #25 2D-Top-Down-Ansicht implementieren
	- #86 Kameraperspektive festsetzen
- #23 Sprite-Zeichnung als Spielcharakter einbinden
	- #126 Sprite an Position des Objektes verknüpfen
	- #120 Heldenklasse erstellen erbt von SFML
	- #119 Sprite wird korrekt gerendert
	- #118 Hitbox einbauen
- #55 Inventarsystem
	- #152 Verschiedene Inventargrößen erlauben
	- #151 Anzeige des gesammelten Golds beim Öffnen des Inventars
	- #150 Item-Position über Drag & Drop verändern
	- #149 Inventar kann mit B geöffnet/geschlossen werden
	- #148 Effekt beim Hovern auf ein Item im Inventar
	- #147 ein Slot = ein Item
	- #146 Verhinderung vpn Überfüllung des Inventars
	- #145 Grid-basiertes Inventar
	- #129 Position des gesammelten Golds unten rechts
	- #128 Inventar hat begrenze Größe von 2x5
	- #127 Items sind stapelbar
- #99 Spieleinstellungen-System
	- #136 Reset-Knopf einbauen für Tastaturbelegung
	- #135 Tastenbelegung ist in einer Tabelle anklickbar bzw. veränderbar
	- #134 Tabelle mit sämtlichen Steuerungselementen anzeigen lassen
	- #133 Tastenbelegung über einen Kopf ändern lassen können
	- #132 Lautstärke-Regler einbauen
	- #131 Drop-Down-Menü für Schwierigkeit angeben
	- #130 Erstellung der Oberfläche
- #22 Startbildschirm erstellen
	- #159 Hintergrund als .png-Bild einfügen
	- #158 Highlight beim mit der Maus aktiven Button einfügen
	- #157 Button für das Beenden des Spiels einbauen
	- #156 Button für das Anzeigen der Credits einbauen
	- #155 Button für die Einstellungen einbauen
	- #154 Button für das Laden eines gespeicherten Spielstands einbauen
	- #153 Button für das Starten eines neuen Spiels erlauben