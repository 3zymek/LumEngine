<div align="center">

<div align="center">
  
  <img src="https://raw.githubusercontent.com/3zymek/LumEngine/main/LumEngine/InternalAssets/Branding/lumengine_medium2.png" alt="LumEngine Logo"/>

  <h3>
    <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=500&size=18&pause=3000&color=E8DFA6&center=true&vCenter=true&width=700&height=40&lines=Indie+game+engine+built+from+scratch." alt="Indie game engine built from scratch."/>
  </h3>


</div>

<br/>

![License](https://img.shields.io/badge/License-MIT-E8DFA6?style=flat-square&labelColor=242424)
![C++](https://img.shields.io/badge/C%2B%2B-20-E8DFA6?style=flat-square&logo=cplusplus&logoColor=E8DFA6&labelColor=242424)
![Platforms](https://img.shields.io/badge/Platforms-Windows%20%7C%20macOS-E8DFA6?style=flat-square&labelColor=242424)
![Renderer](https://img.shields.io/badge/Renderer-Vulkan-E8DFA6?style=flat-square&logo=vulkan&logoColor=E8DFA6&labelColor=242424)
![Editor](https://img.shields.io/badge/Editor-Qt-E8DFA6?style=flat-square&logo=qt&logoColor=E8DFA6&labelColor=242424)
![Status](https://img.shields.io/badge/Status-Active%20Development-E8DFA6?style=flat-square&labelColor=242424)

[![WakaTime](https://wakatime.com/badge/user/310bcf3b-245b-4e4b-ae84-e536cedafdb5/project/76570d0f-e7ce-4eef-9927-b645e54e42de.svg?style=flat-square)](https://wakatime.com)

</div>

<div align="center">

<a href="#about"><b>About</b></a> &nbsp;•&nbsp;
<a href="#features"><b>Core Features</b></a> &nbsp;•&nbsp;
<a href="#ecosystem"><b>Architecture &amp; Ecosystem</b></a> &nbsp;•&nbsp;
<a href="#gallery"><b>Gallery</b></a> &nbsp;•&nbsp;
<a href="#status"><b>Development Status</b></a> &nbsp;•&nbsp;
<a href="#contributing"><b>Contributing</b></a> &nbsp;•&nbsp;
<a href="#building"><b>Building</b></a> &nbsp;•&nbsp;
<a href="#license"><b>License</b></a>

</div>

<a id="about"></a>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:E8DFA6,50:DCBA86,100:D99B66&height=4" width="100%" alt=""/>
<img src="docs/readme/about.svg" width="100%" alt="About"/>

**LumEngine** is an independent game engine built from scratch, written primarily in C++20 with supporting tools in C# and Python.

The project is driven by three principles: **architectural control**, **modularity** and a **deep understanding** of the systems that power a game engine.

Instead of building on top of large, pre-made engine frameworks, LumEngine implements its own core systems, including rendering infrastructure, entity management and reflection. Cross-platform libraries are used where they make sense, mainly for operating system integration and platform-specific functionality.

<div align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-242424?style=for-the-badge&logo=cplusplus&logoColor=E8DFA6" alt="C++"/>
  <img src="https://img.shields.io/badge/C%23-242424?style=for-the-badge&logo=dotnet&logoColor=E8DFA6" alt="C#"/>
  <img src="https://img.shields.io/badge/Python-242424?style=for-the-badge&logo=python&logoColor=E8DFA6" alt="Python"/>
  <img src="https://img.shields.io/badge/Vulkan-242424?style=for-the-badge&logo=vulkan&logoColor=E8DFA6" alt="Vulkan"/>
  <img src="https://img.shields.io/badge/Qt-242424?style=for-the-badge&logo=qt&logoColor=E8DFA6" alt="Qt"/>
  <img src="https://img.shields.io/badge/CMake-242424?style=for-the-badge&logo=cmake&logoColor=E8DFA6" alt="CMake"/>
</div>

<a id="features"></a>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:E8DFA6,50:DCBA86,100:D99B66&height=4" width="100%" alt=""/>
<img src="docs/readme/features.svg" width="100%" alt="Core Features"/>

| Feature | Description |
|:---|:---|
| <img src="https://api.iconify.design/lucide/cpu.svg?color=%239E8850&width=18" alt="" valign="middle"/>&nbsp;&nbsp;**Custom RHI** | Hardware-agnostic rendering interface with a Vulkan backend. |
| <img src="https://api.iconify.design/lucide/layers.svg?color=%239E8850&width=18" alt="" valign="middle"/>&nbsp;&nbsp;**Rendering System** | Custom rendering architecture built around a render graph and modern rendering techniques. |
| <img src="https://api.iconify.design/lucide/sparkles.svg?color=%239E8850&width=18" alt="" valign="middle"/>&nbsp;&nbsp;**Shader Compilation** | Slang-based shader pipeline capable of targeting multiple graphics backends. |
| <img src="https://api.iconify.design/lucide/boxes.svg?color=%239E8850&width=18" alt="" valign="middle"/>&nbsp;&nbsp;**Custom ECS** | Entity and component management, tightly integrated with reflection and code generation. |
| <img src="https://api.iconify.design/lucide/scan-search.svg?color=%239E8850&width=18" alt="" valign="middle"/>&nbsp;&nbsp;**Reflection System** | In-house metadata infrastructure for engine types and components. |
| <img src="https://api.iconify.design/lucide/globe.svg?color=%239E8850&width=18" alt="" valign="middle"/>&nbsp;&nbsp;**Scene System** | Scene management, entity organization and component integration. |
| <img src="https://api.iconify.design/lucide/layout-panel-left.svg?color=%239E8850&width=18" alt="" valign="middle"/>&nbsp;&nbsp;**Editor** | Qt-based editor, currently in development. |

<a id="ecosystem"></a>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:E8DFA6,50:DCBA86,100:D99B66&height=4" width="100%" alt=""/>
<img src="docs/readme/ecosystem.svg" width="100%" alt="Architecture &amp; Ecosystem"/>

**LumEngine** is designed as an ecosystem of interconnected systems and tools. Each tool remains independent, while working seamlessly as part of a larger development environment.

| Project | Description |
|:---|:---|
| <img src="https://api.iconify.design/lucide/gamepad-2.svg?color=%239E8850&width=18" alt="" valign="middle"/>&nbsp;&nbsp;**LumEngine** | The core game engine and its runtime systems. |
| <img src="https://api.iconify.design/lucide/file-code-2.svg?color=%239E8850&width=18" alt="" valign="middle"/>&nbsp;&nbsp;**DemiurGen** | A standalone code generation tool supporting the engine's development workflow. |

<a id="gallery"></a>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:E8DFA6,50:DCBA86,100:D99B66&height=4" width="100%" alt=""/>
<img src="docs/readme/gallery.svg" width="100%" alt="Gallery"/>

<div align="left">

<img width="100%" alt="LumEngine Editor Showcase" src="https://github.com/user-attachments/assets/28524e55-1351-4921-ba7a-1ea6dc3b2131"/>

<sub><strong>LumEngine Editor</strong> &nbsp;·&nbsp; June 27, 2026</sub>

</div>

<a id="status"></a>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:E8DFA6,50:DCBA86,100:D99B66&height=4" width="100%" alt=""/>
<img src="docs/readme/status.svg" width="100%" alt="Development Status"/>

**LumEngine** is under active development. Current work focuses on unifying the engine's individual systems into a cohesive architecture and preparing the first public release.

> [!NOTE]
> The editor and executable are not yet publicly available. The initial release is targeted for **February 2027**.
> Features, APIs and internal architecture may change as development progresses.

<a id="contributing"></a>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:E8DFA6,50:DCBA86,100:D99B66&height=4" width="100%" alt=""/>
<img src="docs/readme/contributing.svg" width="100%" alt="Contributing"/>

Contributions of every kind are welcome: bug fixes, new features, documentation and general feedback.

Before contributing, please read [CONTRIBUTING.md](CONTRIBUTING.md). If you're passionate about game engine development and want to get involved, feel free to reach out:

- **Discord:** `br.eeze`
- **Email:** `szymonpyrtek@gmail.com`

<a id="building"></a>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:E8DFA6,50:DCBA86,100:D99B66&height=4" width="100%" alt=""/>
<img src="docs/readme/building.svg" width="100%" alt="Building"/>

### <img src="https://api.iconify.design/lucide/package.svg?color=%239E8850&amp;width=20" alt="" valign="middle"/> Requirements

- CMake 3.20+
- Python 3.x
- .NET SDK (required by the LHC header compiler)
- Vulkan SDK

### <img src="https://api.iconify.design/lucide/rocket.svg?color=%239E8850&amp;width=20" alt="" valign="middle"/> Getting Started

1. Clone the repository

   ```bash
   git clone https://github.com/3zymek/LumEngine.git
   cd LumEngine
   ```

2. Initialize the project

   ```bash
   python init.py
   ```

Detailed build instructions and platform-specific requirements will be documented as the first public release approaches.

<a id="license"></a>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:E8DFA6,50:DCBA86,100:D99B66&height=4" width="100%" alt=""/>
<img src="docs/readme/license.svg" width="100%" alt="License"/>

<div align="center">

**LumEngine** is distributed under the **MIT License**.

See the [LICENSE](LICENSE) file for the full license text.

</div>
