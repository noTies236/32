#include <string>
#include <iostream>
#include "glad/glad.h"
#include <SDL3/SDL.h>
#include <fstream>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

GLuint shader_triangle_exe;
GLuint shader_triangle_vertex;
GLuint shader_triangle_fragment;
GLuint vao_triangle;
GLuint vbo_triangle;
GLuint ebo_triangle;

// texture
GLuint tex_light;

std::vector<GLfloat> vertexData {
	// posição                 // cor                  // UV
	-0.5f, -0.5f, 0.0f,        1.0f, 0.5f, 0.0f,       0.0f, 0.0f,
	 0.5f, -0.5f, 0.0f,        1.0f, 1.0f, 0.0f,       1.0f, 0.0f,
	-0.5f,  0.5f, 0.0f,        1.0f, 0.0f, 1.0f,       0.0f, 1.0f,
	 0.5f,  0.5f, 0.0f,        1.0f, 1.0f, 1.0f,       1.0f, 1.0f
};

const std::vector<GLuint> indexBufferData{ 2, 0, 1,3, 2, 1 };

void ClearError();
void ClearError()
{
	GLenum error;

	while ((error = glGetError()) != GL_NO_ERROR) {

	}
}

void CheckErro(const char* file, int line);
void CheckErro(const char* file, int line)
{
	GLenum aerror = glGetError();

	std::string error;
	switch (aerror)
	{
		case GL_INVALID_ENUM:					error = "INVALID_ENUM"; break;
		case GL_INVALID_VALUE:					error = "INVALID_VALUE"; break;
		case GL_INVALID_OPERATION:				error = "INVALID_OPERATION"; break;
		case GL_STACK_OVERFLOW:					error = "STACK_OVERFLOW"; break;
		case GL_STACK_UNDERFLOW:				error = "STACK_UNDERFLOW"; break;
		case GL_OUT_OF_MEMORY:					error = "OUT_OF_MEMORY"; break;
		case GL_INVALID_FRAMEBUFFER_OPERATION:	error = "INVALID_FRAMEBUFFER_OPERATION"; break;
	}

	std::cout << error << " | " << file << " (" << line << ")" << std::endl;
}

#define DEBUG(glFunction) ClearError(); glFunction; CheckErro(__FILE__, __LINE__);

std::string loadStringShader(std::string source);
std::string loadStringShader(std::string source)
{
	std::string shader = "";
	std::string line = "";
	std::ifstream file(source);

	if (file.is_open()) {
		while (std::getline(file, line)) {
			shader += line + "\n";
		}

		file.close();
	}
	else {
		std::cout << "check your file, bro! something went wrong.";
	}

	return shader;
}

void createShader(GLuint& shaderP, std::string shaderSource, GLuint shaderType);
void createShader(GLuint& shaderP, std::string shaderSource, GLuint shaderType)
{	
	shaderP = glCreateShader(shaderType);
	const char* stringShader = shaderSource.c_str();
	DEBUG(glShaderSource(shaderP, 1, &stringShader, NULL));
}

void compileShader(const std::vector<GLuint>& listShader);
void compileShader(const std::vector<GLuint>& listShader)
{
	for (int i = 1; i < listShader.size(); i++) {
		glCompileShader(listShader[i]);

		GLint compiled = GL_FALSE;
		glGetShaderiv(listShader[i], GL_COMPILE_STATUS, &compiled);

		if (compiled != GL_FALSE) {
			std::cout << "all good in here! >> " << i << "\n";
		}
		else {
			GLint length = 0;
			glGetShaderiv(listShader[i], GL_INFO_LOG_LENGTH, &length);

			if (length > 0) {
				std::string log(length, '\0');

				glGetShaderInfoLog(listShader[i], length, nullptr, &log[0]);

				std::cout << log << '\n';
			}
		}
	}
}

// in this part all 
void CreateExeShader(std::vector<GLuint>& listShader);
void CreateExeShader(std::vector<GLuint>& listShader)
{
	listShader[0] = glCreateProgram();

	for (int i = 1; i < listShader.size(); i++) {
		glAttachShader(listShader[0], listShader[i]);
		std::cout << listShader.size();
	}
	
	glLinkProgram(listShader[0]);

	GLint link_status = GL_FALSE;
	
	glGetProgramiv(listShader[0], GL_LINK_STATUS, &link_status);

	if (link_status != GL_FALSE) {
		GLsizei log_length = 0;
		GLchar message[1024];
		glGetProgramInfoLog(listShader[0], 1024, &log_length, message);
	}
}

void setupVao(GLuint& vao, GLuint vbo);
void setupVao(GLuint& vao, GLuint vbo)
{
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	
	glGenBuffers(1, &ebo_triangle);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_triangle);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexBufferData.size() * sizeof(GLuint), indexBufferData.data(), GL_STATIC_DRAW);

	glBindBuffer(GL_ARRAY_BUFFER, vbo);

	//glEnableVertexAttribArray(1);
	//glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GL_FLOAT) * );

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, // Índice do atributo (1 corresponde a 'aColor' no shader)
		3, // O atributo tem 3 componentes (vermelho, verde, azul)
		GL_FLOAT, // O tipo dos dados é GL_FLOAT (valores de ponto flutuante)
		GL_FALSE, // Não precisa normalizar os dados (não estamos usando inteiros ou valores em um intervalo)
		sizeof(GL_FLOAT) * 8, //  O 'stride' é a distância entre dois vértices consecutivos (6 valores para cada vértice)
		(GLvoid*)0); // O 'offset' é o ponto onde começa a cor (3 valores para a posição)

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(GL_FLOAT) * 8, (GLvoid*)(sizeof(GLfloat)* 6));
}

void sendDataToGpu(GLuint& vboName, std::vector<float>& dataVbo, const std::vector<GLuint>& eboData, GLuint& eboName);
void sendDataToGpu(GLuint& vboName, std::vector<float>& dataVbo, const std::vector<GLuint>& eboData, GLuint& eboName)
{
	glGenBuffers(1, &vboName);
	glBindBuffer(GL_ARRAY_BUFFER, vboName);
	glBufferData(GL_ARRAY_BUFFER, dataVbo.size() * sizeof(GLfloat), dataVbo.data(), GL_STATIC_DRAW);

	/*glGenBuffers(1, &eboName);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboName);	
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, eboData.size() * sizeof(GLuint), eboData.data(), GL_STATIC_DRAW);*/
}

void sendTextureToGpu(std::string imageSource);
void sendTextureToGpu(std::string imageSource)
{
	int width, height, nrChaneel;
	stbi_set_flip_vertically_on_load(true);
	unsigned char *pixel = stbi_load(imageSource.c_str(), &width, &height, &nrChaneel,4);

	if (pixel == nullptr) {
		std::cout << "image has not been loaded!";
	}
	else {
		std::cout << "its all good, bro! keep going";

		glGenTextures(1, &tex_light);
		glBindTexture(GL_TEXTURE_2D, tex_light);

		// essas configuração fica guardada na textura que está vinculada
			// O que fazer quando as coordenadas passam do intervalo 0 a 1
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // horizontal
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // vertical
		
			// Como filtrar quando a imagem aparece menor ou maior que o original		
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // menor
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // maior

		//glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, pixel);
		glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_RGBA,
			width,
			height,
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			pixel
		);

		/*Agora que os pixels estão na GPU, temos três coisas para fazer :
			1. Configurar os parâmetros da textura(glTexParameteri).
			2. Ativar e vincular a textura durante o desenho.
			3. Fazer o Fragment Shader receber a textura usando sampler2D.*/
	}
}

int main(int argc, char* argv[])
{
	std::vector<GLuint> shaders {	
		shader_triangle_exe,
		shader_triangle_vertex,
		shader_triangle_fragment
	};
	// SDL_GL_SetAttribute = “SDL, configure um atributo do OpenGL”.
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, -3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cout << "sdl has not been inialized!";
	}

	SDL_Window* window = SDL_CreateWindow("Ale", 460, 600, SDL_WINDOW_OPENGL);

	SDL_GL_CreateContext(window);

	if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	std::cout << "GL_VERSION: " << glGetString(GL_VERSION) << "\n";
	std::cout << "GL_GL_VERNDOR: " << glGetString(GL_VENDOR) << "\n";
	std::cout << "GL_SHADING_LANGUAGE_VERSION: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << "\n";
	std::cout << "GL_GL_RENDERER: " << glGetString(GL_RENDERER) << "\n";

	//SDL_Event event;

	createShader(shaders[1], loadStringShader("./vertex.glsl"), GL_VERTEX_SHADER);
	createShader(shaders[2], loadStringShader("./fragment.glsl"), GL_FRAGMENT_SHADER);
	compileShader(shaders);
	CreateExeShader(shaders);
	sendDataToGpu(vbo_triangle, vertexData, indexBufferData, ebo_triangle);
	setupVao(vao_triangle, vbo_triangle);

	// WORKING ON TEXTURE 
	sendTextureToGpu("image/light.jpg");

	GLint vbo = 0;

	glGetVertexArrayIndexediv(
		vao_triangle,
		0,
		GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING,
		&vbo
	);

	std::cout << "VBO associado: " << vbo << '\n';


	// diferenca (uma das) do ebo e vbo
	// o vbo eu consigo fazer um bind e comunicar que eu vou usar os dados do buffer X e entao as referencia das configuras ficaram registradas no vao current active
	// diferente do ebo que nao e capaz de fazer um bind logo eu tenho que ter um vao ja ativado e depois configurar o ebo pra entao ele ficar registrado no vao current actived

	// o que falta terminar?
	// [x] a iplementacao do fragment shader
	// [x] configuraro a configuracao do vertex (funcao: setup vao)
	// [x] e por fim fazer o call pra desenhar o triangulo na tela
	// [] implementar EBO
	
	// [x] agora vamos voltar pra texturas

	glUseProgram(shaders[0]);
	glBindVertexArray(vao_triangle);

	GLuint tex_location = glGetUniformLocation(shaders[0], "aTexLigth");
	glUniform1i(tex_location, 1);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, tex_light);
	std::cout << "location: " << tex_location << "\n";

	while (true) {
		//ClearError(__FILE__, __LINE__);
		DEBUG(glClear(NULL | GL_COLOR_BUFFER_BIT));

		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		SDL_GL_SwapWindow(window);
	}

	return 0;
}

// is this project i will rebuild my piprlinr do zero

// o que e o opengl?

// o opengl e uma especificao

// load the opengl at my current context

// display on the console the versino of my opengl
