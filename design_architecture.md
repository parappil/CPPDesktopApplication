## Comprehensive Technical Architecture Document: Basic 3D Object Viewer for macOS

### 1. Introduction

This document outlines the technical architecture for a C++ desktop application designed to run on macOS, displaying basic 3D objects. The application will pre-load these objects, allowing users to view and interact with them. The goal is to create a maintainable, scalable, and high-performance system using modern C++ practices.

### 2. System Architecture Overview

The application will follow a modular architecture, separating concerns into distinct components: User Interface, Scene Management, Graphics Rendering, Object Data Management, and Input Handling. This design promotes reusability, testability, and easier maintenance.

*   **Application Core:** Manages the overall application lifecycle, initializes components, and orchestrates the main event and rendering loops.
*   **User Interface (UI):** Provides the macOS-native windowing, user controls (e.g., buttons, sliders), and hosts the 3D rendering viewport. It will capture raw input events.
*   **Input Handling:** Translates raw UI input events (mouse clicks, keyboard presses, mouse movements) into meaningful actions for the 3D scene (e.g., camera rotation, object selection).
*   **Scene Management:** Maintains the hierarchical representation of the 3D world, including objects, lights, and the camera. It updates object transformations and manages the scene graph.
*   **Object Data Management:** Responsible for loading, parsing, and providing the geometric (vertices, indices, normals) and material data for the preloaded 3D objects.
*   **Graphics Rendering:** Interacts directly with the graphics API to draw the 3D scene to the screen. It manages GPU resources (shaders, buffers, textures) and executes rendering commands based on the scene data.

**High-Level Diagram:**

```
+-------------------+      +-----------------------+
|   Application     |      |   User Interface      |
|      Core         | <---->|    (Qt Widgets)       |
+-------------------+      |  +------------------+ |
          ^                  |  | 3D Viewport      | |
          |                  |  |(QOpenGLWidget)   | |
          |                  |  +------------------+ |
          v                  +-----------^----------+
+-------------------+                  | Raw Input
| Input Handling    |                  v
| (Camera/Object    |            +-------------+
|    Control)       |<-----------| Event Loop  |
+-------------------+            +-------------+
          ^                          ^
          | Actions                  | Render Call
          v                          |
+-------------------+      +-----------------------+
| Scene Management  | <---->| Graphics Rendering    |
| (Scene Graph,     |      |    (OpenGL, GLSL)     |
|  Objects, Camera) |      | +-------------------+ |
+---------^---------+      | | GPU Resources     | |
          | Data             | | (VBOs, VAOs,      | |
          v                  | | Shaders, Textures)| |
+-------------------+      | +-------------------+ |
| Object Data       |      +-----------------------+
|  Management       |
| (Preloaded Models,|
|  Geometry,         |
|  Materials)       |
+-------------------+
```

### 3. Technology Stack Recommendations

*   **Programming Language:** C++17 (or newer)
    *   **Rationale:** As per requirement, offers performance, low-level control, and access to system APIs.
*   **Operating System:** macOS
    *   **Rationale:** As per requirement.
*   **Build System:** CMake (version 3.10+)
    *   **Rationale:** Industry standard for C++ projects, highly flexible, cross-platform, and simplifies project configuration and dependency management.
*   **UI Framework:** Qt 6.x
    *   **Rationale:** A robust, mature, and widely-used C++ framework for desktop applications. It provides excellent integration with OpenGL (via `QOpenGLWidget`), offers a native macOS look and feel (via style sheets or native rendering where applicable), and simplifies UI development significantly compared to raw Cocoa/Objective-C for a pure C++ codebase.
*   **Graphics API:** OpenGL 3.3 Core Profile
    *   **Rationale:** While Metal is Apple's modern API, OpenGL is well-established, has extensive learning resources, and is suitable for "basic 3D objects." Qt's `QOpenGLWidget` seamlessly integrates with OpenGL contexts. Using a core profile ensures modern rendering techniques and avoids deprecated functionality.
    *   **Alternative:** Metal. Offers potentially better performance and future-proofing on macOS, but has a steeper learning curve and requires more macOS-specific (Objective-C/Swift bridging or direct Metal C++ API) code which adds complexity for a C++-focused team. For *basic* objects, OpenGL is simpler.
*   **3D Math Library:** GLM (OpenGL Mathematics)
    *   **Rationale:** A header-only C++ library designed for OpenGL applications, providing vector, matrix, and quaternion operations. It is widely used, efficient, and familiar to graphics developers.
*   **Asset Loading/Generation:**
    *   **For Basic Primitives (Cube, Sphere, Plane):** Programmatic generation directly within C++. This avoids external dependencies for very simple shapes.
    *   **For Slightly More Complex Preloaded Objects:** A simple custom text-based format (e.g., `.obj`-like format) parsed by a custom loader. This keeps dependencies minimal.
    *   **Rationale:** "Preloaded" and "basic 3D objects" suggest we don't need a heavy asset pipeline (e.g., Assimp). Generating or using a simple format reduces complexity.

### 4. Component Breakdown and Responsibilities

#### 4.1. Application Core

*   **Responsibilities:**
    *   Application entry point (`main`).
    *   Initialize Qt application (`QApplication`).
    *   Create and show the main window.
    *   Manage the main event loop.
    *   Orchestrate shutdown.
*   **Key Classes:** `main.cpp`, `MainWindow` (Qt).

#### 4.2. User Interface (UI) Component

*   **Responsibilities:**
    *   Create and manage the main application window (`MainWindow`).
    *   Host the 3D rendering area (`OpenGLView` inheriting `QOpenGLWidget`).
    *   Display any control widgets (e.g., for camera speed, object properties, debug info).
    *   Capture raw mouse and keyboard events from the `OpenGLView` and emit signals for input handling.
*   **Key Classes:**
    *   `MainWindow`: Main application window, holds `OpenGLView` and other widgets.
    *   `OpenGLView`: Custom `QOpenGLWidget` subclass for 3D rendering. Overrides `initializeGL()`, `resizeGL()`, `paintGL()`. Emits mouse/keyboard events.

#### 4.3. Input Handling Component

*   **Responsibilities:**
    *   Receive raw input events (mouse moves, clicks, key presses) from `OpenGLView`.
    *   Interpret these raw events into high-level actions (e.g., "rotate camera around X axis", "pan camera", "zoom in/out").
    *   Update the `Camera` object within `SceneManager` based on interpreted actions.
    *   Potentially select objects in the future (though not strictly required for "display basic 3D objects").
*   **Key Classes:**
    *   `InputController`: Connects to `OpenGLView`'s signals, processes events, and calls methods on `SceneManager` or `Camera`.
    *   `Camera`: Manages camera position, orientation, and projection.

#### 4.4. Scene Management Component

*   **Responsibilities:**
    *   Maintain the scene graph: a collection of `Object3D` instances, a `Camera` instance, and optionally `Light` sources.
    *   Provide methods to add, remove, and retrieve objects from the scene.
    *   Update object transformation matrices (model matrices) based on properties.
    *   Manage the active `Camera` and its view/projection matrices.
*   **Key Classes:**
    *   `Scene`: Contains a list of `Object3D`s, a `Camera` object, and potentially `Light` objects.
    *   `Object3D`: Represents an instance of a 3D object in the scene. Holds a reference to a `Mesh`, `Material`, and its own model matrix (position, rotation, scale).
    *   `Camera`: Manages camera attributes (position, target, up vector, field of view, aspect ratio, near/far planes) and computes view and projection matrices.
    *   `Light`: (Optional for basic display, but good practice) Represents a light source with type, position/direction, and color properties.

#### 4.5. Object Data Management Component

*   **Responsibilities:**
    *   Load geometric data (vertices, normals, texture coordinates, indices) for preloaded objects.
    *   Load material properties (colors, shininess, texture paths).
    *   Provide `Mesh` and `Material` data structures to the `SceneManager`.
    *   Generate primitive shapes programmatically (e.g., cube, sphere, plane).
    *   If external files are used: parse custom `.geom` or `.mat` files.
*   **Key Classes:**
    *   `AssetLoader`: Static utility class or singleton to load/generate `Mesh` and `Material` data.
    *   `Mesh`: Stores vertex data (VBO), index data (EBO), and a Vertex Array Object (VAO) ID.
    *   `Material`: Stores material properties (ambient, diffuse, specular colors, shininess, texture IDs).

#### 4.6. Graphics Rendering Component

*   **Responsibilities:**
    *   Initialize OpenGL context (`initializeGL()` in `OpenGLView`).
    *   Manage shaders (compilation, linking, uniform setting).
    *   Manage GPU buffers (VBOs, VAOs, EBOs) and textures.
    *   Implement the rendering loop (`paintGL()` in `OpenGLView`).
    *   Receive scene data from `SceneManager` and issue drawing commands.
    *   Handle viewport resizing (`resizeGL()`).
*   **Key Classes:**
    *   `OpenGLView`: (Shared with UI) The primary interface for OpenGL.
    *   `Shader`: Encapsulates vertex, fragment (and potentially geometry) shaders. Provides methods for compilation, linking, and setting uniforms.
    *   `Texture`: Encapsulates OpenGL texture objects, handling loading (e.g., `QImage` for image data) and binding.
    *   `Renderer`: (Optional) A dedicated class that takes a `Scene` and renders it. Could be integrated directly into `OpenGLView`.

### 5. Database Design

*   **Decision:** A dedicated database is **not required** for this application's current scope ("basic 3D objects" and "preloaded").
*   **Alternative:** Object data will be managed through:
    *   **Programmatic Generation:** For simple primitives like cubes, spheres, and planes, geometry will be generated directly in C++ code within the `AssetLoader`.
    *   **File-based Storage (Optional for slightly more complex preloaded objects):** For objects that are too complex to hardcode but still 'preloaded', a simple, custom, human-readable text file format can be used (e.g., `.geom` for geometry, `.mat` for materials). This keeps the footprint small and avoids external dependencies or runtime database overhead.
        *   **Example `.geom` format:**
            ```
            # Vertices (x y z)
            v 1.0 1.0 0.0
            v -1.0 1.0 0.0
            ...
            # Normals (nx ny nz)
            vn 0.0 0.0 1.0
            ...
            # Faces (v/vn/vt v/vn/vt v/vn/vt) - similar to OBJ
            f 1/1 2/1 3/1
            ```
        *   **Example `.mat` format:**
            ```
            material_name BasicRed
            Kd 0.8 0.0 0.0  # Diffuse color
            Ks 0.9 0.9 0.9  # Specular color
            Ns 32.0         # Shininess
            map_Kd texture.png # Diffuse texture path (optional)
            ```

### 6. API Specifications (Internal)

#### 6.1. `OpenGLView` (UI <-> Input, UI <-> Renderer)

*   **Signals (to `InputController`):**
    *   `mouseMoved(QMouseEvent* event)`
    *   `mousePressed(QMouseEvent* event)`
    *   `mouseReleased(QMouseEvent* event)`
    *   `keyPress(QKeyEvent* event)`
    *   `keyRelease(QKeyEvent* event)`
*   **Public Methods (called by `MainWindow` or `InputController`):**
    *   `setScene(Scene* scene)`: Sets the scene to be rendered.
    *   `setRenderer(Renderer* renderer)`: Sets the renderer to use.
    *   `update()`: Triggers a repaint.

#### 6.2. `InputController` (Input -> Scene)

*   **Public Methods (called by `OpenGLView` signals):**
    *   `handleMouseMove(QMouseEvent* event)`
    *   `handleMousePress(QMouseEvent* event)`
    *   `handleKeyRelease(QKeyEvent* event)`
    *   `setCamera(Camera* camera)`: Injects the camera to control.

#### 6.3. `SceneManager` (`Scene` class) (Object Data -> Scene, Scene -> Renderer)

*   **Public Methods:**
    *   `addObject(std::unique_ptr<Object3D> obj)`: Adds an object to the scene.
    *   `removeObject(const std::string& name)`: Removes an object by name.
    *   `getCamera() -> Camera*`: Returns a pointer to the scene's camera.
    *   `getObjects() -> const std::vector<std::unique_ptr<Object3D>>&`: Returns all objects for rendering.
    *   `update(float deltaTime)`: Updates scene logic (e.g., animations, though not required initially).

#### 6.4. `AssetLoader` (Object Data -> Scene)

*   **Static Public Methods:**
    *   `loadMesh(const std::string& filePath) -> std::unique_ptr<Mesh>`
    *   `loadMaterial(const std::string& filePath) -> std::unique_ptr<Material>`
    *   `createCubeMesh() -> std::unique_ptr<Mesh>`
    *   `createSphereMesh(int segments, int rings) -> std::unique_ptr<Mesh>`
    *   `createDefaultMaterial() -> std::unique_ptr<Material>`
    *   `getTexture(const std::string& path) -> GLuint`: Loads and caches texture.

#### 6.5. `Renderer` (Graphics -> Scene)

*   **Public Methods:**
    *   `initialize()`: Performs initial OpenGL setup (shader compilation, etc.).
    *   `render(const Scene* scene)`: Renders the entire scene.
    *   `setViewport(int x, int y, int width, int height)`: Sets the OpenGL viewport.

### 7. Security Considerations

Even for a standalone desktop application, basic security principles should be applied:

*   **Input Validation:**
    *   Any user-controlled input (e.g., configuration file paths, future scene loading paths) must be strictly validated to prevent path traversal attacks or injection of malicious data that could lead to crashes or unexpected behavior.
    *   For the current scope, where objects are preloaded, this is less critical but future extensibility needs to consider it.
*   **Data Integrity:**
    *   Ensure the preloaded 3D object data (whether hardcoded or file-based) is not easily modifiable by end-users in an unintended way. For file-based assets, consider using checksums (MD5/SHA256) at build time, though for a simple viewer, this might be overkill.
    *   Protect against malformed data: Robust parsing logic for custom file formats is essential to prevent crashes from invalid asset files.
*   **Memory Safety:**
    *   C++ requires careful memory management. Utilize modern C++ features like smart pointers (`std::unique_ptr`, `std::shared_ptr`) to manage dynamically allocated memory and prevent memory leaks and dangling pointers.
    *   Adhere to RAII (Resource Acquisition Is Initialization) for managing OpenGL resources (VAOs, VBOs, Shaders, Textures) to ensure they are properly cleaned up.
*   **Least Privilege:**
    *   The application should only require the minimum necessary permissions on the user's system. It should not attempt to access restricted directories or system resources beyond its scope.
*   **Dependency Security:**
    *   Keep Qt, GLM, and the C++ compiler up-to-date to benefit from security patches and bug fixes.
*   **Shader Security:**
    *   Ensure that shader code loaded from files (if any) is validated or only loaded from trusted sources to prevent malicious shader injections (less of a concern for precompiled internal shaders).

### 8. Detailed Technical Specifications

#### 8.1. Project Structure

```
basic_3d_viewer/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── app/
│   │   ├── ApplicationCore.h
│   │   └── ApplicationCore.cpp
│   ├── ui/
│   │   ├── MainWindow.h
│   │   ├── MainWindow.cpp
│   │   ├── OpenGLView.h
│   │   └── OpenGLView.cpp
│   ├── input/
│   │   ├── InputController.h
│   │   └── InputController.cpp
│   ├── scene/
│   │   ├── Camera.h
│   │   ├── Camera.cpp
│   │   ├── Object3D.h
│   │   ├── Object3D.cpp
│   │   ├── Scene.h
│   │   └── Scene.cpp
│   ├── assets/
│   │   ├── AssetLoader.h
│   │   ├── AssetLoader.cpp
│   │   ├── Mesh.h
│   │   ├── Mesh.cpp
│   │   ├── Material.h
│   │   ├── Material.cpp
│   │   └── Texture.h
│   │   └── Texture.cpp
│   ├── graphics/
│   │   ├── Renderer.h
│   │   ├── Renderer.cpp
│   │   ├── Shader.h
│   │   ├── Shader.cpp
│   │   └── gl_utils.h  // Helper functions for OpenGL error checking
│   └── common/
│       ├── gl_headers.h // Common OpenGL includes
│       └── glm_includes.h // Common GLM includes
├── shaders/
│   ├── basic.vert
│   └── basic.frag
├── assets/  // Directory for preloaded object files and textures (if using external files)
│   ├── models/
│   │   ├── cube.geom
│   │   └── sphere.geom
│   └── textures/
│       └── default_diffuse.png
└── build/  // CMake build output directory
```

#### 8.2. Core Data Structures

*   **`Vertex`:**
    ```cpp
    struct Vertex {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 texCoords; // Optional, but good practice
    };
    ```
*   **`Mesh`:**
    ```cpp
    class Mesh {
    public:
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        GLuint VAO, VBO, EBO; // OpenGL IDs

        Mesh(std::vector<Vertex> verts, std::vector<unsigned int> idx);
        void setupMesh(); // Initializes VAO, VBO, EBO
        void draw(); // Binds VAO and calls glDrawElements
        // ... destructor for cleanup
    };
    ```
*   **`Material`:**
    ```cpp
    class Material {
    public:
        glm::vec3 ambient;
        glm::vec3 diffuse;
        glm::vec3 specular;
        float shininess;
        // Optional: GLuint diffuseTextureID, GLuint specularTextureID;
        // Optional: std::string diffuseTexturePath; // for AssetLoader
    };
    ```
*   **`Object3D`:**
    ```cpp
    class Object3D {
    public:
        std::string name;
        std::shared_ptr<Mesh> mesh;
        std::shared_ptr<Material> material;
        glm::mat4 modelMatrix;

        Object3D(const std::string& name, std::shared_ptr<Mesh> m, std::shared_ptr<Material> mat);
        void setPosition(const glm::vec3& pos);
        void setRotation(const glm::vec3& axis, float angle); // Angle in degrees
        void setScale(const glm::vec3& scale);
        // ... get methods for position, rotation, scale
        glm::mat4 getModelMatrix() const { return modelMatrix; }
    private:
        void updateModelMatrix();
        glm::vec3 position, scale;
        glm::quat rotation; // Using quaternions for rotations
    };
    ```
*   **`Camera`:**
    ```cpp
    class Camera {
    public:
        enum class Movement { FORWARD, BACKWARD, LEFT, RIGHT, UP, DOWN };
        glm::vec3 position;
        glm::vec3 front;
        glm::vec3 up;
        glm::vec3 right;
        glm::vec3 worldUp;

        float yaw; // Y-axis rotation
        float pitch; // X-axis rotation

        float fov; // Field of View (perspective)
        float aspectRatio;
        float nearPlane, farPlane;

        Camera(glm::vec3 pos = glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = -90.0f, float pitch = 0.0f);

        glm::mat4 getViewMatrix() const;
        glm::mat4 getProjectionMatrix() const;

        void processKeyboard(Movement direction, float deltaTime);
        void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
        void processMouseScroll(float yoffset); // For FOV or zoom

    private:
        void updateCameraVectors();
    };
    ```
*   **`Shader`:**
    ```cpp
    class Shader {
    public:
        GLuint ID; // Shader program ID
        Shader(const char* vertexPath, const char* fragmentPath);
        void use();
        void setBool(const std::string &name, bool value) const;
        void setInt(const std::string &name, int value) const;
        void setFloat(const std::string &name, float value) const;
        void setVec3(const std::string &name, const glm::vec3 &value) const;
        void setMat4(const std::string &name, const glm::mat4 &mat) const;
    private:
        void checkCompileErrors(GLuint shader, std::string type);
    };
    ```

#### 8.3. Workflows

**8.3.1. Application Startup Workflow:**

1.  `main()`: Creates `QApplication` instance.
2.  `MainWindow` is instantiated.
3.  `MainWindow` creates `OpenGLView` (which inherently initializes OpenGL context via Qt).
4.  `OpenGLView::initializeGL()`:
    *   Sets up OpenGL capabilities (`glEnable(GL_DEPTH_TEST)`, etc.).
    *   Creates and compiles `Shader` objects (e.g., `basic.vert`, `basic.frag`).
    *   Instantiates `Renderer`.
5.  `AssetLoader` is used to:
    *   Generate `Mesh` for basic primitives (cube, sphere).
    *   Create `Material` instances (e.g., default red, blue).
    *   Load textures if any.
6.  `Scene` is instantiated.
7.  `Object3D` instances are created using loaded `Mesh` and `Material` data, then added to the `Scene`.
8.  `Camera` is initialized and owned by the `Scene`.
9.  `InputController` is instantiated and connected to `OpenGLView`'s input signals and given access to the `Scene`'s `Camera`.
10. `MainWindow` shows itself.
11. `QApplication::exec()` enters the main event loop.

**8.3.2. Render Loop Workflow (within `OpenGLView::paintGL()`):**

1.  `glClearColor(R, G, B, A)`: Set background color.
2.  `glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)`: Clear color and depth buffers.
3.  **Update Camera:**
    *   `InputController` continuously updates the `Camera` state based on accumulated user input from previous frames.
    *   Get `viewMatrix` and `projectionMatrix` from `Camera`.
4.  **Render Objects:**
    *   Activate the appropriate `Shader` (`shader.use()`).
    *   Pass `projection` and `view` matrices as uniforms to the shader.
    *   Pass any global `Light` uniforms (position, color).
    *   Iterate through each `Object3D` in the `Scene`:
        *   Pass `object->getModelMatrix()` as `model` uniform to the shader.
        *   Pass `object->material` properties as uniforms to the shader.
        *   Bind `object->material` textures (if any).
        *   Call `object->mesh->draw()`.
5.  `OpenGLView::update()` (or similar) is called after `paintGL()` returns, triggering a swap of buffers by Qt, displaying the rendered frame.
6.  `QOpenGLTimerEvent` (or `QTimer` connected to `update()`) can be used to trigger continuous rendering.

**8.3.3. Object Loading (Preloaded) Workflow:**

1.  During application startup (`AssetLoader`):
2.  **For Programmatic Primitives (e.g., Cube):**
    *   Define `Vertex` data (position, normal, texCoords) for the primitive.
    *   Define `unsigned int` index data.
    *   Create `Mesh` object with this data.
    *   Call `mesh->setupMesh()` to upload to GPU (create VAO, VBO, EBO).
    *   Return `std::unique_ptr<Mesh>`.
3.  **For File-Based Primitives (e.g., `.geom`, `.mat`):**
    *   `AssetLoader::loadMesh(filePath)`:
        *   Open and parse the `.geom` file line by line.
        *   Populate `std::vector<Vertex>` and `std::vector<unsigned int>`.
        *   Create `Mesh` object.
        *   Call `mesh->setupMesh()`.
        *   Return `std::unique_ptr<Mesh>`.
    *   `AssetLoader::loadMaterial(filePath)`:
        *   Open and parse the `.mat` file.
        *   Populate `Material` properties.
        *   If texture paths are present, use `QImage` to load the image data and `Texture` class to create an OpenGL texture ID.
        *   Return `std::unique_ptr<Material>`.

#### 8.4. Error Handling

*   **OpenGL Error Checking:** Implement `CHECK_GL_ERROR()` macros in debug builds (e.g., `gl_utils.h`) to catch OpenGL API errors.
*   **File I/O Errors:** Handle `std::ifstream` failures when opening asset files. Log errors and potentially provide a placeholder asset or graceful degradation.
*   **Shader Compilation/Linking Errors:** The `Shader` class should capture and log any compilation or linking errors using `glGetShaderInfoLog` and `glGetProgramInfoLog`. The application should gracefully handle failed shader loading.
*   **Qt Error Handling:** Utilize Qt's logging mechanisms (`qDebug()`, `qWarning()`, `qCritical()`) for application-level messages and errors.

#### 8.5. Performance Considerations

*   **Batch Rendering:** For scenes with many objects using the *same shader and material*, group drawing calls. (Less critical for "basic 3D objects").
*   **GPU Resource Management:** Load meshes, textures, and shaders once and reuse their OpenGL IDs. Avoid frequent re-uploading of data to the GPU.
*   **Culling:** Implement frustum culling (objects outside the camera's view frustum are not rendered) as a future optimization. For basic scenes, this might not be critical.
*   **Shader Optimization:** Keep shaders simple and efficient. Avoid complex calculations that are not visible or necessary.
*   **Data Structures:** Use `std::vector` for vertex and index data for contiguous memory access and good cache performance.
*   **Qt Event Loop:** Ensure that heavy computations are not performed directly in the UI thread; if needed, use Qt's threading mechanisms (`QThread`) for background tasks (e.g., complex asset loading, though not applicable for "preloaded" basic objects).

This architecture provides a solid foundation for a performant and maintainable macOS desktop application for displaying basic 3D objects, leveraging established C++ and graphics programming best practices with a focus on Qt and OpenGL.