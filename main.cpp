#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>


const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";
//glsl is the languages that gpu's run on 
// layout line basically declares an input of 3 floats and says it comes from attribute slot 0
// gl position line is the shaders output
const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main() \n"
    "{\n"
    "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\0";
//declares an rgb output
int main() {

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
        glfwTerminate();
        return -1;
    }
    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    }; //vertices in normalised device coordinates 
    unsigned int VBO; //vertex buffer object
    unsigned int vertexShader;
    glGenBuffers(1, &VBO);//reserving an if for gpu buffer
    vertexShader = glCreateShader(GL_VERTEX_SHADER); //makes an empty shader object and returns its id
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);//copies source text into the object
    glCompileShader(vertexShader);//compiles it
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cerr << "Vertex shader failed:\n" << infoLog << "\n";
        glfwTerminate();
        return -1;
    }
    //a program is the vertex and the fragment shaders joined together 
    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);//creating and returning the id of an empty program
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);//copying source text into the object 
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cerr << "Fragment shader failed:\n" << infoLog << "\n";
        glfwTerminate();
        return -1;
    }
    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();//creating and returning the id of an empty program
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);//checks by checking whether the vertex shaders output is the same type as something expected as an input for the fragment shader
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cerr << "Program link failed:\n" << infoLog << "\n";
        glfwTerminate();
        return -1;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    //now the program after compiling has its own shader copy so the shader objects become deadweight
    unsigned int VAO;
    // 0. copy our vertices array in a buffer for OpenGL to use
    glGenVertexArrays(1, &VAO);
    // 1. bind Vertex Array Object
    glBindVertexArray(VAO);
    // 2. copy our vertices array in a buffer for OpenGL to use
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    // 3. then set our vertex attributes pointers
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    while (!glfwWindowShouldClose(window)) { //while window isnt closed
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) //if esc key is pressed close the window
            glfwSetWindowShouldClose(window, true);

        glClearColor(0.2f, 0.2f, 0.2f, 1.0f); //sets colour to clear
        glClear(GL_COLOR_BUFFER_BIT); //actually fills the colour
        // 4. draw the object
        glUseProgram(shaderProgram);//opengl is a state machine and this sets the current program to my program
        glBindVertexArray(VAO);//restores everything the vao recorded or held earlier
        glDrawArrays(GL_TRIANGLES, 0, 3);//the actual drawing ; gl_triangles is basically group the three vertices as a triangle ; 0 is the index of the first vertex to use and 3 is how many vertices to process
        glfwSwapBuffers(window); //what we draw goes into the back buffeer and gets swapped into the front buffer
        glfwPollEvents(); //checks for pending events to update glfw's state (key press and stuff wouldnt work without it)
    }

    glfwTerminate(); //closes the window and everything glfw allocatted
    return 0;
}
