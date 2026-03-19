// ΧΑΡΑΞΗ ΕΞΟΜΑΛΥΣΜΕΝΩΝ ΓΡΑΜΜΩΝ (DRAWING ANTI-ALIASING LINES)


//////////////// ΓΙΑ ΤΗΝ ΜΕΤΑΚΙΝΗΣΗ ΤΟΥ ΠΑΡΑΘΥΡΟΥ ΕΛΕΓΧΟΥ - ΜΕΝΟΥ, ΤΟΠΟΘΕΤΗΣΤΕ ΤΟΝ ΚΕΡΣΟΡΑ ΣΤΗΝ ΠΑΝΩ ΔΕΞΙΑ ΓΩΝΙΑ, ΣΤΟ ΚΕΝΟ ΚΑΙ ΣΥΡΕΤΕ ΤΟ ΠΑΡΑΘΥΡΟ//////////////////////////////

#include <GL/glut.h>
#include <GL/glui.h>
#include <cmath>

// Global variables for the main window size - initially
int WINDOW_WIDTH = 800;
int WINDOW_HEIGHT = 600;

// Global variables for line coordinates and line width
int main_window;
int x1 = 100;
int y_1 = 100;
int x2 = 200;
int y2 = 200;
int line_width = 1; // Default line width

// Function to draw each pixel with anti-aliasing using supersampling
void draw_pixel(int x, int y, float brightness) {
    glColor4f(1.0f, 0.0f, 0.0f, brightness); // Red color
    glVertex2i(x, y);
}

// Bresenham's line drawing algorithm with basic anti-aliasing and width adjustment
void draw_line(int x0, int y0, int x1, int y1, int width) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx - dy;
    int e2;
    float brightness = 1.0f;

    glBegin(GL_POINTS);

    while (true) {
        for (int i = -width/2; i <= width/2; i++) {
            for (int j = -width/2; j <= width/2; j++) {
                float dist = sqrt(i*i + j*j); // Calculate distance from center
                float coverage = 1.0f - dist / (width/2); // Calculate coverage based on distance
                draw_pixel(x0 + i, y0 + j, brightness * coverage); // Adjust brightness based on coverage
            }
        }

        if (x0 == x1 && y0 == y1) break;
        e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }

    glEnd();
}

// Display callback function
void display() {
    glClearColor(1.0, 1.0, 1.0, 0.0); //backround color: white
    glClear(GL_COLOR_BUFFER_BIT);
    
    glViewport(0, 0, glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));

    glColor3f(1.0, 0.0, 0.0); // line color: red
    draw_line(x1, y_1, x2, y2, line_width);
    
    glFlush();
}

// Reshape callback function
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, w, 0.0, h);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Adjust line coordinates when window is resized, so the line not to remain the same 
    x1 = x1 * w / WINDOW_WIDTH;
    y_1 = y_1 * h / WINDOW_HEIGHT;
    x2 = x2 * w / WINDOW_WIDTH;
    y2 = y2 * h / WINDOW_HEIGHT;

    // Update window dimensions
    WINDOW_WIDTH = w;
    WINDOW_HEIGHT = h;

    glutPostRedisplay();
}

//function to update line coordinates and redraw
void update_line(int) {
    glutPostRedisplay();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    main_window = glutCreateWindow("Line Drawing based on Bresenham's Algorithm with Anti-Aliasing"); //create menu window

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    GLUI* glui = GLUI_Master.create_glui("GLUI");

    glui->add_spinner("X0:", GLUI_SPINNER_INT, &x1)->set_int_limits(0, WINDOW_WIDTH);
    glui->add_spinner("Y0:", GLUI_SPINNER_INT, &y_1)->set_int_limits(0, WINDOW_HEIGHT);
    glui->add_spinner("X1:", GLUI_SPINNER_INT, &x2)->set_int_limits(0, WINDOW_WIDTH);
    glui->add_spinner("Y1:", GLUI_SPINNER_INT, &y2)->set_int_limits(0, WINDOW_HEIGHT);
    glui->add_spinner("Width:", GLUI_SPINNER_INT, &line_width)->set_int_limits(1, 20);

    glui->add_button("Quit", 0, (GLUI_Update_CB)exit);

    glui->set_main_gfx_window(main_window);

    glEnable(GL_POINT_SMOOTH);
    glPointSize(2.0);

    glutMainLoop();

    return 0;
}
