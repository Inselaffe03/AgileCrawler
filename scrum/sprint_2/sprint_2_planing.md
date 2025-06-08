##### Sprint-Ziel

*Sprintziel:* **Erweiterung und Verbesserung des Prototypen**

Product Owner:
> "In diesem Sprint erweitern und verbessern wir den spielbaren Prototypen, indem wir das Inventarsystem vollständig umsetzen und erste Interaktionen mit Items ermöglichen. Zudem werden feindliche NPCs eingefügt, grundlegende Kampfmechaniken integriert und ein einfacher Raumgenerator entwickelt, um das Spielgefühl weiter zu schärfen und die Basis für erste Gameplay-Loops zu schaffen."

##### Was kann im Sprint abgeschlossen werden nach DoD? (*Sprint-Backlog*)

Folgende Issues wurden für den Sprint ausgewählt:

- [#55](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/55) Inventarsystem
- [#87](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/87) Enemy-NPC-System
- [#117](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/117) Raumstruktur
- [#24](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/24) Itemsystem
- [#34](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/34) PvE-Kampfsystem
- [#56](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/56) Lootsystemfür Kisten und Gegner
- [#70](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/70) Erfahrungssystem
- [#74](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/74) Neutral-NPC-System
- [#79](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/79) Level-Generator
- [#218](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/218) verschiedene

##### Wie wird die ausgewählte Arbeit erledigt?

- [#55](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/55) Inventarsystem
    - [#213](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/213) Es soll möglich sein 2 Inventare anzuzeigen
- [#87](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/87) Enemy-NPC-System
    - [#98](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/98) Gegner-Spawnpunkte sind in der Map definiert oder zufällig generiert.
    - [#97](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/97) Gegner bewegen sich im Level (z.B. Patrouillen oder Spielerjagd).
    - [#96](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/96) UI zeigt die erhaltenen XP (z.B. "+25 XP" Pop-Up)
    - [#95](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/95) XP wird der Spieler-Statistik korrekt hinzugefügt.
    - [#94](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/94) XP kann vom Spieler durch Berührung automatsich aufgenommen werden.
    - [#93](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/93) Nach dem Tod lässt der Gegner XP fallen (z.B. leuchtende Kugel, Text oder Partikel).
    - [#92](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/92) Gegner können besiegt werden (HP auf 0) → Sterbeanimation oder -effekt wird ausgelöst.
    - [#91](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/91) Gegner verfügen über definierte Attribute: HP, Schaden, Bewegungsgeschwindigkeit
    - [#90](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/90) Gegner greifen den Spieler an, wenn er sich in Reichweite befindet (Nahkampf).
    - [#89](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/89) Gegner reagieren auf Angriffe (nehmen Schaden, Animation, Rückstoß optional).
    - [#88](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/88) Spieler kann feindliche NPCs angreifen (z.B. mit Schwert, Projektil).
- [#117](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/117) Raumstruktur
    - [#169](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/169) Geladene Räume entsprechen exakt den gespeicherten Raumdaten.
    - [#168](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/168) Räume können aus dem Speicherformat korrekt geladen werden.
    - [#167](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/167) Die gespeicherten Dateien sind valide und lesbar (z.B. per Texteditor veränderbar)
    - [#166](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/166) Räume können korrekt in das Speicherformat gespeichert werden.
    - [#165](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/165) Die Raumdatenstruktur untersützt dynamisches Hinzufügen, Entfernen und Modifizieren von Raumelementen ohne Fehler.
    - [#163](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/163) Implementierung der Raumdatenstruktur
    - [#162](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/162) Ein Entwurf der Datenstruktur für Räume ist erstellt und nachvollziehbar dokumentiert.
    - [#161](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/161) Es liegt eine dokumentierte Liste der Raumelemente vor (z.B. Wände, Türen, Gegner, Items).
- [#24](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/24) Itemsystem
    - [#177](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/177) Waffen als Items integrieren
    - [#176](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/176) Item-Verwendung und Effekte
    - [#174](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/174) Item-Basissystem verbinden mit Inventarsystem
    - [#173](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/173) Item-Basissystem erstellen
- [#34](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/34) PvE-Kampfsystem
    - [#114](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/114) Schaden über dem getroffenen Charakter als "Floating Number"
    - [#113](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/113) Die Lebensanzeige des Spielers aktualisiert sich bei Treffen korrekt
    - [#110](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/110) Wenn die HP des Spielers 0 erreicht stirbt der Spieler
    - [#109](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/109) Spieler verliert HP bei gegnerischen Treffern
    - [#108](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/108) Angriffe verursachen Schaden am Spieler
    - [#107](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/107) Jeder Gegner hat eigene Statistiken HP, Angriffsschaden, Angriffsrate.
    - [#106](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/106) Gegner greifen den Spieler aktiv an, wenn er in Angriffsreichweite
    - [#104](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/104) Gegner können besiegt werden (HP auf 0) und verschienden anschließend oder fühlen eine Todessequenz aus
    - [#103](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/103) Der Spieler kann Gegner angreifen (z.B. per Tasteneingabe)
- [#56](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/56) Lootsystemfür Kisten und Gegner
    - [#201](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/201) Integration des Lootsystems mit dem Itemsystem
    - [#200](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/200) Integration des Lootsystems mit dem Inventarsystem
    - [#199](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/199) Lootanzeige und Itemaufnahme
    - [#198](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/198) Gegner-Loot basierend auf Gegnertyp und Schwierigkeit
    - [#197](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/197) Zufällige Lootgenerierung für Kisten
    - [#196](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/196) Lootsystem-Grundgerüst implementieren
- [#70](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/70) Erfahrungssystem
    - [#212](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/212) Trainerinteraktion für Fähigkeitenkauf mit XP
    - [#210](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/210) Erfahrungspunkte-Anzeige im UI
    - [#209](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/209) Erfahrungspunkte durch Kämpfe sammeln
- [#74](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/74) Neutral-NPC-System
    - [#184](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/184) Verknüpfung von XP-System mit Trainingskauf
    - [#183](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/183) Dynamisches Angebotssystem für Händler
    - [#182](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/182) Trainings-NPC mit Fähigkeitenkauf gegen XP
    - [#181](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/181) UI-System für Händler- und Trainingsmenüs
    - [#180](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/180) Händler-NPC mit individuellem Inventar
    - [#179](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/179) NPC-Basis-Interaktionsystem implementieren
- [#79](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/79) Level-Generator
    - [#102](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/102) verschiedene Arten von Raumtypen festgelegt
    - [#101](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/101) alle Räume sind über Pfade erreichbar (kein Soft-Lock möglich)
    - [#82](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/work_items/82) Räume werden zufällig verbunden (per Tür oder Korridoren)
- [#218](https://gitlab.iue.fh-kiel.de/aem/aem-2025/aem-team-5/agilecrawler/-/issues/218) verschiedene Auflösungen sollen unterstützt werden