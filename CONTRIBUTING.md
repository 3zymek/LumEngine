# Contributing to LumEngine

LumEngine is a solo-developed C++ game engine and I'm always open to contributors who want to help grow the project. If you're interested in contributing, **reach out to me first** — let's talk before you start working on anything.

## Getting in Touch

Open an issue or contact me directly:

**Discord:** `br.eeze`
**GitHub:** [@3zymek](https://github.com/3zymek)

## Reporting Bugs

Open an issue with:
- Description of the bug
- Steps to reproduce
- Expected vs actual behavior
- Your OS and GPU

## Suggesting Features

Open an issue with a clear description of what you want and why it makes sense for the engine.

### Code Style

```
C  (Component)        - Component in ECS (Entity Component System)
E  (Event)            - Event in EBS (Event Bus System)
m  (member)           - Variable is a member of a class
s  (static)           - Variable is static
k  (const)            - Variable is constant (or constexpr)
t  (template)         - Template type/variable
c  (concept)          - C++ Concept

I use PascalCase for public functions and classes, snake_case for private methods and camelCase for variables.
```

## Pull Requests

Before opening a PR:
1. Open an issue or contact me to discuss the change
2. Make sure we're aligned on the approach
3. Follow the code style below

I want to stay involved in every decision — the architecture is evolving fast and consistency matters a lot to me.

## Project Structure

```
LumEngine/
├── Editor/                 # Editor application
│   ├── Include/
│   │   ├── Core/
│   │   └── Modules/
│   └── Src/
│       ├── Core/
│       └── Modules/
├── Engine/                 # Engine code
│   ├── Include/
│   │   ├── Core/
│   │   └── Modules/
│   │       ├── Ahi/        # Audio Hardware Interface
│   │       ├── Audio/      # Audio systems and resources
│   │       ├── Entity/     # Entity Component System (ECS)
│   │       ├── Event/      # Event Bus System (EBS)
│   │       ├── Platform/   # Window and input
│   │       ├── Rendering/  # Renderer and render resources
│   │       ├── Rhi/        # Rendering Hardware Interface
│   │       └── Scene/      # Scene management
│   └── Src/                # Engine implementation files
├── External/               # Third-party dependencies
└── InternalAssets/         # Engine and editor assets
    ├── Branding/
    ├── Fonts/
    ├── Models/
    ├── Shaders/
    └── Textures/
```