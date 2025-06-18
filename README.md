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

# PIC Anforderungen
> Dieses Dokument dient der Nachverfolgung, Dokumentation und Selbsteinschätzung zu den Projektanforderungen.

---

## 1. Erzeugung eines ausführbaren C++ Programms
| Name         | Erledigt ✔️ / ❌ | Kommentar |
|--------------|------------------|-----------|
| | |  |

---

## 2. Bibliothek mit eigenem Namespace
| Name         | Erledigt ✔️ / ❌ | Kommentar |
|--------------|------------------|-----------|
| | |  |

---

## 3. Externe Bibliotheken
| Name | Erledigt ✔️ / ❌ | Kommentar                                                                                                             |
|------|------------------|-----------------------------------------------------------------------------------------------------------------------|
| -    |✔️ | es wird SFML, ImGUI und box2d genutzt. Siehe Ordner dependencies, in der Hierachisch die Bibliotheken gefetch werden. |

---

## 4. Nutzung von CMake
| Name | Erledigt ✔️ / ❌ | Kommentar                                                                                                                                                                                                                                                                                                                                                                                                                                  |
|------|------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| -    | ✔️             | CMake wird genutzt. Es gibt mehrere CMakeLists.txt, um die Orientierung beizubehalten. Eine für das Projekt, eine für die src-Datein und einige getrennte für die Bibliotheken: agilecrawler/CMakeLists.txt, agilecrawler/src/CMakeLists.txt, agilecrawler/dependencies/CMakeLists.txt, agilecrawler/dependencies/box2d/CMakeLists.txt, agilecrawler/dependencies/imgui-sfml/CMakeLists.txt, agilecrawler/dependencies/sfml/CMakeLists.txt |

---

## 5. Objektorientierte Analyse und Architektur
| Name | Erledigt ✔️ / ❌ | Kommentar |
|------|------------------|-----------|
| -    | | |

---

## 6. Funktionsüberladung
| Name         | Erledigt ✔️ / ❌ | Kommentar |
|--------------|------------------|-----------|
| | | |

---

## 7. Operatorüberladung
| Name   | Erledigt ✔️ / ❌ | Kommentar                                                                                                                                               |
|--------|------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------|
| Patrik |  ✔️ | Das A* Pathfinding nutzt eigene Nodes aus Points. Erstere und letztere haben Operatorüberladungen für `==`,`+`,`<`. AStarPathfinder.h line 27,28, 40ff. |

---

## 8. Datei- und Konsolen-IO
| Name         | Erledigt ✔️ / ❌ | Kommentar |
|--------------|------------------|-----------|
| | | |

---

## 9. Smart Pointer
| Name   | Erledigt ✔️ / ❌ | Kommentar                                                     |
|--------|------------------|---------------------------------------------------------------|
| Patrik |  ✔️ | Im entityHandler werden Entitäten durch unique_ptr verwaltet. |

---

## 10. Weitere Standard-Container
| Name   | Erledigt ✔️ / ❌ | Kommentar                                                                                                                                                                                                                                                                                                                 |
|--------|------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Patrik |✔️ | Verwendet: <br>`std::map` in für die Attribut Zuweisung des Players: Player.h Line 43ff.<br>`etd::priority_queue` um Knoten mit den geringsten Kosten effizient abzurufen. AStarPathfinder.h line 82. <br> `std::unordered_map`, um bereitsbesuchte Knoten schnell nachschlagen zu können. AStarPathfinder.h line 83 <br> |

---

## 11. Spaß am Projekt 😄
| Name   | Spaßlevel 1–5 ⭐ | Kommentar                                                           |
|--------|------------------|---------------------------------------------------------------------|
| Patrik | ⭐⭐⭐⭐⭐           | hat spaß gemacht, vorallem der Unfug den man mit box2d machen kann. |

---

## 12. Laufzeitpolymorphismus
| Name    | Erledigt ✔️ / ❌ | Kommentar                                                                                                                                                                                                                                                             |
|---------|------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Patrik  | ️✔️             | virtuelle Methoden in der NPC base Klasse, um das GUI zu rendern. Aufgteilt in verschiedene Bereiche des Fensters, die von deriving Klassen genutzt werden, um ihre eigenen Inhalte z.B Shop für Items oder Klassenverbesserung darzustellen. neutralNPC.h line 39ff. |

---

## 13. Move-Semantik
| Name         | Erledigt ✔️ / ❌ | Kommentar |
|--------------|------------------|-----------|
| ...          | ...              | ...       |

---

## 14. Vermeidung von Heap-Allokationen mit new und delete
| Name   | Erledigt ✔️ / ❌ | Kommentar                                                                                                                                                                                                                                                                                           |
|--------|------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Patrik | ✔️              | Im gesamten Code ist kein `new` und dazugehöriger `delete` zu finden. Entitieyys werden mit uniyyque_ptr verwaltet im EntityHandler. Es wurde bewusst auf shared_pointer hier verzichtet, um overhead zu vermeiden und da das Besitzverhältnis klar im entityHandler liegt und dort zu bleiben hat. |

---

## 15. Eigene Templates
| Name   | Erledigt ✔️ / ❌ | Kommentar                                                                                                                                                            |
|--------|------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Patrik |  ✔️ | Erst zum Schluss des Projektes Template funktionen hinzugefügt, um eine Schadensminderung von main vorzunehmen. Da main eine katastrophe ist. Siehe template ordner. |

---

## 16. Debugging
| Name   | Erledigt ✔️ / ❌ | Kommentar                                                                                                                                                                                                                                                                                             |
|--------|------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Patrik | ✔️ | Dank dem Debugger wurde es einfach zu verstehen, dass der Aufruf der collisionhandling vor dem des Löschens der Entitäten kommen muss. Da sonst versucht wird auf bereitsgelöscht Entitäten zuzugreifen bzw. ihre ID's überprüft werden, die es nicht mehr gibt, da diese schon gelöscht worden sind. |

---

## 17. Profiling
| Name         | Erledigt ✔️ / ❌ | Kommentar |
|--------------|------------------|-----------|
| ...          | ...              | `valgrind` und `perf` genutzt, Engstellen im IO identifiziert. |

---

## 18. Git
| Name         | Erledigt ✔️ / ❌ | Kommentar |
|--------------|------------------|-----------|
| ...          | ...              | Commits sauber, Branching-Strategie vorhanden. |

---

## 19. Statische Codeanalyse
| Name         | Erledigt ✔️ / ❌ | Kommentar |
|--------------|------------------|-----------|
| ...          | ...              | `clang-tidy` mit Custom-Konfiguration, einige Hinweise übernommen. |

---

> Bitte jede erledigte Anforderung mit ✔️ (oder ❌) und optional einem Kommentar versehen. Spaßlevel: ⭐ = wenig, ⭐⭐⭐⭐⭐ = maximal.
