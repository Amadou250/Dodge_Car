# KGlab_DodgeCars — OpenGL 3.3

## Controls
| Key | Action |
|-----|--------|
| A / ← | Move left |
| D / → | Move right |
| SPACE / ENTER | Start / Pause / Resume |
| R | Restart |
| ESC | Quit |

---

## Project structure (matches your existing KGlab project)

```
KGlab_DodgeCars/
├── main.cpp            <- Entry point, window, game loop
├── MyShaders.cpp/.h    <- Loads .vert/.frag from disk, uniform setters
├── Texture.cpp/.h      <- Procedural texture generator (uses stb_image.h)
├── ObjLoader.cpp/.h    <- .obj file parser with UV coords
├── GameLogic.cpp/.h    <- Game state: score, lives, collision, speed
├── Render.cpp/.h       <- All OpenGL draw calls
├── glad.c              <- OpenGL function loader
├── stb_image.h         <- Image loading library
│
├── shaders/
│   ├── object.vert     <- Vertex shader: positions + normals + UV
│   ├── object.frag     <- Fragment shader: Phong + texture + fog
│   ├── sky.vert        <- Sky background vertex
│   └── sky.frag        <- Sky gradient fragment
│
├── models/
│   ├── car.obj         <- 3D car model with UV coordinates
│   └── car.mtl         <- Material groups (body, roof, glass, wheel, headlight)
│
├── textures/           <- Put .png textures here if you add real images
│
├── GL/                 <- OpenGL headers (glad, GLFW, glm, KHR)
│   ├── glad/
│   ├── GLFW/
│   ├── glm/
│   └── KHR/
│
├── x64/                <- Put glfw3.lib here (from glfw.org)
│
├── KGlab_DodgeCars.sln     <- Open this in VS2022
└── KGlab_DodgeCars.vcxproj <- Already configured
```

---

## SETUP — 3 steps

### Step 1 — Get glfw3.lib
1. Go to **https://www.glfw.org/download.html**
2. Download **Windows pre-compiled binaries** → `glfw-3.4.bin.WIN64.zip`
3. Extract → go into `lib-vc2022/`
4. Copy **`glfw3.lib`** into the `x64/` folder of this project

### Step 2 — Open in VS2022
Double-click **`KGlab_DodgeCars.sln`**

### Step 3 — Set working directory + compile
1. Right-click **KGlab_DodgeCars** in Solution Explorer → **Properties**
2. **Configuration Properties → Debugging → Working Directory** → set to `$(ProjectDir)`
3. Click OK → press **Ctrl+F5**

---

## 50-point criteria

| Criterion | Implementation |
|-----------|---------------|
| OBJ model with UV mapping | `ObjLoader` loads `models/car.obj` at runtime |
| External shaders (.vert/.frag) | `MyShaders` reads `shaders/object.vert` + `object.frag` |
| Textures on OBJ via UV | Car body + wheel textures mapped through UV coords |
| Phong lighting | Full Phong in `object.frag` (ambient + diffuse + specular) |
| Alpha blending | Windshield glass with `GL_BLEND` |
| Procedural textures | Road, grass, sidewalk, car body, wheel — generated in `Texture.cpp` |
| Game logic | Score, 3 lives, collision, invincibility, game over in `GameLogic.cpp` |
| Keyboard control | Lane switching in `main.cpp` → `GameLogic::update()` |
| Animation | Road UV scroll, obstacle movement, tree recycling |
| Fog | Linear depth fog in `object.frag` |
| Sky shader | Gradient sky in `sky.frag` |
