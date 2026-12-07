#include <cstddef>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>


const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "uniform mat4 uVP;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = uVP * vec4(aPos, 1.0);\n"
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
int main(int argc, char** argv) {
    if(argc < 4){
        std::cerr << "Crash Prevention";
        return -1;
    }
    std::vector<float> pts;
    std::ifstream f(argv[1]); //open the file
    if (!f.is_open()) {
            std::cerr << "Error opening the file!\n";
            return 1;
    }
    std::string line;
    while (std::getline(f, line)) {
        std::replace(line.begin(), line.end(), ',', ' ');
        std::istringstream ss(line);
        float x, y;
        if (ss >> x >> y) {
            pts.push_back(x);
            pts.push_back(y);
            pts.push_back(0.0f);
        }
    }
    if (pts.size() < 6) {
        std::cerr << "Need at least 2 points in the file\n";
        return -1;
    }
    for (size_t i = 0; i + 2 < pts.size(); i += 3)
        std::cout << pts[i] << ", " << pts[i + 1] << "\n";
    f.close();//close the file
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
    std::vector<float> ctrl;
    float minX = pts[0], minY = pts[1], maxX = pts[0], maxY = pts[1];
    for (size_t i = 0; i + 2 < pts.size(); i+= 3) {
        minX = std::min(minX, pts[i]);
        maxX = std::max(maxX, pts[i]);
        minY = std::min(minY, pts[i+1]);
        maxY = std::max(maxY, pts[i+1]);
    }
    float cx = (minX + maxX) / 2;
    float cy = (minY + maxY) / 2;
    float range = std::max(maxX - minX, maxY - minY);
    if(range == 0) {
        range = 1;
    }

    //pushing front fake dot
    ctrl.push_back(2 * pts[0] - pts[3]);//x front fake dot
    ctrl.push_back(2 * pts[1] - pts[4]);//y front fake dot
    float halfW = (maxX - minX) / 2 + 0.1f * range, halfH = (maxY-minY)/2 + 0.1f * range;
    
    for (size_t i = 0; i+2 < pts.size(); i+=3) {
        ctrl.push_back(pts[i]); //real dot x
        ctrl.push_back(pts[i+1]); //real dot y
    }
    size_t last = pts.size() - 3;
    size_t prev = pts.size() - 6;
    ctrl.push_back(2 * pts[last] - pts[prev]); //back fake dot x
    ctrl.push_back(2 * pts[last+1] - pts[prev+1]); //back fake dot y
    std::vector<float> curve;
    size_t n = pts.size() / 3;
    int steps = 16;
    for(size_t seg = 0; seg + 1 < n; seg++){
        float Ax = ctrl[2*seg], Ay = ctrl[2*seg+1];
        float Bx = ctrl[2*(seg+1)], By = ctrl[2*(seg+1)+1];
        float Cx = ctrl[2*(seg+2)], Cy = ctrl[2*(seg + 2) + 1];
        float Dx = ctrl[2*(seg+3)], Dy = ctrl[2*(seg+3)+1];
        for(int s = 0; s < steps; s++){
            float t = s / (float)steps;
            float t2 = t * t, t3 = t2 * t;
            float x = 0.5f * (2 * Bx + (Cx - Ax) * t + (2 * Ax - 5 * Bx + 4 * Cx - Dx) * t2 + (3 * Bx - Ax - 3 * Cx + Dx) * t3);
            float y = 0.5f * (2 * By + (Cy - Ay) * t + (2 * Ay - 5 * By + 4 * Cy - Dy) * t2 + (3 * By - Ay - 3 * Cy + Dy) * t3);
            
            curve.push_back(x);
            curve.push_back(y);
            curve.push_back(0.0f);
        }
    }
    curve.push_back(pts[pts.size() - 3]);
    curve.push_back(pts[pts.size() - 2]);
    curve.push_back(0.0f);
    unsigned int VBO; //vertex buffer object
    unsigned int vertexShader;
    unsigned int VAO2;
    unsigned int VBO2;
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
    int loc = glGetUniformLocation(shaderProgram, "uVP");
    std::cout << loc;
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    //now the program after compiling has its own shader copy so the shader objects become deadweight
    unsigned int VAO;
    glGenBuffers(1, &VBO2);
    // 0. copy our vertices array in a buffer for OpenGL to use
    glGenVertexArrays(1, &VAO);
    // 1. bind Vertex Array Object
    glBindVertexArray(VAO);
    // 2. copy our vertices array in a buffer for OpenGL to use
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, pts.size() * sizeof(float), pts.data(), GL_STATIC_DRAW);
    // 3. then set our vertex attributes pointers
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glGenVertexArrays(1, &VAO2);
    glBindVertexArray(VAO2);
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, curve.size() * sizeof(float), curve.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    while (!glfwWindowShouldClose(window)) { //while window isnt closed
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) //if esc key is pressed close the window
            glfwSetWindowShouldClose(window, true);

        glClearColor(0.2f, 0.2f, 0.2f, 1.0f); //sets colour to clear
        glClear(GL_COLOR_BUFFER_BIT); //actually fills the colour
        glPointSize(8.0f);
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        float aspect = (float)w/h;
        float hw = halfW;
        float hh = halfH;
        if(hw/hh < aspect) {
            hw = hh*aspect;
        }
        else{
            hh = hw/aspect;
        }
        glViewport(0, 0, w, h);
        float m[16] = {0};
        m[0] = 1/hw;
        m[5] = 1/hh;
        m[10] = 1;
        m[12] = -cx / hw;
        m[13] = -cy / hh;
        m[15] = 1;
        // 4. draw the object
        glUseProgram(shaderProgram);//opengl is a state machine and this sets the current program to my program
        glUniformMatrix4fv(loc, 1, GL_FALSE, m);
        glBindVertexArray(VAO2);//restores everything the vao recorded or held earlier
        glDrawArrays(GL_LINE_STRIP, 0, curve.size()/ 3);//the actual drawing ; gl_triangles is basically group the three vertices as a triangle ; 0 is the index of the first vertex to use and 3 is how many vertices to process
        glBindVertexArray(VAO); //what we draw goes into the back buffeer and gets swapped into the front buffer
        glDrawArrays(GL_POINTS, 0, pts.size() / 3);
        glfwSwapBuffers(window);
        glfwPollEvents(); //checks for pending events to update glfw's state (key press and stuff wouldnt work without it)
    }

    glfwTerminate(); //closes the window and everything glfw allocatted
    return 0;
}
