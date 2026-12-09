<div align="center">

![lumengine logo](https://raw.githubusercontent.com/3zymek/LumEngine/main/LumEngine/InternalAssets/Branding/lumengine_medium2.png)

# LumEngine

Indie game engine project from scratch in C++.

![License](https://img.shields.io/badge/license-Apache%202.0-blue.svg)
![C++](https://img.shields.io/badge/C%2B%2B-20-blue.svg)
![Windows](https://img.shields.io/badge/platform-Windows-blue)
![macOS](https://img.shields.io/badge/platform-macOS-lightgrey)
![Status](https://img.shields.io/badge/status-active%20development-orange.svg)
[![wakatime](https://wakatime.com/badge/user/310bcf3b-245b-4e4b-ae84-e536cedafdb5/project/76570d0f-e7ce-4eef-9927-b645e54e42de.svg)](https://wakatime.com/badge/user/310bcf3b-245b-4e4b-ae84-e536cedafdb5/project/76570d0f-e7ce-4eef-9927-b645e54e42de)

</div>

## About

This is my personal project where i put my passion into low-level programming into practice.

<img width="1919" height="1052" alt="lumengine_june27" src="https://github.com/user-attachments/assets/28524e55-1351-4921-ba7a-1ea6dc3b2131" />

*LumEngine editor showcase — June 27, 2026*

**Status: Active Development** — Lumen ecosystem is taking shape, and development is currently focused on integrating its components into a cohesive engine.

## Contributing

I'm looking for contributors! If you're interested in game engine development and want to learn together, feel free to reach out.

**Discord:** `br.eeze`  
**Email:** `szymonpyrtek@gmail.com`

For more info see [CONTRIBUTING](CONTRIBUTING.md) file.

Any help is welcome — bug fixes, new features, or just feedback on the code.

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

### Prefixes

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

## Building

### Requirements

- CMake 3.20+
- Python 3.x
- .NET SDK (for LHC header compiler)

### Build Steps

```
1. Download and unpack the zip file
2. Run "init.py" in root directory - this will download external packages and generate the project
3. Open project in your text editor ("code ." for VSCode, .sln for MSVC)
```

## Known Issues

This is a learning project, so expect:
- Incomplete features
- Bugs and crashes
- Non-optimized code in places
- Missing error handling in some areas
- Documentation gaps

## Quality

The code quality varies as I learn. Older parts might not follow current best practices, but I try my best to refactor low-quality code.

Feel free to look around, but keep in mind this is an in-progress learning project!

## License

Apache 2.0 — see [LICENSE](LICENSE) file.

This is an educational project. Feel free to learn from it, but don't expect perfect AAA code.
