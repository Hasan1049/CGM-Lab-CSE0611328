# CGM Lab Assignment 6

**Course:** CSE 0611328 – Computer Graphics and Multimedia Lab (Autumn 26)
**Name:** Md Hasan Mazumder
**Student ID:** 0432410005101049
**Section:** 6A2

## Description
This program draws a rectangle on a black window using GLFW/GLAD.
Over time, the rectangle changes color gradually from red to white, magnifies and squeezes
(scaling), and moves in the x and y directions (translation).
The window title is the student ID "0432410005101049". Pressing the 'M' key closes the window.

## Implementation Notes
- The rectangle is made of 2 triangles (6 vertices) and is not a square.
- Everything is driven by `glfwGetTime()` and updated every frame inside the render loop.
- **Color:** `t = sin(time) * 0.5 + 0.5` and color = `(1, t, t)`, so it is red when `t = 0` and white when `t = 1`.
- **Scaling:** `sx = 1 + 0.4 * sin(2 * time)` and `sy = 1 - 0.4 * sin(2 * time)`, so it magnifies on one axis while squeezing on the other.
- **Translation:** `tx = 0.5 * sin(time)` and `ty = 0.4 * cos(0.7 * time)`.
- The vertex shader applies scale first, then translation: `position * scale + offset`.
- Scale, offset and color are sent to the shaders as `uniform` variables.

## Tools Used
- GLFW 3.x
- GLAD (OpenGL 3.3 Core)
- MinGW-w64 (g++)

## How to Compile & Run
g++ main.cpp glad.c -I../../include -L../../lib -lglfw3 -lgdi32 -lopengl32 -o output.exe
./output.exe

## Output

### Screenshot 1
![screenshot1](screenshot1.png)

### Screenshot 2
![screenshot2](screenshot2.png)

### Screenshot 3
![screenshot3](screenshot3.png)
