# 📋 Contact List Management System

A desktop contact management application built with **C++** and **Qt6**, demonstrating core data structures and object-oriented design principles.

---

## 📌 Project Description

This project is a Contact List Management System that allows users to:

- Add, search, update, and delete contacts
- Search contacts by **name prefix** in real time
- Toggle contacts as **favorites** and filter by them
- Persist contacts across sessions via **file handling**

---

## 🗂️ Project Structure

```
ContactList/
├── src/
│   ├── Main.cpp               # Entry point & full Qt UI construction
│   ├── Contact.h / .cpp       # Contact data model
│   ├── ContactManager.h / .cpp# Core contact operations (BST-backed map)
│   ├── FileManager.h / .cpp   # File persistence (ifstream / ofstream)
│   ├── functions.h / .cpp     # GUI event handlers
│   └── globals.h / .cpp       # Global Qt widget pointers
├── data/
│   └── contacts.txt           # Persisted contacts (CSV format)
├── CMakeLists.txt
├── .gitignore
└── README.md
```

---

## 🧱 Data Structures Used

### `map<string, Contact, CaseInsensitiveCompare>`
The core data structure. Backed internally by a **Red-Black Tree**, it stores contacts keyed by name with a custom case-insensitive comparator. This enables:
- **O(log n)** insert, delete, and lookup
- **Automatic alphabetical sorting**
- **Prefix search** via `lower_bound()`

### `vector<Contact*>` — Search Results
Holds **pointers** to contacts inside the map (not copies), so edits to search results reflect directly on the stored data.

### `vector<Contact>` — File Serialization
Used in `get_all_contacts()` to produce a snapshot of all contacts for writing to disk.

---

## ⚙️ Algorithms

| Algorithm | Location | Complexity |
|-----------|----------|------------|
| BST Search via `map::find` | `ContactManager` | O(log n) |
| Prefix Search via `lower_bound` | `ContactManager::search_contact` | O(log n + k) |
| Insert / Delete with rebalancing | `ContactManager` | O(log n) |
| Name update (erase + re-insert) | `ContactManager::update_by_name` | O(log n) |
| File serialization | `FileManager` | O(n) |

---

## ✨ Features

1. **Add Contact** — name, phone, email
2. **Real-time Prefix Search** — updates as you type
3. **Update Contact** — edit name, phone, or email individually
4. **Delete Contact** — removes from map and updates file
5. **Display All Contacts** — sorted alphabetically automatically
6. **Save / Load from File** — persists data between sessions
7. **Favorite Contacts** — toggle and filter by favorites

---

## 🏛️ Class Architecture

```
         ┌─────────────┐
         │   Contact   │  ← Pure data model (name, phone, email, favorite)
         └──────┬──────┘
                │ used by
    ┌───────────┼───────────┐
    ▼           ▼           ▼
ContactManager  FileManager  functions.cpp
(map + logic)  (ifstream/   (Qt GUI handlers)
                ofstream)
                │
           main.cpp
        (UI construction
         + global state)
```

---

## 🛠️ Technologies Used

- **C++17**
- **Qt6** — UI built programmatically (no Qt Designer)
- **CMake** — build system

---

## 🚀 How to Build and Run

### Requirements
- Qt6
- CMake 3.16+
- C++17 compatible compiler (GCC / Clang / MSVC)

### Build
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Run
```bash
./QtVsCodeExample
```
Or use VS Code with the **CMake Tools** extension.

---

## 📁 File Handling

Contacts are stored in `contacts.txt` in CSV format:
```
John Doe,01012345678,john@email.com
Jane Smith,01098765432,jane@email.com
```

Implemented using `ifstream` (load on startup) and `ofstream` (save on every change).

> **Note:** Favorite status is currently not persisted — this is a known limitation.

---

## 🤖 AI Usage Declaration

AI tools (Claude) were used as a development assistant for:
- Brainstorming data structure choices
- Debugging runtime errors
- Improving code structure and documentation

All suggestions were critically reviewed and modified 
to fit the project's design goals.

### Where I Disagreed with AI
**Architectural decision:** Claude suggested merging `FileManager` 
into `ContactManager` for simplicity. We rejected this because it 
violates the **Single Responsibility Principle** — `ContactManager` 
should only manage in-memory data, while file I/O belongs in its 
own dedicated class.

**Debugging case:** Claude repeatedly diagnosed a crash as a linker 
error. The actual cause was an uninitialized pointer being accessed 
at runtime — which we identified ourselves.

The final implementation, architecture decisions, and understanding 
were completed entirely by me.
