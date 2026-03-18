# Final Project — INFO0030

> **INFO0030 — Projet de Programmation · University of Liège**
> Final group project — C language with GTK

---

## Overview

The capstone project of the INFO0030 programming course, developed in a group.
It combines all skills acquired throughout the semester: **advanced C**, **GUI development with GTK**, the **MVC design pattern**, unit testing, documentation, and a full written report.

---

## Project Structure

```
info0030_Last_Project/
├── src/               # Core source code
├── source/            # Additional source modules
├── doc/               # Generated documentation (Doxygen)
├── rapport/           # Written academic report (LaTeX/PDF)
└── Makefile           # Build system
```

---

## Features

- **Graphical User Interface** built with **GTK**
- **MVC architecture** — clean separation between data model, view and controller
- Full **unit test suite** using Seatest
- **Doxygen** documentation for all public APIs
- **LaTeX report** documenting design choices, architecture and results

---

## Build & Run

```bash
# Install GTK dependency (if needed)
sudo apt install libgtk-3-dev

# Compile
make

# Run the application
./main
```

---

## Tools Used

| Tool | Purpose |
|------|---------|
| `gcc` | C compiler |
| `GTK 3` | Graphical User Interface |
| `MVC pattern` | Software architecture |
| `Seatest` | Unit testing |
| `valgrind` | Memory leak detection |
| `gdb` | Debugging |
| `Doxygen` | API documentation |
| `LaTeX` | Written report |
| `git` | Version control & collaboration |

---

## Key Concepts Practiced

- **GTK event-driven programming** — signals, callbacks, widgets
- **MVC design pattern** in C — decoupling logic from presentation
- **Group collaboration** via Git (branches, merge, conflict resolution)
- End-to-end software delivery: design → implementation → tests → documentation → report → oral presentation

---

## Author

**Jamaa Jair** — [LinkedIn](https://linkedin.com/in/jamaa-jair-286656137/)
University of Liège · B.Sc. Computer Science · 2022–2025
