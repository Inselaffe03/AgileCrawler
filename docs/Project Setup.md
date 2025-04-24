# Setup der Configuration in CLion unter Windows

1. Bei ersten Öffnen des Projektordners sollte ein Fenster "Open Project Wizard" aufgehen.
2. Einfach mit Ok bestätigen
3. Dabei sollte die Build- und Excexute-Konfiguration automatisch erstellt werden.
	1. Es sollten 2 Konfigurationen vorhanden sein. "hello_world" und "agilecrawler"
4. Falls nicht:
	1. Konfigurationsmenü (edit Configurations) oben rechts öffnen.
	2. Linke Seite - Add new - CMake Application
	3. Ab hier gibt es 2 benötigte Konfigurationen
		- die hello_world configuration
			- den Namen entsprechend vergeben (z.B hello_world)
            - Target: "hello_world" auswählen
            - Excecutable: "hello_world" auswählen
            - Before launch: "build"
		- die agilecrawler configuration
			- den Namen entsprechend vergeben (z.B agilecrawler)
            - Target: "agilecrawler" auswählen
            - Excecutable: "agilecrawler" auswählen
            - Before launch: "build"
