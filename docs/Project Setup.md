# Setup der Configuration in CLion unter Windows

1. Bei ersten Öffnen des Projektordners sollte ein Fenster "Open Project Wizard" aufgehen.
2. Einfach mit Ok bestätigen
3. Dabei sollte die Build- und Excexute-Konfiguration automatisch erstellt werden.
	1. Es sollten 2 Konfigurationen vorhanden sein. "hello_world" und "agilecrawler"
4. Falls nicht:
	1. Konfigurationsmenü (edit Configurations) oben rechts öffnen.
	2. Linke Seite - Add new - CMake Application
	3. Ab hier gibt es 2 benötigte Konfigurationen
		1. die hello_world configuration
			1. den Namen entsprechend vergeben (z.B hello_world)
			2. Target: "hello_world" auswählen
			3. Excecutable: "hello_world" auswählen
			4. Before launch: "build"
		2. die agilecrawler configuration
			1. den Namen entsprechend vergeben (z.B agilecrawler)
			2. Target: "agilecrawler" auswählen
			3. Excecutable: "agilecrawler" auswählen
			4. Before launch: "build"
