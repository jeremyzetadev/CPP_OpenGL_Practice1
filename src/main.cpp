// from victor gordan yt vids

#include <iostream>
#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <math.h>

#include "../HeaderFiles/shaderClass.h"
#include "../HeaderFiles/VAO.h"
#include "../HeaderFiles/VBO.h"
#include "../HeaderFiles/EBO.h"


#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800

int main(){
    glfwInit();

    // Tell GLFW what version of OpenGL we are using
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Vertices coordinate (3 for coord, 3 for color)
    GLfloat vertices[]  = {
        -0.5f,    -0.5f * float(sqrt(3))/3,   0.0f,   0.8f,   0.3f,   0.02f, // Lower left corner
        0.5f,     -0.5f * float(sqrt(3))/3,   0.0f,   0.8f,   0.3f,   0.02f, // lower right corner
        0.0f,     0.5f * float(sqrt(3))*2/3,  0.0f,   1.0f,   0.6f,   0.32f, // Upper corner
        -0.5f/2,  0.5f * float(sqrt(3))/6,    0.0f,   0.9f,   0.45f,  0.17f, // Inner left
        0.5f/2,   0.5f * float(sqrt(3))/6,    0.0f,   0.9f,   0.45f,  0.17f, // Inner right
        0.0f,     -0.5f * float(sqrt(3))/3,   0.0f,   0.8f,   0.3f,   0.02f  // Inner down
    };

    // Indices for vertices coords
    GLuint indices[] = {
        0, 3, 5, // Lower left triangle
        3, 2, 4, // Lower right triangle
        5, 4, 1  // Upper triange
    };
    

    GLFWwindow *window = glfwCreateWindow(WINDOW_WIDTH,WINDOW_HEIGHT, "OpenGLPractice", NULL, NULL);
    if (window == NULL){
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    gladLoadGL();
    glViewport(0,0,WINDOW_WIDTH,WINDOW_HEIGHT);
    
    // Shader shaderProgram("../Shaders/default.vert", "../Shaders/default.frag"); //#TODO errors at ifstream cant read relative path
    Shader shaderProgram("default.vert", "default.frag");

    VAO VAO1;
    VAO1.Bind();

    VBO VBO1(vertices, sizeof(vertices));
    EBO EBO1(indices, sizeof(indices));

    VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 6*sizeof(float), (void*)0);
    VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, 6*sizeof(float), (void*)(3*sizeof(float)));
    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();

    GLuint uniID_scale = glGetUniformLocation(shaderProgram.ID_ShaderProgram, "scale"); // uniform for shader

    while(!glfwWindowShouldClose(window)){
        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        shaderProgram.Activate();
        glUniform1f(uniID_scale, 2.5f); // uniform for shader

        VAO1.Bind();
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        glDrawElements(GL_TRIANGLES, 9, GL_UNSIGNED_INT, 0);
        glfwSwapBuffers(window);

        glfwPollEvents();
    }

    // Delete created VAO, VBO, shaderProgram
    VAO1.Delete();
    VBO1.Delete();
    EBO1.Delete();
    shaderProgram.Delete();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
