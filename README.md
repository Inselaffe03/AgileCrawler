# AgileCrawler

## Inhaltsverzeichnis
1. [Projektstruktur](#projektstruktur)
2. [SCRUM Lifecycle mit GitLab](#scrum-lifecycle-mit-gitlab)
3. [Hinweise für eine gute README](#hinweise-für-eine-gute-readme)
4. [Releases und Pakete](#releases-und-pakete)
5. [CI/CD – Pipelines](#cicd--pipelines)

## Projektstruktur

```txt
AgileCrawler
├── README.md (diese Datei)
├── hello_world   (Codeordner für "Hello World")
│   ├── main.cpp
│   └── weitere Dateien für Sprint 0
├── src           (Codeordner für "AgileCrawler")
│   ├── main.cpp
│   ├── utils.cpp
│   └── (werden nachffolgend ergänzt)
├── docs (Dokumentation für Entwickler und Nutzer)
│   └── (werden nachffolgend ergänzt)
├── scrum (Scrum-Artefakte und Sprint-Dokumentation)
│   ├── projektziel.md
│   ├── definition_of_done.md
│   ├── story_points.md
│   ├── backlog.md
│   ├── tech_stack.md
│   ├── sprint_0
│   │   ├── sprint_goal.md
│   │   ├── sprint_review.md
│   │   ├── sprint_retrospective.md
│   │   └── increment
│   ├── sprint_1
│   │   ├── snapshot_product_backlog_end.png
│   │   ├── snapshot_product_backlog_start.png
│   │   ├── snapshot_sprint_backlog_end.mov
│   │   ├── snapshot_sprint_backlog_start.png
│   │   ├── sprint_1_planing.md
│   │   ├── sprint_goal.md
│   │   ├── sprint_review.md
│   │   ├── sprint_retrospective.md
│   │   ├── team_velocity_sprint_1.md
│   │   └── increment
│   ├── sprint_2
│   │   ├── snapshot_product_backlog_start.png
│   │   ├── snapshot_sprint_backlog_start.png
│   │   ├── sprint_2_planing.md
│   │   ├── sprint_goal.md
│   │   ├── team_velocity_sprint_2.md
│   │   └── increment
│   └── sprint_3
│       ├── snapshot_product_backlog_start.png
│       ├── snapshot_sprint_backlog_start.png
│       ├── sprint_3_planing.md
│       ├── sprint_goal.md
│       ├── team_velocity_sprint_3.md
│       └── increment
└── .gitignore
```

## SCRUM Lifecycle mit GitLab

Ziel des Projekts ist es, Scrum in einem realitätsnahen, aber kleinen Softwareprojekt mit C++ zu üben. GitLab wird dabei als Werkzeug zur Organisation und Nachverfolgung verwendet.

**Mapping von Scrum-Elementen:**
- **Sprint** → GitLab-Milestone
- **User Story** → GitLab-Issue
- **Task** → Unteraufgabe oder Todo innerhalb des Issues

**Verfügbare Boards:**
- [Product Backlog](https://gitlab.iue.fh-kiel.de/aem/aem-example-repo/-/boards/528)
- [Sprint Backlog (aktuell)](https://gitlab.iue.fh-kiel.de/aem/aem-example-repo/-/boards/526)
- [Impediments/Blocker](https://gitlab.iue.fh-kiel.de/aem/aem-example-repo/-/boards/530)
- [Team Workload](https://gitlab.iue.fh-kiel.de/aem/aem-example-repo/-/boards/532)

Weitere Infos:
- [Scrum mit GitLab](https://about.gitlab.com/blog/gitlab-for-agile-software-development/)
- [GitLab Tutorials](https://docs.gitlab.com/tutorials/scrum_events/)

### Projektname
**AgileCrawler** – Ein Dungeoncrawler, dessen Beschreibung sich aus der Abgabe der Projektidee ergeben (dieser Bereich wird in Kürze ergänzt).

### Ziel und Beschreibung
Das Projekt demonstriert den Einsatz von Scrum im Rahmen eines C++-Projekts mit 10 Personen. In Sprint 0 wird ein einfaches "Hello World"-Programm erstellt. In den folgenden Sprints wird das Hauptprojekt iterativ erweitert, z. B. durch Module, einfache Logik oder Nutzerinteraktion.

### Visuals
Screenshots oder Diagramme (z. B. Projektstruktur oder Burndown Charts) können in `docs/` abgelegt und hier verlinkt werden.

Dieser Bereich wird noch ergänzt.

### Installation

Beispiel:
```bash
cd hello_world
g++ main.cpp -o hello
./hello
```

Eigentliche Installationanleitung wird noch ergänzt.

Für spätere Sprints: Anleitung unter `docs/installation.md`.

### Nutzung
Zunächst Ausgabe "Hello, World!", später z. B. einfache Berechnungen, Menüführung etc.

Für das Hauptprojekt werden Anleitungen zur Verfügung gestellt innerhalb des Programms.

### Contributing
Beiträge im Rahmen des Kurses durch Gruppenmitglieder. Guidelines in `docs/contributing.md` (optional).

### Autoren
Die Projektgruppe (bitte hier namentlich oder mit Kürzel aufführen).

Projektgruppe INF-5:

- Jason Buche
- Mark Triloff
- Max Bergmann
- Christian Hohner
- Patrik Kallaba
- Malte Kahn
- Lukas Lensinger
- Justus Sager
- Lukas Schlicher
- Michael Titze

### Lizenz
Dieses Projekt steht ausschließlich im Sinne des Moduls AEM + PIC zur Verfügung.

## Releases und Pakete
Sobald Releases erstellt werden, werde diese im Release-Bereich zur Verfügung gestellt.

## CI/CD – Pipelines

Ziel: Automatisierung von Builds und Tests.

Links zu Vorlagen:
- [CI Beispiele (GitLab FH Kiel)](https://gitlab.iue.fh-kiel.de/aem/aem-ci-examples)