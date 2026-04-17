# 2026-04-17 – Core loop, pseudo-OOP architecture, and first playable scene

## Overview

This PR introduces the **core architecture of the engine**, built around a pseudo object-oriented design in C, along with a **functional game loop** and a **first playable scene (Qix prototype)**.

The goal is to establish a **modular, scalable foundation** for future game development on Game Boy using GBDK.

---

## Added

### 🧱 Core Architecture (Pseudo-OOP in C)

Implementation of a component-based architecture using structs + function pointers:

- `app_t`: Central application container
- Subsystems:
  - `input_t` → input handling
  - `render_t` → rendering lifecycle
  - `audio_t` → audio system (stub)
  - `memory_t` → memory system (stub)
  - `scene_manager_t` → scene lifecycle management

Each module follows a consistent pattern:
- `*_ctor` → initialization
- `*_dtor` → cleanup

This mimics **class-like behavior in C**.

---

### 🔁 Main Game Loop

Implemented in `main.c`:

```c
while (app.running) {
    input_poll(&app.input);
    scene_manager_update(&app.scenes, &app);

    render_begin(&app.render);
    scene_manager_render(&app.scenes, &app);
    render_end(&app.render);
}
```
