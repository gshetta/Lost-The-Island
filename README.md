# 

# <div align="center">

# 

# \# L O S T — THE ISLAND

# 

# \### Explore. Survive. Uncover the unknown.

# 

# An immersive 3D horror exploration experience inspired by the television series LOST.

# 

# !\[Main Menu](docs/screenshots/main-menu.webp)

# 

# !\[C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge\&logo=cplusplus)

# !\[OpenGL](https://img.shields.io/badge/OpenGL-4.3-5586A4?style=for-the-badge\&logo=opengl)

# !\[CMake](https://img.shields.io/badge/CMake-3.25+-064F8C?style=for-the-badge\&logo=cmake)

# !\[Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge)

# 

# \*\*Computer Graphics — DMET 502\*\*  

# \*\*German University in Cairo | Winter 2026\*\*

# 

# \[Watch Gameplay](https://drive.google.com/file/d/1egyaBMIepyXxIsuYicR7GO9pVwoBCUZ8/view?usp=sharing) · \[Features](#key-features) · \[Installation](#installation-and-build) · \[Development Team](#development-team)

# 

# </div>

# 

# \---

# 

# \## About the Project

# 

# LOST: The Island is an interactive 3D exploration and atmospheric horror game developed using modern OpenGL and C++.

# 

# Inspired by the mysterious world of LOST, the project recreates two contrasting environments: the Oceanic Flight 815 survivors' camp and the underground Swan Station.

# 

# The experience combines real-time rendering, interactive objects, environmental storytelling, animated sequences, lighting effects, spatial exploration and atmospheric audio.

# 

# The project demonstrates the integration of computer graphics concepts into a complete interactive application.

# 

# \## Gameplay Demonstration

# 

# <div align="center">

# 

# \[!\[Watch Gameplay](docs/screenshots/main-menu.webp)](https://drive.google.com/file/d/1egyaBMIepyXxIsuYicR7GO9pVwoBCUZ8/view?usp=sharing)

# 

# \*\*Click the image to watch the gameplay demonstration.\*\*

# 

# </div>

# 

# \## Explore the Environments

# 

# \### 01 — Oceanic Flight 815: Survivors' Camp

# 

# An outdoor environment featuring a tropical coastline, dense vegetation, survivors' shelters, camp supplies, wildlife and aircraft wreckage.

# 

# | Survivors' Camp | Aircraft Wreckage |

# |---|---|

# | !\[Beach](docs/screenshots/beach-overview.webp) | !\[Wreckage](docs/screenshots/plane-wreckage.webp) |

# 

# The environment combines textured terrain, imported 3D models, animated elements, configurable lighting and interactive objects.

# 

# \### 02 — The Swan Station

# 

# An underground facility featuring a computer room, living quarters, industrial equipment and mysterious interactive systems.

# 

# | Station Interior | Computer Interaction |

# |---|---|

# | !\[Swan Station](docs/screenshots/swan-station.webp) | !\[Computer](docs/screenshots/computer-interaction.webp) |

# 

# Players can explore the station, interact with equipment and enter the iconic numerical sequence through an interactive computer terminal.

# 

# \### 03 — Atmospheric Horror

# 

# !\[Horror Sequence](docs/screenshots/swan-horror.webp)

# 

# The horror system transforms the atmosphere through lighting changes, visual disturbances, environmental events, animated objects and audio effects.

# 

# \## Key Features

# 

# \- Two distinct explorable 3D environments.

# \- Interactive first-person navigation.

# \- Perspective and orthographic camera views.

# \- Real-time lighting and configurable flashlight.

# \- Textured 3D models and environmental geometry.

# \- Interactive objects and animated equipment.

# \- Computer terminal with keyboard input.

# \- Horror sequences and environmental effects.

# \- Collision detection and movement constraints.

# \- Environmental audio and sound effects.

# \- Custom main menu, settings and gameplay HUD.

# 

# \## Technical Implementation

# 

# | Component | Implementation |

# |---|---|

# | Programming Language | C++17 |

# | Graphics API | OpenGL 4.3 Core |

# | Shaders | GLSL |

# | Window and Input | GLFW |

# | OpenGL Function Loading | GLAD |

# | Mathematical Operations | GLM |

# | 3D Model Importing | Assimp |

# | Texture Loading | stb\_image |

# | Audio | miniaudio |

# | JSON Processing | nlohmann/json |

# | Build System | CMake |

# | Target Platform | Windows x64 |

# 

# \### Computer Graphics Concepts

# 

# The project applies multiple graphics programming concepts, including:

# 

# \- Model, view and projection transformations.

# \- Perspective and orthographic projections.

# \- Texture mapping and material properties.

# \- Real-time lighting and shading.

# \- Camera positioning and orientation.

# \- 3D model importing and mesh rendering.

# \- Object transformations and animation.

# \- Particle effects and atmospheric rendering.

# \- Collision detection.

# \- Scene-specific rendering and interaction logic.

# 

# \## Project Architecture

# 

# The source code is organized into three main modules, separating shared application systems from environment-specific implementations.

# 

# ```text

# LOST\_The\_Island/

# |

# |-- src/

# |   |-- 01\_Core/

# |   |   |-- Application initialization

# |   |   |-- Camera and input systems

# |   |   |-- Rendering and lighting

# |   |   |-- Model importing

# |   |   |-- Audio and menus

# |   |   `-- Collision and UI

# |   |

# |   |-- 02\_Beach/

# |   |   |-- Beach environment

# |   |   |-- Camp and vegetation

# |   |   |-- Wildlife and wreckage

# |   |   `-- Interactions and horror events

# |   |

# |   `-- 03\_Swan/

# |       |-- Station environment

# |       |-- Interactive equipment

# |       |-- Animations and particles

# |       `-- Horror and audio systems

# |

# |-- assets/

# |-- external/

# |   `-- licenses/

# |-- docs/

# |   `-- screenshots/

# |-- scene.vert

# |-- scene.frag

# |-- CMakeLists.txt

# `-- README.md

# ```

# 

# \## Controls

# 

# | Key | Action |

# |---|---|

# | W / A / S / D | Move |

# | Arrow Keys | Look around |

# | E | Interact with objects |

# | V | Change camera mode |

# | F | Toggle flashlight |

# | G | Adjust flashlight beam |

# | L | Adjust environment lighting |

# | P | Adjust fire or alarm lighting |

# | H | Trigger horror mode |

# | Tab | Switch between environments |

# | 1 | Top view |

# | 2 | Front view |

# | 3 | Side view |

# | 4 | Perspective view |

# | Esc | Exit gameplay |

# 

# Additional context-sensitive controls are displayed through the in-game HUD.

# 

# \## Installation and Build

# 

# \### Requirements

# 

# \- Windows x64

# \- Visual Studio 2022 with Desktop Development with C++

# \- CMake 3.25 or newer

# \- Graphics hardware and drivers supporting OpenGL 4.3

# 

# The required third-party libraries are bundled within the repository. The build configuration uses repository-relative paths instead of machine-specific dependency directories.

# 

# \### Clone the Repository

# 

# ```bash

# git clone https://github.com/gshetta/Lost-The-Island.git

# cd Lost-The-Island

# ```

# 

# \### Configure

# 

# ```powershell

# cmake -S . -B build-final -G "Visual Studio 17 2022" -A x64

# ```

# 

# \### Build

# 

# ```powershell

# cmake --build build-final --config Debug --target LostIsland

# ```

# 

# \### Run

# 

# From the repository root:

# 

# ```powershell

# .\\build-final\\Debug\\LostIsland.exe

# ```

# 

# The project has been successfully compiled and gameplay-tested from a clean local checkout of the committed repository.

# 

# \## Development Team

# 

# Developed as part of the Computer Graphics course at the German University in Cairo.

# 

# | Team Member | Role |

# |---|---|

# | \*\*Ghidaa Ahmed Fouad\*\* | \*\*Primary Developer\*\* |

# | Aly Zaqzouq | Project Team Member |

# | Zeiad Aboshady | Project Team Member |

# 

# \### Primary Developer Contributions

# 

# Ghidaa Ahmed Fouad led the end-to-end technical implementation of the project, including:

# 

# \- Application architecture and source code organization.

# \- OpenGL rendering and shader integration.

# \- Environment development and 3D asset integration.

# \- Camera, movement and collision systems.

# \- Interactive gameplay mechanics.

# \- Lighting, animation and horror effects.

# \- Audio integration and user interface development.

# \- Build configuration and project integration.

# \- Testing, debugging and technical documentation.

# 

# \## Credits and Acknowledgments

# 

# \- German University in Cairo — Computer Graphics course.

# \- The developers and maintainers of the third-party libraries used in this project.

# \- The original creators of LOST, which inspired the game's environments and atmosphere.

# \- Third-party asset creators, as documented in the asset credit files.

# 

# Third-party software notices are available in \[external/licenses](external/licenses/).

# 

# Asset-specific acknowledgments are available in the \[assets](assets/) directory.

# 

# \## Disclaimer

# 

# This is an unofficial, non-commercial academic fan project created for educational purposes. It is not affiliated with or endorsed by the creators or rights holders of LOST.

# 

# Third-party assets, trademarks and media remain the property of their respective rights holders. Their inclusion does not grant redistribution rights.

# 

# \---

# 

# <div align="center">

# 

# \*\*L O S T — T H E I S L A N D\*\*

# 

# 4 · 8 · 15 · 16 · 23 · 42

# 

# Developed at the German University in Cairo — 2026

# 

# </div>



