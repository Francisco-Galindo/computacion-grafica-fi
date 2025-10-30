/*
Animación:
Simple o básica:Por banderas y condicionales (más de 1 transformación geométrica se ve modificada)
Compleja: Por medio de funciones y algoritmos.
Textura Animada
*/
//para cargar imagen
#include <cstdlib>
#define STB_IMAGE_IMPLEMENTATION

#include <stdio.h>
#include <string.h>
#include <cmath>
#include <vector>
#include <math.h>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
//para probar el importer
//#include<assimp/Importer.hpp>

#include "Window.h"
#include "Mesh.h"
#include "Shader_light.h"
#include "Camera.h"
#include "Texture.h"
#include "Sphere.h"
#include"Model.h"
#include "Skybox.h"

//para iluminación
#include "CommonValues.h"
#include "DirectionalLight.h"
#include "PointLight.h"
#include "SpotLight.h"
#include "Material.h"
const float toRadians = 3.14159265f / 180.0f;

//variables para animación
float movCoche;
float movOffset;
float rotllanta;
float rotllantaOffset;
bool avanza;
float toffsetflechau = 0.0f;
float toffsetflechav = 0.0f;
float toffsetnumerou = 0.0f;
float toffsetnumerov = 0.0f;
float toffsetnumerocambiau = 0.0;
float angulovaria = 0.0f;
float dragonavance = 0.0f;

Window mainWindow;
std::vector<Mesh*> meshList;
std::vector<Shader> shaderList;

Camera camera;

Texture brickTexture;
Texture dirtTexture;
Texture plainTexture;
Texture pisoTexture;

Texture letreroTexture;
Texture dadoTexture;

Model Kitt_M;
Model Llanta_M;
Model Dragon_M;
Model Dragon_Ala_Der_M;
Model Dragon_Ala_Izq_M;
Model Tiamat_M;

Model Arco_M;
Model Puerta_M;
Model Porticullis_M;

Skybox skybox;

//materiales
Material Material_brillante;
Material Material_opaco;


//Sphere cabeza = Sphere(0.5, 20, 20);
GLfloat deltaTime = 0.0f;
GLfloat lastTime = 0.0f;
static double limitFPS = 1.0 / 60.0;

// luz direccional
DirectionalLight mainLight;
//para declarar varias luces de tipo pointlight
PointLight pointLights[MAX_POINT_LIGHTS];
SpotLight spotLights[MAX_SPOT_LIGHTS];

// Vertex Shader
static const char* vShader = "shaders/shader_light.vert";

// Fragment Shader
static const char* fShader = "shaders/shader_light.frag";



//cálculo del promedio de las normales para sombreado de Phong
void calcAverageNormals(unsigned int* indices, unsigned int indiceCount, GLfloat* vertices, unsigned int verticeCount,
	unsigned int vLength, unsigned int normalOffset)
{
	for (size_t i = 0; i < indiceCount; i += 3)
	{
		unsigned int in0 = indices[i] * vLength;
		unsigned int in1 = indices[i + 1] * vLength;
		unsigned int in2 = indices[i + 2] * vLength;
		glm::vec3 v1(vertices[in1] - vertices[in0], vertices[in1 + 1] - vertices[in0 + 1], vertices[in1 + 2] - vertices[in0 + 2]);
		glm::vec3 v2(vertices[in2] - vertices[in0], vertices[in2 + 1] - vertices[in0 + 1], vertices[in2 + 2] - vertices[in0 + 2]);
		glm::vec3 normal = glm::cross(v1, v2);
		normal = glm::normalize(normal);

		in0 += normalOffset; in1 += normalOffset; in2 += normalOffset;
		vertices[in0] += normal.x; vertices[in0 + 1] += normal.y; vertices[in0 + 2] += normal.z;
		vertices[in1] += normal.x; vertices[in1 + 1] += normal.y; vertices[in1 + 2] += normal.z;
		vertices[in2] += normal.x; vertices[in2 + 1] += normal.y; vertices[in2 + 2] += normal.z;
	}

	for (size_t i = 0; i < verticeCount / vLength; i++)
	{
		unsigned int nOffset = i * vLength + normalOffset;
		glm::vec3 vec(vertices[nOffset], vertices[nOffset + 1], vertices[nOffset + 2]);
		vec = glm::normalize(vec);
		vertices[nOffset] = vec.x; vertices[nOffset + 1] = vec.y; vertices[nOffset + 2] = vec.z;
	}
}


void CreateObjects()
{
	unsigned int indices[] = {
		0, 3, 1,
		1, 3, 2,
		2, 3, 0,
		0, 1, 2
	};

	GLfloat vertices[] = {
		//	x      y      z			u	  v			nx	  ny    nz
			-1.0f, -1.0f, -0.6f,	0.0f, 0.0f,		0.0f, 0.0f, 0.0f,
			0.0f, -1.0f, 1.0f,		0.5f, 0.0f,		0.0f, 0.0f, 0.0f,
			1.0f, -1.0f, -0.6f,		1.0f, 0.0f,		0.0f, 0.0f, 0.0f,
			0.0f, 1.0f, 0.0f,		0.5f, 1.0f,		0.0f, 0.0f, 0.0f
	};

	unsigned int floorIndices[] = {
		0, 2, 1,
		1, 2, 3
	};

	GLfloat floorVertices[] = {
		-10.0f, 0.0f, -10.0f,	0.0f, 0.0f,	0.0f, -1.0f, 0.0f,
		10.0f, 0.0f, -10.0f,	10.0f, 0.0f,	0.0f, -1.0f, 0.0f,
		-10.0f, 0.0f, 10.0f,	0.0f, 10.0f,	0.0f, -1.0f, 0.0f,
		10.0f, 0.0f, 10.0f,	10.0f, 10.0f,	0.0f, -1.0f, 0.0f
	};
	unsigned int vegetacionIndices[] = {
	   0, 1, 2,
	   0, 2, 3,
	   4,5,6,
	   4,6,7
	};

	GLfloat vegetacionVertices[] = {
		-0.5f, -0.5f, 0.0f,	0.0f, 0.0f,	0.0f, 0.0f, 0.0f,
		0.5f, -0.5f, 0.0f,	1.0f, 0.0f,	0.0f, 0.0f, 0.0f,
		0.5f, 0.5f, 0.0f,	1.0f, 1.0f,	0.0f, 0.0f, 0.0f,
		-0.5f, 0.5f, 0.0f,	0.0f, 1.0f,	0.0f, 0.0f, 0.0f,

		0.0f, -0.5f, -0.5f,	0.0f, 0.0f,	0.0f, 0.0f, 0.0f,
		0.0f, -0.5f, 0.5f,	1.0f, 0.0f,	0.0f, 0.0f, 0.0f,
		0.0f, 0.5f, 0.5f,	1.0f, 1.0f,	0.0f, 0.0f, 0.0f,
		0.0f, 0.5f, -0.5f,	0.0f, 1.0f,	0.0f, 0.0f, 0.0f,


	};
	

	unsigned int flechaIndices[] = {
	   0, 1, 2,
	   0, 2, 3,
	};

	GLfloat flechaVertices[] = {
		-0.5f, 0.0f, 0.5f,	0.0f, 0.0f,	0.0f, -1.0f, 0.0f,
		0.5f, 0.0f, 0.5f,	1.0f, 0.0f,	0.0f, -1.0f, 0.0f,
		0.5f, 0.0f, -0.5f,	1.0f, 1.0f,	0.0f, -1.0f, 0.0f,
		-0.5f, 0.0f, -0.5f,	0.0f, 1.0f,	0.0f, -1.0f, 0.0f,

	};

	unsigned int scoreIndices[] = {
	   0, 1, 2,
	   0, 2, 3,
	};

	GLfloat scoreVertices[] = {
		-0.5f, 0.0f, 0.5f,	0.0f, 0.0f,	0.0f, -1.0f, 0.0f,
		0.5f, 0.0f, 0.5f,	1.0f, 0.0f,	0.0f, -1.0f, 0.0f,
		0.5f, 0.0f, -0.5f,	1.0f, 1.0f,	0.0f, -1.0f, 0.0f,
		-0.5f, 0.0f, -0.5f,	0.0f, 1.0f,	0.0f, -1.0f, 0.0f,

	};

	unsigned int numeroIndices[] = {
	   0, 1, 2,
	   0, 2, 3,
	};

	GLfloat numeroVertices[] = {
		-0.5f, 0.0f, 0.5f,	0.0f, 0.67f,	0.0f, -1.0f, 0.0f,
		0.5f, 0.0f, 0.5f,	0.25f, 0.67f,	0.0f, -1.0f, 0.0f,
		0.5f, 0.0f, -0.5f,	0.25f, 1.0f,	0.0f, -1.0f, 0.0f,
		-0.5f, 0.0f, -0.5f,	0.0f, 1.0f,	0.0f, -1.0f, 0.0f,

	};

	unsigned int letreroIndices[] = {
	   0, 1, 2,
	   0, 2, 3,
	};

	GLfloat letreroVertices[] = {
		-0.5f, 1.0f, 0.0f,	0.0f, 1.0f,	0.0f, 0.0f, -1.0f,
		0.5f, 1.0f, 0.0f,	0.125f, 1.0f,	0.0f, 0.0f, -1.0f,
		0.5f, 0.0f, 0.0f,	0.125f, 0.875f,	0.0f, 0.0f, -1.0f,
		-0.5f, 0.0f, 0.0f,	0.0f, 0.875f,	0.0f, 0.0f, -1.0f,
	};

	Mesh *obj1 = new Mesh();
	obj1->CreateMesh(vertices, indices, 32, 12);
	meshList.push_back(obj1);

	Mesh *obj2 = new Mesh();
	obj2->CreateMesh(vertices, indices, 32, 12);
	meshList.push_back(obj2);

	Mesh *obj3 = new Mesh();
	obj3->CreateMesh(floorVertices, floorIndices, 32, 6);
	meshList.push_back(obj3);


	Mesh* obj4 = new Mesh();
	obj4->CreateMesh(vegetacionVertices, vegetacionIndices, 64, 12);
	meshList.push_back(obj4);

	Mesh* obj5 = new Mesh();
	obj5->CreateMesh(flechaVertices, flechaIndices, 32, 6);
	meshList.push_back(obj5);

	Mesh* obj6 = new Mesh();
	obj6->CreateMesh(scoreVertices, scoreIndices, 32, 6);
	meshList.push_back(obj6); // todos los números

	Mesh* obj7 = new Mesh();
	obj7->CreateMesh(numeroVertices, numeroIndices, 32, 6);
	meshList.push_back(obj7); // solo un número

	Mesh* obj8 = new Mesh();
	obj8->CreateMesh(letreroVertices, letreroIndices, sizeof(letreroVertices) / sizeof(GLfloat), sizeof(letreroIndices) / sizeof(unsigned int));
	meshList.push_back(obj8); // solo un número

}

void CrearDado()
{
	unsigned int dado_indices[] = {
		0, 1, 2,   
		3, 4, 5,  
		6, 7, 8, 
		9, 10, 11,
		12, 13, 14,
		15, 16, 17, 
		18, 19, 20, 
		21, 22, 23  
	};

        GLfloat sin60 = 0.866025f;
        GLfloat cos60 = 0.5f;

	GLfloat dado_vertices[] = {
		// x      y      z       u     v      nx     ny     nz
		// Cara 1
		 -1.0f,  0.0f,  1.0f,   0.6834f, 0.5037f,   0.0f,  -sin60,  -cos60,
		 1.0f,  0.0f,  1.0f,   0.294f, 0.5037f,   0.0f,  -sin60,  -cos60,
		 0.0f,  1.4142f,  0.0f,   0.4887f, 0.26809f,   0.0f,  -sin60,  -cos60,

		 // Cara 7
		 1.0f,  0.0f, -1.0f,   0.10201f, 0.26809f,   -cos60, -sin60,  0.0f,
		 1.0f,  0.0f,  1.0f,   0.295f, 0.5037f,   -cos60, -sin60,  0.0f,
		 0.0f,  1.4142f,  0.0f,   0.4887f, 0.26809f,   -cos60, -sin60,  0.0f,

		 // Cara 5
		 -1.0f,  0.0f,  -1.0f,  0.10201f, 0.26809f,   0.0f,  -sin60, cos60,
		 1.0f,  0.0f,  -1.0f,   0.4887f, 0.26809f,   0.0f,  -sin60, cos60,
		 // 0.0f,  2.0f, 0.0f,   0.4887f, 0.26809f,   0.0f,  -sin60, cos60,
		 0.0f,  1.4142f, 0.0f,   0.294f, 0.035,   0.0f,  -sin60, cos60,

		 // Cara 3
		 -1.0f,  0.0f,  -1.0f,   0.878, 0.26809f,  cos60, -sin60, 0.0f,
		 -1.0f,  0.0f,  1.0f,   0.683f, 0.5037f,  cos60, -sin60, 0.0f,
		 0.0f,  1.4142f,  0.0f,   0.4887f, 0.26809f,  cos60, -sin60, 0.0f,

		// Cara 4
		 -1.0f,  0.0f,  1.0f,   0.6834f, 0.5037f,   0.0f, sin60,  -cos60,
		 1.0f,  0.0f,  1.0f,   0.2959f, 0.5037f,   0.0f,  sin60,  -cos60,
		 0.0f,  -1.4142f,  0.0f,   0.4887f, 0.7387f,   0.0f,  sin60,  -cos60,

		 // Cara 6
		 1.0f,  0.0f, -1.0f,   0.10201f, 0.73988f,   -cos60, sin60,  0.0f,
		 1.0f,  0.0f,  1.0f,   0.2959f, 0.5037f,   -cos60, sin60,  0.0f,
		 0.0f,  -1.4142f,  0.0f,   0.4887f, 0.7387f,   -cos60, sin60,  0.0f,

		 // Cara 8
		 -1.0f,  0.0f,  -1.0f,  0.2959f, 0.9735f,   0.0f,  sin60, cos60,
		 1.0f,  0.0f,  -1.0f,   0.10201f, 0.73988f,   0.0f,  sin60, cos60,
		 0.0f,  -1.4142f, 0.0f,   0.4887f, 0.7387f,   0.0f,  sin60, cos60,

		 // Cara 2
		 -1.0f,  0.0f,  -1.0f,   0.875f, 0.73789f,  cos60, sin60, 0.0f,
		 -1.0f,  0.0f,  1.0f,   0.6834f, 0.5037f,  cos60, sin60, 0.0f,
		 0.0f,  -1.4142f,  0.0f,   0.4887f, 0.7387f,  cos60, sin60, 0.0f,
	};


	Mesh* dado = new Mesh();
	dado->CreateMesh(dado_vertices, dado_indices, sizeof(dado_vertices), sizeof(dado_indices));
	meshList.push_back(dado);
}


void CreateShaders()
{
	Shader *shader1 = new Shader();
	shader1->CreateFromFiles(vShader, fShader);
	shaderList.push_back(*shader1);
}




int main()
{
	mainWindow = Window(1366, 768); // 1280, 1024 or 1024, 768
	mainWindow.Initialise();

	CreateObjects();
	CrearDado();
	CreateShaders();

        srand(time(0));

	camera = Camera(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), -60.0f, 0.0f, 0.5f, 0.5f);

	brickTexture = Texture("Textures/brick.png");
	brickTexture.LoadTextureA();
	dirtTexture = Texture("Textures/dirt.png");
	dirtTexture.LoadTextureA();
	plainTexture = Texture("Textures/plain.png");
	plainTexture.LoadTextureA();
	pisoTexture = Texture("Textures/piso.tga");
	pisoTexture.LoadTextureA();
	letreroTexture = Texture("Textures/fuente-limpio.png");
	letreroTexture.LoadTextureA();


	Kitt_M = Model();
	Kitt_M.LoadModel("Models/kitt_optimizado.obj");
	Llanta_M = Model();
	Llanta_M.LoadModel("Models/llanta_optimizada.obj");
	Dragon_M = Model();
	Dragon_M.LoadModel("Models/dragon-cuerpo.obj");
	Dragon_Ala_Der_M = Model();
	Dragon_Ala_Der_M.LoadModel("Models/ala-derecha.obj");
	Dragon_Ala_Izq_M = Model();
	Dragon_Ala_Izq_M.LoadModel("Models/ala-izquierda.obj");

	Arco_M = Model();
	Arco_M.LoadModel("Models/puerta-arco.obj");
	Puerta_M = Model();
	Puerta_M.LoadModel("Models/puerta.obj");
	Porticullis_M = Model();
	Porticullis_M.LoadModel("Models/porticullis.obj");

	dadoTexture = Texture("Textures/dado-8-caras.png");
	dadoTexture.LoadTextureA();

	std::vector<std::string> skyboxFaces;
	skyboxFaces.push_back("Textures/Skybox/cupertin-lake_rt.tga");
	skyboxFaces.push_back("Textures/Skybox/cupertin-lake_lf.tga");
	skyboxFaces.push_back("Textures/Skybox/cupertin-lake_dn.tga");
	skyboxFaces.push_back("Textures/Skybox/cupertin-lake_up.tga");
	skyboxFaces.push_back("Textures/Skybox/cupertin-lake_bk.tga");
	skyboxFaces.push_back("Textures/Skybox/cupertin-lake_ft.tga");

	skybox = Skybox(skyboxFaces);

	Material_brillante = Material(4.0f, 256);
	Material_opaco = Material(0.3f, 4);


	//luz direccional, sólo 1 y siempre debe de existir
	mainLight = DirectionalLight(1.0f, 1.0f, 1.0f,
		0.3f, 0.3f,
		0.0f, 0.0f, -1.0f);
	//contador de luces puntuales
	unsigned int pointLightCount = 0;
	//Declaración de primer luz puntual
	pointLights[0] = PointLight(1.0f, 0.0f, 0.0f,
		0.0f, 1.0f,
		0.0f, 2.5f, 1.5f,
		0.3f, 0.2f, 0.1f);
	pointLightCount++;

	unsigned int spotLightCount = 0;
	//linterna
	spotLights[0] = SpotLight(1.0f, 1.0f, 1.0f,
		0.0f, 2.0f,
		0.0f, 0.0f, 0.0f,
		0.0f, -1.0f, 0.0f,
		1.0f, 0.0f, 0.0f,
		5.0f);
	spotLightCount++;

	//luz fija
	spotLights[1] = SpotLight(0.0f, 0.0f, 1.0f,
		1.0f, 2.0f,
		5.0f, 10.0f, 0.0f,
		0.0f, -5.0f, 0.0f,
		1.0f, 0.0f, 0.0f,
		15.0f);
	spotLightCount++;



	GLuint uniformProjection = 0, uniformModel = 0, uniformView = 0, uniformEyePosition = 0,
		uniformSpecularIntensity = 0, uniformShininess = 0, uniformTextureOffset=0;
	GLuint uniformColor = 0;
	glm::mat4 projection = glm::perspective(45.0f, (GLfloat)mainWindow.getBufferWidth() / mainWindow.getBufferHeight(), 0.1f, 1000.0f);
	
	movCoche = 0.0f;
	movOffset = 0.5f;
	rotllanta = 0.0f;
	rotllantaOffset = 10.0f;
	avanza = true;
	bool dragonAvanza = true;

        int contadorNum = 0;
	bool esUno = true;

	glm::vec3 lowerLight(0.0f,0.0f,0.0f);

	glm::mat4 model(1.0);
	glm::mat4 modelaux(1.0);
	glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f);
	glm::vec2 toffset = glm::vec2(0.0f, 0.0f);
	GLfloat lastLetrero = glfwGetTime();

	int indiceLetrero = 0;
        char letreroTexto[] = " PROYECTO CGEIHC ";
	glm::vec4 dir = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
	glm::mat4 rotDado = glm::mat4(1.0f);
	int contadorGiros = 0;
	GLfloat timeSinceStatic = glfwGetTime();
	int ultimoRandom = 0;
	int r = 0;

	////Loop mientras no se cierra la ventana
	while (!mainWindow.getShouldClose())
	{
		GLfloat now = glfwGetTime();
		GLfloat dt = now - lastTime;
		deltaTime = dt;
		deltaTime += (now - lastTime) / limitFPS;
		lastTime = now;

		mainWindow.UpdatePos(dt);

	

		//Recibir eventos del usuario
		glfwPollEvents();
		camera.keyControl(mainWindow.getsKeys(), deltaTime);
		camera.mouseControl(mainWindow.getXChange(), mainWindow.getYChange());

		// Clear the window
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		skybox.DrawSkybox(camera.calculateViewMatrix(), projection);
		shaderList[0].UseShader();
		uniformModel = shaderList[0].GetModelLocation();
		uniformProjection = shaderList[0].GetProjectionLocation();
		uniformView = shaderList[0].GetViewLocation();
		uniformEyePosition = shaderList[0].GetEyePositionLocation();
		uniformColor = shaderList[0].getColorLocation();
		uniformTextureOffset = shaderList[0].getOffsetLocation(); // para la textura con movimiento

		//información en el shader de intensidad especular y brillo
		uniformSpecularIntensity = shaderList[0].GetSpecularIntensityLocation();
		uniformShininess = shaderList[0].GetShininessLocation();

		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(camera.calculateViewMatrix()));
		glUniform3f(uniformEyePosition, camera.getCameraPosition().x, camera.getCameraPosition().y, camera.getCameraPosition().z);

		// luz ligada a la cámara de tipo flash
		lowerLight = camera.getCameraPosition();
		lowerLight.y -= 0.3f;
		spotLights[0].SetFlash(lowerLight, camera.getCameraDirection());

		//información al shader de fuentes de iluminación
		shaderList[0].SetDirectionalLight(&mainLight);
		shaderList[0].SetPointLights(pointLights, pointLightCount);
		shaderList[0].SetSpotLights(spotLights, spotLightCount);


		//Reinicializando variables cada ciclo de reloj
		model= glm::mat4(1.0);
		modelaux= glm::mat4(1.0);
		color = glm::vec3(1.0f, 1.0f, 1.0f);
		toffset = glm::vec2(0.0f, 0.0f);
		
		glUniform2fv(uniformTextureOffset, 1, glm::value_ptr(toffset));
		model = glm::mat4(1.0);
		model = glm::translate(model, glm::vec3(0.0f, -2.0f, 0.0f));
		model = glm::scale(model, glm::vec3(30.0f, 1.0f, 30.0f));
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
		glUniform3fv(uniformColor, 1, glm::value_ptr(color));
		glUniform2fv(uniformTextureOffset, 1, glm::value_ptr(toffset));
		pisoTexture.UseTexture();
		Material_opaco.UseMaterial(uniformSpecularIntensity, uniformShininess);

		meshList[2]->RenderMesh();




		model = glm::mat4(1.0);
		model = glm::translate(model, glm::vec3(0.0f, -2.0f, -4.0f));
		modelaux = model;
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
		color = glm::vec3(1.0f, 1.0f, 1.0f);
		glUniform3fv(uniformColor, 1, glm::value_ptr(color));
		Arco_M.RenderModel();

		model = modelaux;
		model = glm::translate(model, glm::vec3(-1.39f, 0.0f, 0.0));
		model = glm::rotate(model, glm::radians(mainWindow.getarticulacion6()), glm::vec3(0.0f, 1.0f, 0.0f));
		glUniform3fv(uniformColor, 1, glm::value_ptr(color));
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
		Puerta_M.RenderModel();

		model = modelaux;
		model = glm::translate(model, mainWindow.getDeslizPos());
		glUniform3fv(uniformColor, 1, glm::value_ptr(color));
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
		Porticullis_M.RenderModel();


		int numpapus = 9;
		GLfloat angdif = 15.0f;
                for (int i = 0; i < numpapus; i++) {
			model = modelaux;
			model = glm::translate(model, glm::vec3(0.0f, 6.2f, 0.5025f));
			GLfloat angulo = (angdif * (numpapus/2)) - angdif * i;
			angulo += angdif * (glfwGetTime() - lastLetrero) / 0.25 - angdif;
			model = glm::rotate(model, glm::radians(angulo), glm::vec3(0.0f, 0.0f, 1.0f));
			model = glm::translate(model, glm::vec3(0.0f, 1.875f, 0.0f));
			model = glm::scale(model, glm::vec3(0.5f, 0.5f, 0.5f));

			int ind = (indiceLetrero + i) % strlen(letreroTexto);
			toffsetnumerou = 0.125f * ((letreroTexto[ind] - 'A') % 8);
			toffsetnumerov = 1 - 0.125f * ((letreroTexto[ind] - 'A') / 8);
			toffset = glm::vec2(toffsetnumerou, toffsetnumerov);

			glUniform2fv(uniformTextureOffset, 1, glm::value_ptr(toffset));
			glUniform3fv(uniformColor, 1, glm::value_ptr(color));
			glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
			letreroTexture.UseTexture();
			meshList[7]->RenderMesh();
		}
                if (glfwGetTime() - lastLetrero > 0.25f) {
			indiceLetrero = (indiceLetrero + 1) % strlen(letreroTexto);
			lastLetrero = glfwGetTime();
		}


                // Dibujando el dado
		toffset = glm::vec2(0.0f);

		model = glm::mat4(1.0);
		glm::vec3 pos = glm::vec3(-10.5f, -2.0f + 0.81649f, -10.0f);
		model = glm::translate(model, pos + mainWindow.getDadoPos());
		if (mainWindow.getAnimandoDado()) {

			if (mainWindow.getDadoAng() >= glm::radians(70.5287f)) {
				while (r == ultimoRandom) {
					r = rand() % 3;
				}
				ultimoRandom = r;

				GLfloat rotAng = r * 120.0f;
				glm::mat4 rot = glm::rotate(glm::mat4(1.0f), glm::radians(rotAng), glm::vec3(0.0f, 1.0f, 0.0f));
				if (contadorGiros % 2 == 0) {
					dir = rot * glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);
				} else {
					dir = rot * glm::vec4(0.0f, 0.0f, -1.0f, 1.0f);
				}
				mainWindow.UpdateDadoDir(dir);
				contadorGiros++;
				timeSinceStatic = 0.0f;
			}
			timeSinceStatic += dt;

			mainWindow.UpdateDado(dt);
		}

		model = model * mainWindow.getDadoMat();
		model = glm::rotate(model, glm::atan(1.4142f), glm::vec3(0.0f, 0.0f, 1.0f));
		glUniform2fv(uniformTextureOffset, 1, glm::value_ptr(toffset));
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
		dadoTexture.UseTexture();
		meshList[8]->RenderMesh();


		glUseProgram(0);

		mainWindow.swapBuffers();
	}

	return 0;
}
