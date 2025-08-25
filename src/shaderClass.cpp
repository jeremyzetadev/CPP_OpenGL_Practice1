#include "../HeaderFiles/shaderClass.h"

std::string get_file_contents(const char* filename)
{
  std::cout << filename << std::endl;
	std::ifstream in(filename, std::ios::binary);
	if (in.is_open())
	{
		std::string contents;
		in.seekg(0, std::ios::end);
		contents.resize(in.tellg());
		in.seekg(0, std::ios::beg);
		in.read(&contents[0], contents.size());
		in.close();
		return(contents);
	}
	throw(errno);
}

Shader::Shader(const char *vertexFile, const char *fragmentFile){
    std::string vertexCode = get_file_contents(vertexFile);
    std::string fragmentCode = get_file_contents(fragmentFile);

    const char *vertexShaderSource = vertexCode.c_str();
    const char *fragmentShaderSource = fragmentCode.c_str();

    // shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    compileErrors(vertexShader, "VERTEX"); // util function
    // fragment
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    compileErrors(fragmentShader, "FRAGMENT"); // util function
    // shaderProgram-Attach-link
    this->ID_ShaderProgram = glCreateProgram();
    glAttachShader(this->ID_ShaderProgram, vertexShader);
    glAttachShader(this->ID_ShaderProgram, fragmentShader);
    glLinkProgram(this->ID_ShaderProgram);
    compileErrors(this->ID_ShaderProgram, "PROGRAM"); // util function
    // already attached clean up references
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Shader::Activate(){
    glUseProgram(this->ID_ShaderProgram);
}

void Shader::Delete(){
    glDeleteProgram(this->ID_ShaderProgram);
}

void Shader::compileErrors(unsigned int shader, const char *type){
    GLint hasCompiled;
    char infoLog[1024];
    if(type!="PROGRAM"){
        glGetShaderiv(shader, GL_COMPILE_STATUS, &hasCompiled);
        if(hasCompiled==GL_FALSE){
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "SHADER_COMPILATION_ERROR for:" << type << "\n" << std::endl;
        }
    }else{
        glGetProgramiv(shader, GL_COMPILE_STATUS, &hasCompiled);
        if(hasCompiled == GL_FALSE){
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "SHADER_LINKING_ERROR for:" << type << "\n" << std::endl;
        }
    }
}
