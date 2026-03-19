# drawing-of-anti-aliasing-lines
Bresenham Line Drawing with Anti-Aliasing

This C++ application demonstrates a custom implementation of **Bresenham's Line Algorithm** enhanced with basic **anti-aliasing** and variable **line width** control. It uses OpenGL for rendering and GLUI for an interactive control panel.


-- Draws lines between two points (X0, Y0) and (X1, Y1) without using high-level OpenGL line functions.
--Implements a distance-based coverage calculation to soften edges, reducing the "jagged" look of digital lines.
--Users can adjust the thickness of the line (from 1 to 20 pixels) in real-time.
--A side panel allows you to modify coordinates and width via spinners.
--The line coordinates scale proportionally when the window is resized.
