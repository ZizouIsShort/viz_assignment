#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

int main()
{
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return -1;
        //initialize or return on failure 
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    //sets up glfw version 3.3
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //asks for modern openGl
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); //required for mac
    

    GLFWwindow* window = glfwCreateWindow(800, 600, "Spline", NULL, NULL); //creates a window of 800*600 pixels and spline is the title and returns a pointer
    if (window == NULL) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window); //basically says all openGl calls apply to "window" ka context

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { //openGl functions being looked up in the graphics driver and "glfwGetProcAddress" finds function by name
        std::cerr << "Failed to load GLAD\n";
        return -1;
    }

    while (!glfwWindowShouldClose(window)) { //while window isnt closed
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) //if esc key is pressed close the window
            glfwSetWindowShouldClose(window, true);

        glClearColor(0.2f, 0.2f, 0.2f, 1.0f); //sets colour to clear
        glClear(GL_COLOR_BUFFER_BIT); //actually fills the colour

        glfwSwapBuffers(window); //what we draw goes into the back buffeer and gets swapped into the front buffer
        glfwPollEvents(); //checks for pending events to update glfw's state (key press and stuff wouldnt work without it)
    }

    glfwTerminate(); //closes the window and everything glfw allocatted 
    return 0;
}