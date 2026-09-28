# IHTA 3D Math

IHTA 3D Math is a wrapper library around [OpenGL Mathematics (GLM)](https://github.com/g-truc/glm) that implements an interface better suited for the IHTA requirements.

IHTA3DMath is header-only. Link the CMake target `IHTA::IHTA3DMath` to receive
its include directories and C++17 requirement; there is no compiled library.
GLM is supplied automatically when building from this source tree. Installed
consumers must provide GLM themselves, for example:

IHTA3DMath neither installs GLM nor adds it as an installed package dependency.
