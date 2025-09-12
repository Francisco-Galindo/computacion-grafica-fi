//práctica 3: Modelado Geométrico y Cámara Sintética.
#include <iostream>
#include <stdio.h>
#include <string.h>
#include<cmath>
#include<vector>
#include <glew.h>
#include <glfw3.h>
//glm
// #include<glm.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/matrix_projection.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/random.hpp>
//clases para dar orden y limpieza al còdigo
#include"Mesh.h"
#include"Shader.h"
#include"Sphere.h"
#include"Window.h"
#include"Camera.h"
//tecla E: Rotar sobre el eje X
//tecla R: Rotar sobre el eje Y
//tecla T: Rotar sobre el eje Z


using std::vector;

//Dimensiones de la ventana
const float toRadians = 3.14159265f/180.0; //grados a radianes
const float PI = 3.14159265f;
GLfloat deltaTime = 0.0f;
GLfloat lastTime = 0.0f;
static double limitFPS = 1.0 / 60.0;
Camera camera;
Window mainWindow;
vector<Mesh*> meshList;
vector<MeshColor*> meshColorList;
vector<Shader>shaderList;
//Vertex Shader
static const char* vShader = "shaders/shader.vert";
static const char* fShader = "shaders/shader.frag";
static const char* vShaderColor = "shaders/shadercolor.vert";
Sphere sp = Sphere(1.0, 20, 20); //recibe radio, slices, stacks

glm::vec4 pyr_vertices[4];
GLfloat pyr_face_vertices[72];
unsigned int pyr_indices[] = {
	0, 1, 2,
	0, 1, 3,

	1, 2, 3,
	0, 2, 3
};


void CrearCubo()
{
	unsigned int cubo_indices[] = {
		// front
		0, 1, 2,
		2, 3, 0,
		// right
		1, 5, 6,
		6, 2, 1,
		// back
		7, 6, 5,
		5, 4, 7,
		// left
		4, 0, 3,
		3, 7, 4,
		// bottom
		4, 5, 1,
		1, 0, 4,
		// top
		3, 2, 6,
		6, 7, 3
	};

	GLfloat cubo_vertices[] = {
		// front
		-0.5f, -0.5f,  0.5f,
		0.5f, -0.5f,  0.5f,
		0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f,  0.5f,
		// back
		-0.5f, -0.5f, -0.5f,
		0.5f, -0.5f, -0.5f,
		0.5f,  0.5f, -0.5f,
		-0.5f,  0.5f, -0.5f
	};
	Mesh* cubo = new Mesh();
	cubo->CreateMesh(cubo_vertices, cubo_indices, 24, 36);
	meshList.push_back(cubo);
}


// Pirámide triangular regular
void CrearPiramideTriangular()
{
	GLfloat vertices_piramide_triangular[] = {
		pyr_vertices[0].x,
		pyr_vertices[0].y,
		pyr_vertices[0].z,

		pyr_vertices[1].x,
		pyr_vertices[1].y,
		pyr_vertices[1].z,

		pyr_vertices[2].x,
		pyr_vertices[2].y,
		pyr_vertices[2].z,

		pyr_vertices[3].x,
		pyr_vertices[3].y,
		pyr_vertices[3].z,
	};
	Mesh* obj1 = new Mesh();
	obj1->CreateMesh(vertices_piramide_triangular, pyr_indices, 12, 12);
	meshList.push_back(obj1);

}


void CreaVerticesPiramide(float factor)
{
	// La distancia desde el centro de un triángulo equilátero y
	// los vértices es de ~ 0.57735
	glm::vec4 triangle_vertex = glm::vec4(0.0f, 0.0f, -1.0f * 0.57735 * factor, 1.0f);

	pyr_vertices[0].x = triangle_vertex.x;
	pyr_vertices[0].y = triangle_vertex.y;
	pyr_vertices[0].z = triangle_vertex.z;

	// Gira 120 grados alrededor del eje Y para generar el
	// triángulo equilatero
	glm::mat4 rotation_trans = glm::mat4(1.0);
	rotation_trans = glm::rotate(rotation_trans, glm::radians(120.0f), glm::vec3(0.0f, 1.0f, 0.0f));

	triangle_vertex = rotation_trans * triangle_vertex;
	pyr_vertices[1].x = triangle_vertex.x;
	pyr_vertices[1].y = triangle_vertex.y;
	pyr_vertices[1].z = triangle_vertex.z;

	triangle_vertex = rotation_trans * triangle_vertex;
	pyr_vertices[2].x = triangle_vertex.x;
	pyr_vertices[2].y = triangle_vertex.y;
	pyr_vertices[2].z = triangle_vertex.z;

	pyr_vertices[3].x = 0;
	pyr_vertices[3].y = 0.75f * factor;
	pyr_vertices[3].z = 0;
}


void creaCarasPiramide(glm::vec3 *colors)
{
	int idx = 0;
        for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 3; j++) {
			glm::vec3 v_a = pyr_vertices[pyr_indices[i*3 + j]];
			glm::vec3 v_b;
			glm::vec3 v_c;
			glm::vec3 v_dir;
			glm::vec3 v;

                        switch (j) {
			case 0:
				v_b = pyr_vertices[pyr_indices[i*3 + 1]];
				v_c = pyr_vertices[pyr_indices[i*3 + 2]];
				break;
			case 1:
				v_b = pyr_vertices[pyr_indices[i*3 + 0]];
				v_c = pyr_vertices[pyr_indices[i*3 + 2]];
				break;
			case 2:
				v_b = pyr_vertices[pyr_indices[i*3 + 0]];
				v_c = pyr_vertices[pyr_indices[i*3 + 1]];
				break;
			}

			v_dir = (v_b - v_a) + (v_c - v_a);
			v_dir = glm::normalize(v_dir) * 0.1875f;
			v = v_a + v_dir;

                        if (i == 0) {
				v.y -= 0.01;
			}

			pyr_face_vertices[idx++] = v.x;
			pyr_face_vertices[idx++] = v.y;
			pyr_face_vertices[idx++] = v.z;
			pyr_face_vertices[idx++] = colors[i].x;
			pyr_face_vertices[idx++] = colors[i].y;
			pyr_face_vertices[idx++] = colors[i].z;
		}
	}

	MeshColor *pyramid = new MeshColor();
	pyramid->CreateMeshColor(pyr_face_vertices, sizeof(pyr_face_vertices) / sizeof(GLfloat));
	meshColorList.push_back(pyramid);
}


void CreateShaders()
{
	Shader *shader1 = new Shader();
	shader1->CreateFromFiles(vShader, fShader);
	shaderList.push_back(*shader1);

	Shader* shader2 = new Shader();
	shader2->CreateFromFiles(vShaderColor, fShader);
	shaderList.push_back(*shader2);
}


int main()
{
	mainWindow = Window(960, 720);
	mainWindow.Initialise();
	//Cilindro y cono reciben resolución (slices, rebanadas) y Radio de circunferencia de la base y tapa

	CrearCubo();//índice 0 en MeshList

	CreaVerticesPiramide(1.0);
	CrearPiramideTriangular();//índice 1 en MeshList

	CreaVerticesPiramide(1.01);

        glm::vec3 colors[4] = {
		glm::vec3(0.0f, 0.0f, 1.0f),
		glm::vec3(0.0f, 1.0f, 0.0f),
		glm::vec3(1.0f, 0.0f, 0.0f),
		glm::vec3(1.0f, 1.0f, 0.0f)
	};          
	creaCarasPiramide(colors);
        glm::vec3 colors2[4] = {
		glm::vec3(1.0f, 1.0f, 0.0f),
		glm::vec3(0.0f, 0.0f, 1.0f),
		glm::vec3(1.0f, 0.0f, 0.0f),
		glm::vec3(1.0f, 1.0f, 0.0f)
	};          
	creaCarasPiramide(colors2);
        glm::vec3 colors3[4] = {
		glm::vec3(0.0f, 1.0f, 0.0f),
		glm::vec3(0.0f, 1.0f, 0.0f),
		glm::vec3(0.0f, 0.0f, 1.0f),
		glm::vec3(1.0f, 1.0f, 0.0f)
	};          
	creaCarasPiramide(colors3);
        glm::vec3 colors4[4] = {
		glm::vec3(1.0f, 0.0f, 0.0f),
		glm::vec3(1.0f, 0.0f, 0.0f),
		glm::vec3(0.0f, 1.0f, 0.0f),
		glm::vec3(0.0f, 0.0f, 1.0f)
	};          
	creaCarasPiramide(colors4);

	CreateShaders();
	
	

	/*Cámara se usa el comando: glm::lookAt(vector de posición, vector de orientación, vector up));
	En la clase Camera se reciben 5 datos:
	glm::vec3 vector de posición,
	glm::vec3 vector up,
	GlFloat yaw rotación para girar hacia la derecha e izquierda
	GlFloat pitch rotación para inclinar hacia arriba y abajo
	GlFloat velocidad de desplazamiento,
	GlFloat velocidad de vuelta o de giro
	Se usa el Mouse y las teclas WASD y su posición inicial está en 0,0,1 y ve hacia 0,0,-1.
	*/

	camera = Camera(glm::vec3(5.0f, 0.0f, 4.0f), glm::vec3(0.0f, 1.0f, 0.0f), -90.0f, 0.0f, 0.3f, 0.7f);

	
	GLuint uniformProjection = 0;
	GLuint uniformModel = 0;
	GLuint uniformView = 0;
	GLuint uniformColor = 0;
	glm::mat4 projection = glm::perspective(glm::radians(60.0f)	,mainWindow.getBufferWidth() / mainWindow.getBufferHeight(), 0.1f, 100.0f);
	//glm::mat4 projection = glm::ortho(-1, 1, -1, 1, 1, 10);
	
	glm::mat4 model(1.0);//Inicializar matriz de Modelo 4x4

	float aa = 0.0f;
	glm::vec3 color = glm::vec3(0.0f,0.0f,0.0f); //inicializar Color para enviar a variable Uniform;

	while (!mainWindow.getShouldClose())
	{
		
		GLfloat now = glfwGetTime();
		deltaTime = now - lastTime;
		deltaTime += (now - lastTime) / limitFPS;
		lastTime = now;
		//Recibir eventos del usuario
		glfwPollEvents();
		//Cámara
		camera.keyControl(mainWindow.getsKeys(), deltaTime);
		camera.mouseControl(mainWindow.getXChange(), mainWindow.getYChange());

		//Limpiar la ventana
		glClearColor(0.25f, 0.25f, 0.25f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); //Se agrega limpiar el buffer de profundidad
		shaderList[0].useShader();
		uniformModel = shaderList[0].getModelLocation();
		uniformProjection = shaderList[0].getProjectLocation();
		uniformView = shaderList[0].getViewLocation();
		uniformColor = shaderList[0].getColorLocation();
		
		model = glm::mat4(1.0);
		model = glm::rotate(model, glm::radians(mainWindow.getrotax()), glm::vec3(1.0f, 0.0f, 0.0f));
		model = glm::rotate(model, glm::radians(mainWindow.getrotay()), glm::vec3(0.0f, 1.0f, 0.0f));  //al presionar la tecla Y se rota sobre el eje y
		model = glm::rotate(model, glm::radians(mainWindow.getrotaz()), glm::vec3(0.0f, 0.0f, 1.0f));
		model = glm::translate(model, glm::vec3(0.0f, -11.0f / 72.0f, 0.0f));
		model = glm::scale(model, glm::vec3(2.99f, 2.99f, 2.99f));
		glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));		
		//la línea de proyección solo se manda una vez a menos que en tiempo de ejecución
		//se programe cambio entre proyección ortogonal y perspectiva
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(camera.calculateViewMatrix()));
		color = glm::vec3(0.0f, 0.0f, 0.0f);
		glUniform3fv(uniformColor, 1, glm::value_ptr(color)); //para cambiar el color del objetos
		meshList[1]->RenderMesh(); //dibuja cubo y pirámide triangular
		// meshList[2]->RenderMeshGeometry(); //dibuja las figuras geométricas cilindro, cono, pirámide base cuadrangular
		// sp.render(); //dibuja esfera
		
		glBindVertexArray(0);
		
		shaderList[1].useShader();
		uniformModel = shaderList[1].getModelLocation();
		uniformProjection = shaderList[1].getProjectLocation();
		uniformView = shaderList[1].getViewLocation();
		glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(camera.calculateViewMatrix()));

                for (int i = 0; i < 3; i++) {
			glm::vec3 v = glm::vec3(1.0f, 0.0f, 0.0f);
			for (int j = 0; j < 3 - i; j++) {
				glm::vec3 orig = glm::vec3(0.5f * (float)j + 0.5f * (float)i,
							   0.75f * (float)i,
							   -0.86602f * (float) j - 0.2886f * (float) i);
				orig -= glm::vec3(1.0f, 11.0f / 72, -0.5773f);
				for (int k = 0; k < 3 - i - j; k++) {

					model = glm::mat4(1.0);
					model = glm::rotate(model, glm::radians(mainWindow.getrotax()), glm::vec3(1.0f, 0.0f, 0.0f));
					model = glm::rotate(model, glm::radians(mainWindow.getrotay()), glm::vec3(0.0f, 1.0f, 0.0f));
					model = glm::rotate(model, glm::radians(mainWindow.getrotaz()), glm::vec3(0.0f, 0.0f, 1.0f));
					model = glm::translate(model, orig + v * (float) k);
					glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));		

					meshColorList[0]->RenderMeshColor();
				}


			}
		}

		glm::vec4 v = glm::vec4(0.0f, -11.0f / 72.0f, -0.5773f, 1.0f);
		glm::mat4 r = glm::mat4(1.0f);
		r = glm::rotate(r, glm::radians(120.0f), glm::vec3(0.0f, 1.0f, 0.0f));

                for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 3; j++) {

				model = glm::mat4(1.0);
				model = glm::rotate(model, glm::radians(mainWindow.getrotax()), glm::vec3(1.0f, 0.0f, 0.0f));
				model = glm::rotate(model, glm::radians(mainWindow.getrotay()), glm::vec3(0.0f, 1.0f, 0.0f));
				model = glm::rotate(model, glm::radians(mainWindow.getrotaz()), glm::vec3(0.0f, 0.0f, 1.0f));

				if (i > 0) {
					model = glm::rotate(model, glm::radians(120.0f*i), glm::vec3(0.0f, 1.0f, 0.0f));
					model = glm::translate(model, glm::vec3(0.0f, 0.577f, 0.45f));
					model = glm::rotate(model, glm::radians(-112.0f), glm::vec3(1.0f, 0.0f, 0.0f));
					model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));
				}

				glm::vec3 v3 = glm::vec3(v.x, v.y, v.z);
				model = glm::translate(model, v3);

				v = r * v;


				model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));

				glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));		

				meshColorList[i]->RenderMeshColor();


				glm::vec3 v;

			}
		}

		glUseProgram(0);
		mainWindow.swapBuffers();
	}
	return 0;
}

		
