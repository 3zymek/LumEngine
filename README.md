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

LumEngine is a game engine built in C++20, C# and Python, focused on complete control over
its architecture. We don't use libraries like bgfx or EnTT, we build everything from scratch 
(but we do use cross-platfrom libraries for OS integration).

## Project features: 
- Custom RHI
- Custom Rendering system (Render graph and shader compiler based on SlangCompiler)
- Custom ECS (integrated with our <a href="https://github.com">LumenHeaderCompiler</a>)
- Scene module and components reflection system

> [!NOTE]
> This project currently DOES NOT have an editor and executable, but it's planned to release in February 2027.

<img width="1919" height="1052" alt="lumengine_june27" src="https://github.com/user-attachments/assets/28524e55-1351-4921-ba7a-1ea6dc3b2131" />

*LumEngine editor showcase — June 27, 2026*

**Status: Active Development** — Lumen ecosystem is taking shape, and development is currently focused on integrating its components into a cohesive engine.

## Contributing

I'm looking for contributors! If you're interested in game engine development and want to learn together, feel free to reach out.

**Discord:** `br.eeze`  
**Email:** `szymonpyrtek@gmail.com`

For more info see [CONTRIBUTING](CONTRIBUTING.md) file.

Any help is welcome — bug fixes, new features, or just feedback on the code.

## Building

### Requirements

- CMake 3.20+
- Python 3.x
- .NET SDK (for LHC header compiler)

```
git clone https://github.com/3zymek/LumEngine.git
cd LumEngine
python init.py
```


## Known Issues

This project started as a indie learning project from high school student, so be aware of architecture bugs and incomplete features.

## License

Apache 2.0 — see [LICENSE](LICENSE) file.

This is an independent project under active development. Contributions, feedback and suggestions are welcome.