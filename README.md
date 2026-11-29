# SPL DJ Project

A C++ DJ session and playlist management system that combines **efficient cache memory management** with **BPM-based track mixing** to transition smoothly between songs.

## Key Features
- **Playlist Management:** Organizes and processes audio tracks and playlists dynamically during a live DJ session.
- **Cache Management:** Implements a dedicated caching layer to minimize redundant loading and optimize memory footprint and access latency.
- **BPM-Based Mixing:** Analyzes track BPM (Beats Per Minute) to select and blend transitions between consecutive tracks.
- **Resource & Memory Safety:** Designed with strict C++ memory management practices (RAII, deep copying, and clean teardown) to prevent memory leaks and undefined behavior.

## Tech Stack
- **Language:** C++ (C++11 / C++17)
- **Build System:** Make / g++
- **Verification & Debugging:** Valgrind (memory leak & invalid access verification)

## Build & Run

Clone the repository and compile using `make`:

```bash
git clone [https://github.com/Liammed/spl-dj_project.git](https://github.com/Liammed/spl-dj_project.git)
cd spl-dj_project
make
