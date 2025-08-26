// from victor gordan yt vids
#include<filesystem>
namespace fs = std::filesystem;

#include <iostream>
#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <math.h>

#include "../HeaderFiles/shaderClass.h"
#include "../HeaderFiles/VAO.h"
#include "../HeaderFiles/VBO.h"
#include "../HeaderFiles/EBO.h"
#include "../dep/stb/stb_image.h"
#include "../HeaderFiles/texture.h"


#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800

void PRINT_GL_ERROR();

int main(){
    glfwInit();

    // Tell GLFW what version of OpenGL we are using
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // ======================TRIANGLES================================ //
    // Vertices coordinate (3 for coord, 3 for color) triangles
    // GLfloat vertices[]  = {
    //     -0.5f,    -0.5f * float(sqrt(3))/3,   0.0f,   0.8f,   0.3f,   0.02f, // Lower left corner
    //     0.5f,     -0.5f * float(sqrt(3))/3,   0.0f,   0.8f,   0.3f,   0.02f, // lower right corner
    //     0.0f,     0.5f * float(sqrt(3))*2/3,  0.0f,   1.0f,   0.6f,   0.32f, // Upper corner
    //     -0.5f/2,  0.5f * float(sqrt(3))/6,    0.0f,   0.9f,   0.45f,  0.17f, // Inner left
    //     0.5f/2,   0.5f * float(sqrt(3))/6,    0.0f,   0.9f,   0.45f,  0.17f, // Inner right
    //     0.0f,     -0.5f * float(sqrt(3))/3,   0.0f,   0.8f,   0.3f,   0.02f  // Inner down
    // };

    // Indices for vertices coords
    // GLuint indices[] = {
    //     0, 3, 5, // Lower left triangle
    //     3, 2, 4, // Lower right triangle
    //     5, 4, 1  // Upper triange
    // };
    // ======================TRIANGLES================================ //
    

    // ======================SQUARE================================ //
    // Vertices coordinate (3 for coord, 3 for color, 2 for img_origin) square
    GLfloat vertices[]  = {
         -0.5f,    -0.5f,   0.0f,   1.0f,   0.0f,   0.0f,      0.0f, 0.0f, // Lower left corner
         -0.5f,     0.5f,   0.0f,   0.0f,   1.0f,   0.0f,      0.0f, 1.0f, // Upper left corner
         0.5f,      0.5f,   0.0f,   0.0f,   0.0f,   1.0f,      1.0f, 1.0f, // Upper right corner
         0.5f,     -0.5f,   0.0f,   1.0f,   1.0f,   1.0f,      1.0f, 0.0f  // Lower left corner
    };

    // Indices for vertices coords
    GLuint indices[] = {
        0,  2,  1,  //Upper triangle
        0,  3,  2,  //Lower triangle
     };
    // ======================SQUARE================================ //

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
    printf("after shaderProgram is created.\n");

    VAO VAO1;
    VAO1.Bind();

    VBO VBO1(vertices, sizeof(vertices));
    EBO EBO1(indices, sizeof(indices));

    VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 8*sizeof(float), (void*)0);
    VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, 8*sizeof(float), (void*)(3*sizeof(float)));
    VAO1.LinkAttrib(VBO1, 2, 2, GL_FLOAT, 8*sizeof(float), (void*)(6*sizeof(float)));
    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();

    GLuint uniID_scale = glGetUniformLocation(shaderProgram.ID_ShaderProgram, "scale"); // uniform for shader

    // Texture	
    std::string parentDir = (fs::current_path().fs::path::parent_path()).string();
	  std::string texPath = "/ResourceFiles/";
    // Texture texture_memeCat((parentDir + texPath + "cat_512.jpg").c_str(), GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    Texture texture_memeCat("pop_cat.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    texture_memeCat.TexUnit(shaderProgram, "tex0", 0);
    

    // int widthImg, heightImg, numColCh;
    // unsigned char *bytes = stbi_load("pop_cat.png", &widthImg, &heightImg, &numColCh, 0);
    // if(bytes==NULL){
    //     printf("Error at loading stbi\n");
    //     const char* failureReason = stbi_failure_reason();
    //     std::cout << "Failed to load image: " << failureReason << std::endl;
    //     exit(1);
    // }
    // printf("Success at loading stbi\n");
    // GLuint texture;
    // glGenTextures(1, &texture);
    // glActiveTexture(GL_TEXTURE0);
    // glBindTexture(GL_TEXTURE_2D, texture);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); 
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); 
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    //
    // glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, widthImg, heightImg, 0, GL_RGBA, GL_UNSIGNED_BYTE, bytes);
    // glGenerateMipmap(GL_TEXTURE_2D);
    //
    // stbi_image_free(bytes);
    // glBindTexture(GL_TEXTURE_2D, 0);
    //
    // GLuint text0Uni = glGetUniformLocation(shaderProgram.ID_ShaderProgram, "tex0");
    // shaderProgram.Activate();
    // glUniform1i(text0Uni, 0);

    while(!glfwWindowShouldClose(window)){
        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        shaderProgram.Activate();
        glUniform1f(uniID_scale, 1.25f); // uniform for shader
                                         
        // Texture
        texture_memeCat.Bind(); // texture add
        // glBindTexture(GL_TEXTURE_2D, texture);

        VAO1.Bind();
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        // glDrawElements(GL_TRIANGLES, 9, GL_UNSIGNED_INT, 0);  // For triangles 9 vert
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);  // For square 6 vert
        glfwSwapBuffers(window);

        glfwPollEvents();
    }

    // Delete created VAO, VBO, shaderProgram
    VAO1.Delete();
    VBO1.Delete();
    EBO1.Delete();
    texture_memeCat.Delete();
    // glDeleteTextures(1, &texture);
    shaderProgram.Delete();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

void PRINT_GL_ERROR(){
        GLenum error = glGetError();
        switch (error) {
        case GL_INVALID_ENUM:
            std::cerr << "glTexImage2D Error: GL_INVALID_ENUM - An unacceptable value is specified for an enumerated argument." << std::endl;
            break;
        case GL_INVALID_VALUE:
            std::cerr << "glTexImage2D Error: GL_INVALID_VALUE - A numeric argument is out of range." << std::endl;
            break;
        case GL_INVALID_OPERATION:
            std::cerr << "glTexImage2D Error: GL_INVALID_OPERATION - The specified operation is not allowed in the current state." << std::endl;
            break;
        case GL_OUT_OF_MEMORY:
            std::cerr << "glTexImage2D Error: GL_OUT_OF_MEMORY - There is not enough memory left to execute the command." << std::endl;
            break;
        // Add more cases for other possible errors as needed
        default:
            std::cerr << "glTexImage2D Error: Unknown OpenGL error code: " << error << std::endl;
            break;
    }
}
