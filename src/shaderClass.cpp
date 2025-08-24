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
    // fragment
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    // shaderProgram-Attach-link
    this->ID_ShaderProgram = glCreateProgram();
    glAttachShader(this->ID_ShaderProgram, vertexShader);
    glAttachShader(this->ID_ShaderProgram, fragmentShader);
    glLinkProgram(this->ID_ShaderProgram);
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
