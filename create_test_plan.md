## Test Plan Document: Basic 3D Object Viewer for macOS

### 1. Introduction

#### 1.1 Purpose
The purpose of this document is to outline the testing strategy, test cases, and quality assurance activities for the "Basic 3D Object Viewer for macOS" application. This plan aims to ensure the application meets its functional, performance, and security requirements as defined in the technical architecture document.

#### 1.2 Scope
This test plan covers all major components and functionalities of the Basic 3D Object Viewer application as described in the "Comprehensive Technical Architecture Document: Basic 3D Object Viewer for macOS". This includes:
*   User Interface (UI) functionality and responsiveness.
*   Correct loading and display of preloaded basic 3D objects.
*   Accurate 3D graphics rendering using OpenGL.
*   Responsive user input handling for camera control.
*   Scene management operations.
*   Application stability, performance, and basic security measures.

#### 1.3 References
*   Comprehensive Technical Architecture Document: Basic 3D Object Viewer for macOS

#### 1.4 Test Objectives
*   To verify that the application correctly displays basic 3D objects according to their geometric and material properties.
*   To confirm that user interactions (e.g., camera movement) are accurately translated and reflected in the 3D scene.
*   To ensure the application's stability and performance meet defined criteria.
*   To validate the integrity and security of the application against known vulnerabilities and common attack vectors.
*   To ensure the application adheres to the specified technical architecture and design principles.

### 2. Testing Strategy

#### 2.1 Levels of Testing
The testing process will employ a multi-level approach to ensure comprehensive coverage:

*   **Unit Testing:** Focus on individual classes and methods in isolation. This will verify the correctness of algorithms, data structures, and core logic for each component (e.g., `Camera` calculations, `Mesh` data generation, `Shader` compilation).
*   **Integration Testing:** Verify the interactions and interfaces between different components (e.g., `InputController` interacting with `Camera`, `Scene` providing data to `Renderer`, `AssetLoader` creating `Mesh` and `Material` for `Object3D`).
*   **System/End-to-End Testing:** Validate the complete application workflow from user perspective, covering major user scenarios from launch to interaction and shutdown.

#### 2.2 Types of Testing
*   **Functional Testing:** Verifying that all specified functionalities (object display, camera control, UI responsiveness) work as expected.
*   **Visual Testing:** Confirming that 3D objects are rendered correctly, without visual artifacts, and with appropriate lighting and materials.
*   **Performance Testing:** Measuring key performance indicators such as frame rate, memory usage, CPU utilization, and startup time.
*   **Usability Testing (Basic):** Ensuring camera controls are intuitive and responsive for a basic viewer.
*   **Security Testing:** Assessing the application's resilience against common security threats related to input, memory, and dependencies.
*   **Compatibility Testing:** Ensuring the application functions correctly across different macOS versions and common hardware configurations (Intel/Apple Silicon).

#### 2.3 Test Environment
*   **Operating System:** macOS (Targeting latest two major versions, e.g., macOS Ventura, macOS Sonoma).
*   **Hardware:**
    *   Apple Silicon Macs (e.g., M1, M2, M3 family).
    *   Intel-based Macs (e.g., recent Intel i5/i7/i9 processors).
    *   Various GPU configurations (integrated and dedicated).
*   **Software Dependencies:**
    *   Qt 6.x framework.
    *   OpenGL 3.3 Core Profile.
    *   CMake 3.10+.
    *   C++17 (or newer) compiler (Clang/Xcode).

#### 2.4 Test Tools
*   **Unit Testing Frameworks:** Google Test or Catch2 (for C++ unit tests).
*   **Performance Monitoring:** macOS Activity Monitor, Instruments.app (Time Profiler, Allocations, Leaks, Energy Log, OpenGL Analysis).
*   **Debugging:** Xcode debugger, LLDB.
*   **Manual Testing:** Direct interaction with the application.
*   **Static Analysis:** Clang-Tidy, Cppcheck (for C++ code quality and potential issues).

### 3. Test Cases

#### 3.1 Unit Test Cases

**Objective:** Verify the correctness of individual classes and their methods in isolation.

| Test Case ID | Component/Class | Method/Function | Description | Expected Result |
| :----------- | :---------------- | :---------------- | :---------- | :-------------- |
| UT-CAM-001 | `Camera` | `getViewMatrix()` | Test with default position/orientation. | Returns a correct 4x4 view matrix. |
| UT-CAM-002 | `Camera` | `getViewMatrix()` | Test after `processKeyboard()` (e.g., `FORWARD`). | View matrix reflects new position. |
| UT-CAM-003 | `Camera` | `getViewMatrix()` | Test after `processMouseMovement()` (e.g., yaw/pitch). | View matrix reflects new orientation. |
| UT-CAM-004 | `Camera` | `getProjectionMatrix()` | Test with default FOV, aspect ratio, near/far planes. | Returns a correct 4x4 perspective projection matrix. |
| UT-CAM-005 | `Camera` | `getProjectionMatrix()` | Test after `processMouseScroll()` (FOV change). | Projection matrix reflects new FOV. |
| UT-MESH-001 | `Mesh` | Constructor | Initialize with valid vertex/index data. | Vertices and indices are stored correctly. |
| UT-MESH-002 | `Mesh` | `setupMesh()` | After construction, call `setupMesh()`. | `VAO`, `VBO`, `EBO` IDs are non-zero, and OpenGL error check passes. |
| UT-MESH-003 | `Mesh` | Destructor | Ensure OpenGL resources are released. | `glDeleteVertexArrays`, `glDeleteBuffers` are called (mocked if necessary). |
| UT-MAT-001 | `Material` | Constructor/Setters | Set various ambient, diffuse, specular colors and shininess. | Properties are stored correctly. |
| UT-OBJ-001 | `Object3D` | Constructor | Create an object with a mesh, material, and name. | Object holds correct references and initial model matrix. |
| UT-OBJ-002 | `Object3D` | `setPosition()` | Change object's position. | `modelMatrix` updates to reflect new position. |
| UT-OBJ-003 | `Object3D` | `setRotation()` | Rotate object around an axis. | `modelMatrix` updates to reflect new rotation. |
| UT-OBJ-004 | `Object3D` | `setScale()` | Scale the object. | `modelMatrix` updates to reflect new scale. |
| UT-SHADER-001 | `Shader` | Constructor | Load valid vertex and fragment shader files. | Shader program compiles and links successfully (`ID` is non-zero). |
| UT-SHADER-002 | `Shader` | Constructor | Load non-existent shader files. | Constructor handles file not found gracefully (logs error, `ID` is 0). |
| UT-SHADER-003 | `Shader` | Constructor | Load malformed shader files (syntax errors). | Compilation fails, `checkCompileErrors()` logs the error. |
| UT-SHADER-004 | `Shader` | `set*Uniform()` | Set various uniform types (float, vec3, mat4). | `glUniform*` functions are called with correct values (mocked if necessary). |
| UT-AL-001 | `AssetLoader` | `createCubeMesh()` | Generate a cube mesh. | Returns a `Mesh` with expected 8 vertices and 36 indices, and correct vertex data. |
| UT-AL-002 | `AssetLoader` | `createSphereMesh(segments, rings)` | Generate a sphere mesh with specific segments/rings. | Returns a `Mesh` with expected vertex and index count for a sphere. |
| UT-AL-003 | `AssetLoader` | `loadMesh()` | Load a valid `.geom` file. | Returns a `Mesh` with parsed vertex/index data. |
| UT-AL-004 | `AssetLoader` | `loadMesh()` | Load a malformed `.geom` file. | Handles parsing errors gracefully, possibly returning `nullptr` or default mesh. |
| UT-AL-005 | `AssetLoader` | `loadMaterial()` | Load a valid `.mat` file. | Returns a `Material` with parsed properties (colors, shininess). |
| UT-AL-006 | `AssetLoader` | `loadMaterial()` | Load a malformed `.mat` file. | Handles parsing errors gracefully, possibly returning `nullptr` or default material. |
| UT-SCN-001 | `Scene` | `addObject()` | Add an `Object3D` to the scene. | Object is successfully added and accessible via `getObjects()`. |
| UT-SCN-002 | `Scene` | `removeObject()` | Remove an existing `Object3D` by name. | Object is removed, `getObjects()` does not contain it. |
| UT-SCN-003 | `Scene` | `getCamera()` | Retrieve the scene's camera. | Returns a valid `Camera` pointer. |
| UT-INP-001 | `InputController` | `handleMouseMove()` | Simulate mouse movement event. | `Camera::processMouseMovement()` is called with correct offsets. |
| UT-INP-002 | `InputController` | `handleKeyRelease()` | Simulate keyboard key release (e.g., 'W'). | `Camera::processKeyboard()` is called with correct direction and delta time. |
| UT-REN-001 | `Renderer` | `initialize()` | Perform initial OpenGL setup. | `glEnable(GL_DEPTH_TEST)` is called, shaders are loaded/compiled. |
| UT-REN-002 | `Renderer` | `setViewport()` | Set new viewport dimensions. | `glViewport()` is called with correct parameters. |
| UT-OV-001 | `OpenGLView` | `initializeGL()` | Called when context is created. | OpenGL capabilities are enabled, `Renderer::initialize()` is called. |
| UT-OV-002 | `OpenGLView` | `resizeGL()` | Called when window is resized. | `Renderer::setViewport()` and `Camera::setAspectRatio()` are called. |
| UT-OV-003 | `OpenGLView` | `paintGL()` | Called for rendering. | `glClear()` is called, and `Renderer::render()` is called with the current `Scene`. |

#### 3.2 Integration Test Cases

**Objective:** Verify the correct interaction and data flow between different components.

| Test Case ID | Interaction | Description | Preconditions | Expected Result |
| :----------- | :---------- | :---------- | :------------ | :-------------- |
| IT-UI-INP-001 | UI & Input | Mouse interaction in `OpenGLView`. | Application running, `OpenGLView` visible. | `OpenGLView` emits `mouseMoved` / `mousePressed` signals, `InputController` receives them. |
| IT-INP-SCN-001 | Input & Scene | Camera control through user input. | Application running, `InputController` initialized with `Scene::Camera`. | Moving mouse/pressing WASD keys results in `Scene::Camera`'s view matrix changing correctly. |
| IT-SCN-REN-001 | Scene & Renderer | Rendering objects added to the scene. | `Scene` contains a `Cube` and `Sphere`, `Renderer` is set to `OpenGLView`. | Both `Cube` and `Sphere` are visible and correctly rendered in the `OpenGLView`. |
| IT-AL-SCN-001 | AssetLoader & Scene | Loading mesh/material and creating an object. | `AssetLoader` can create a `Mesh` and `Material`. | An `Object3D` created with loaded/generated assets, when added to `Scene`, is rendered correctly. |
| IT-CORE-001 | App Core Startup | Application launch and initialization. | Clean build of the application. | Application launches without crashes, main window appears, default scene loads and displays. |
| IT-CORE-002 | App Core Shutdown | Application graceful exit. | Application running, objects displayed. | Closing the main window (Cmd+Q or close button) leads to graceful shutdown without resource leaks or crashes. |
| IT-MAT-REN-001 | Material & Renderer | Applying different materials. | `Scene` has two objects, one with default red material, one with default blue material. | Objects are rendered with their respective colors and shininess properties. |
| IT-TEX-REN-001 | Texture & Renderer | Applying texture to object (if implemented). | `AssetLoader` loads a texture and applies it to an object's material. | Object is rendered with the loaded texture correctly mapped. |

#### 3.3 End-to-End Test Scenarios

**Objective:** Verify the entire application workflow from a user's perspective.

| Test Case ID | Scenario Name | Description | Steps | Expected Result |
| :----------- | :------------ | :---------- | :---- | :-------------- |
| E2E-001 | **Basic Scene Display** | Verify initial launch and display of objects. | 1. Launch the application. | 1. Main window appears with a 3D viewport. <br> 2. Preloaded basic 3D objects (e.g., cube, sphere, plane) are visible in the center. <br> 3. Objects are correctly lit and appear without visual artifacts. |
| E2E-002 | **Camera Rotation** | Test continuous camera rotation using mouse. | 1. Launch the application. <br> 2. Click and drag the mouse within the 3D viewport. | 1. The camera rotates smoothly around the scene. <br> 2. Objects appear to rotate relative to the camera's movement. <br> 3. No jerky movements or rendering glitches. |
| E2E-003 | **Camera Panning** | Test camera panning using keyboard. | 1. Launch the application. <br> 2. Press and hold 'W'/'A'/'S'/'D' keys. | 1. The camera pans smoothly in the corresponding direction. <br> 2. Objects move relative to the camera's pan. <br> 3. No jerky movements or rendering glitches. |
| E2E-004 | **Camera Zoom (FOV)** | Test camera zoom using mouse scroll. | 1. Launch the application. <br> 2. Scroll the mouse wheel up and down within the 3D viewport. | 1. The camera zooms in/out smoothly (FOV changes). <br> 2. Perspective distortion changes appropriately. <br> 3. No jerky movements or rendering glitches. |
| E2E-005 | **Window Resizing** | Verify correct scene rendering upon window resize. | 1. Launch the application. <br> 2. Resize the main application window to various dimensions (e.g., wide, tall, square). <br> 3. Minimize and restore the window. | 1. The 3D scene correctly adapts to the new viewport aspect ratio without distortion. <br> 2. Objects remain visible and correctly proportioned. <br> 3. Rendering continues smoothly after minimizing/restoring. |
| E2E-006 | **Application Stability** | Verify application stability over prolonged use. | 1. Launch the application. <br> 2. Interact with the camera and window for an extended period (e.g., 30 minutes). <br> 3. Leave the application idle for another 30 minutes. | 1. The application remains responsive and does not crash. <br> 2. No noticeable memory leaks or performance degradation. |

#### 3.4 Performance Test Requirements

**Objective:** Ensure the application meets defined performance benchmarks.

| Test Requirement ID | Metric | Description | Scenario | Expected Result | Tooling |
| :------------------ | :----- | :---------- | :------- | :-------------- | :------ |
| PERF-001 | **Frame Rate (FPS)** | Maintain smooth rendering during interaction. | Default scene with 3-5 basic objects. Continuous camera rotation/panning. | Average FPS > 60 FPS. Minimum FPS not dropping below 30 FPS. | macOS Instruments (Time Profiler, Core Animation), FPS counter in debug overlay (if implemented). |
| PERF-002 | **Memory Usage** | Keep memory footprint within reasonable limits and prevent leaks. | Launch, interact for 15 minutes, then leave idle for 5 minutes. | Total Resident Memory (RSS) < 200 MB. No significant increase in memory over time (indicating leaks). | macOS Activity Monitor, Instruments (Allocations, Leaks). |
| PERF-003 | **CPU Usage** | Efficient CPU utilization when idle and active. | 1. Application running idle with objects displayed. <br> 2. Application running with active camera interaction. | 1. Idle CPU usage < 5%. <br> 2. Active interaction CPU usage < 25%. | macOS Activity Monitor, Instruments (Time Profiler). |
| PERF-004 | **Startup Time** | Fast application launch. | Cold launch of the application (first launch after boot/kill). | Application fully visible and responsive within 3 seconds. | Manual timing, macOS Instruments (Launch Time). |

#### 3.5 Security Test Cases

**Objective:** Validate the application's basic security against vulnerabilities.

| Test Case ID | Security Aspect | Description | Scenario | Expected Result | Tooling |
| :----------- | :-------------- | :---------- | :------- | :-------------- | :------ |
| SEC-001 | **Input Validation (Asset Files)** | Robust handling of malformed preloaded asset files. | 1. Craft a malformed `.geom` file (e.g., missing vertex data, invalid numerical format, too many/few components per line). <br> 2. Craft a malformed `.mat` file (e.g., unknown properties, incorrect color format). <br> 3. Replace a valid asset file with a malformed one in the `assets/models` or `assets/textures` directory. | Application handles errors gracefully: logs the error, attempts to load a default fallback, or displays an error message without crashing. | Manual testing with crafted files, Debugger (to check crash behavior). |
| SEC-002 | **Memory Safety** | Prevent memory leaks, buffer overflows, and use-after-free issues. | 1. Perform extensive and prolonged camera interactions and window resizes. <br> 2. (If dynamic object loading is added in future) Repeatedly add/remove objects. <br> 3. Run application under memory diagnostic tools. | No reported memory leaks or memory corruption issues. Application remains stable. | macOS Instruments (Leaks, Allocations), Valgrind (if setup for macOS), static analysis tools (Clang-Tidy). |
| SEC-003 | **Resource Cleanup (RAII)** | Proper release of OpenGL and system resources. | Repeatedly launch and close the application. Create and destroy objects dynamically (if UI allows). | No accumulation of orphaned OpenGL contexts, VAOs, VBOs, Shaders, or file handles. System resources return to baseline. | `gl_utils.h` error checking (if implemented), macOS Instruments (Energy Log, Allocations). |
| SEC-004 | **Dependency Security** | Ensure all third-party libraries are up-to-date and free from known vulnerabilities. | Review versions of Qt, GLM, and the C++ compiler. Check CVE databases (NVD) for known vulnerabilities. | All dependencies use stable, up-to-date versions with no high-severity known vulnerabilities. | Manual review, vulnerability databases. |
| SEC-005 | **Least Privilege** | Verify application does not access unauthorized system resources. | 1. Monitor file system access, network activity, and system calls made by the application during normal operation. <br> 2. (If future features involve user-supplied paths) Attempt path traversal (e.g., `../../../../etc/passwd`). | Application only accesses its own resources, user-specific directories, and expected system APIs. No unexpected network connections. Path traversal attempts are blocked or result in safe errors. | `dtruss`, `opensnoop`, Little Snitch (for network monitoring). |

### 4. Conclusion

This test plan provides a comprehensive framework for ensuring the quality of the Basic 3D Object Viewer for macOS. By executing these unit, integration, end-to-end, performance, and security test cases, the QA team will verify that the application meets all specified requirements and delivers a stable, performant, and secure user experience. All identified defects will be tracked, prioritized, and retested until resolved.