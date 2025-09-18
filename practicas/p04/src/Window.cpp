#include "Window.h"
#include "glm/common.hpp"
#include <stdio.h>

Window::Window()
{
	width = 800;
	height = 600;
	for (size_t i = 0; i < 1024; i++)
	{
		keys[i] = 0;
	}
}
Window::Window(GLint windowWidth, GLint windowHeight)
{
	width = windowWidth;
	height = windowHeight;
	rotax = 0.0f;
	rotay = 0.0f;
	rotaz = 0.0f;
	articulacion1 = 0.0f;
	articulacion2 = 0.0f;
	articulacion3 = 0.0f;
	articulacion4 = 0.0f;
	articulacion5 = 0.0f;
	articulacion6 = 0.0f;
	angcola = 0.0f;
	angmandi = 0.0f;
	angpata1 = 0.0f;
	angpata2 = 0.0f;
	angpata3 = 0.0f;
	angpata4 = 0.0f;
	angpata5 = 0.0f;
	angpata6 = 0.0f;
	angpata7 = 0.0f;
	angpata8 = 0.0f;
	
	for (size_t i = 0; i < 1024; i++)
	{
		keys[i] = 0;
	}
}
int Window::Initialise()
{
	//Inicialización de GLFW
	if (!glfwInit())
	{
		printf("Falló inicializar GLFW");
		glfwTerminate();
		return 1;
	}
	//Asignando variables de GLFW y propiedades de ventana
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	//para solo usar el core profile de OpenGL y no tener retrocompatibilidad
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	//CREAR VENTANA
	mainWindow = glfwCreateWindow(width, height, "Practica XX: Nombre de la práctica", NULL, NULL);

	if (!mainWindow)
	{
		printf("Fallo en crearse la ventana con GLFW");
		glfwTerminate();
		return 1;
	}
	//Obtener tamaño de Buffer
	glfwGetFramebufferSize(mainWindow, &bufferWidth, &bufferHeight);

	//asignar el contexto
	glfwMakeContextCurrent(mainWindow);

	//MANEJAR TECLADO y MOUSE
	createCallbacks();


	//permitir nuevas extensiones
	glewExperimental = GL_TRUE;

	if (glewInit() != GLEW_OK)
	{
		printf("Falló inicialización de GLEW");
		glfwDestroyWindow(mainWindow);
		glfwTerminate();
		return 1;
	}

	glEnable(GL_DEPTH_TEST); //HABILITAR BUFFER DE PROFUNDIDAD
							 // Asignar valores de la ventana y coordenadas
							 
							 //Asignar Viewport
	glViewport(0, 0, bufferWidth, bufferHeight);
	//Callback para detectar que se está usando la ventana
	glfwSetWindowUserPointer(mainWindow, this);

        return 0;
}

void Window::createCallbacks()
{
	glfwSetKeyCallback(mainWindow, ManejaTeclado);
	glfwSetCursorPosCallback(mainWindow, ManejaMouse);
}

GLfloat Window::getXChange()
{
	GLfloat theChange = xChange;
	xChange = 0.0f;
	return theChange;
}

GLfloat Window::getYChange()
{
	GLfloat theChange = yChange;
	yChange = 0.0f;
	return theChange;
}

void Window::UpdateAngles(float dt)
{
	if (muevecola) {
		angcola += dt;
		articulacion4 = 15 * sin(2*angcola);
		articulacion1 = 15 * sin(2*angcola - 3.1415 / 5);
		articulacion2 = 30 * sin(2*angcola - 2 * 3.1415 / 5);
		articulacion3 = 30 * sin(2*angcola - 3 * 3.1415 / 5);
	}

	if (muevemandibula) {
		angmandi += dt;
		articulacion5 = 15 * sin(2*angmandi) + 15;
	}

        if (muevepatatrasizq1) {
		angpata1 += dt;
		articulacion7 = 15 * sin(2*angpata1);
	}
        if (muevepatatrasizq2) {
		angpata2 += dt;
		articulacion8 = 30 * sin(2*angpata2);
	}
        if (muevepatatrasder1) {
		angpata3 += dt;
		articulacion9 = 15 * sin(2*angpata3);
	}
        if (muevepatatrasder2) {
		angpata4 += dt;
		articulacion10 = 30 * sin(2*angpata4);
	}
        if (muevepatadelizq1) {
		angpata5 += dt;
		articulacion11 = 15 * sin(2*angpata5);
	}
        if (muevepatadelizq2) {
		angpata6 += dt;
		articulacion12 = 30 * sin(2*angpata6);
	}
        if (muevepatadelder1) {
		angpata7 += dt;
		articulacion13 = 15 * sin(2*angpata7);
	}
        if (muevepatadelder2) {
		angpata8 += dt;
		articulacion14 = 30 * sin(2*angpata8);
	}
}

void Window::ManejaTeclado(GLFWwindow* window, int key, int code, int action, int mode)
{
	Window* theWindow = static_cast<Window*>(glfwGetWindowUserPointer(window));

	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, GL_TRUE);
	}

	
	if (key == GLFW_KEY_E) {
		theWindow->rotax += 10.0;
	}
	if (key == GLFW_KEY_R) {
		theWindow->rotay += 10.0; //rotar sobre el eje y 10 grados
	}
	if (key == GLFW_KEY_T) {
		theWindow->rotaz += 10.0;
	}

	theWindow->muevecola = key == GLFW_KEY_F;
	theWindow->muevemandibula = key == GLFW_KEY_G;

	theWindow->muevepatatrasizq1 = key == GLFW_KEY_H;
	theWindow->muevepatatrasizq2 = key == GLFW_KEY_Y;
	theWindow->muevepatatrasder1 = key == GLFW_KEY_J;
	theWindow->muevepatatrasder2 = key == GLFW_KEY_U;
	theWindow->muevepatadelizq1 = key == GLFW_KEY_K;
	theWindow->muevepatadelizq2 = key == GLFW_KEY_I;
	theWindow->muevepatadelder1 = key == GLFW_KEY_L;
	theWindow->muevepatadelder2 = key == GLFW_KEY_O;


	if (key == GLFW_KEY_D && action == GLFW_PRESS) {
		const char* key_name = glfwGetKeyName(GLFW_KEY_D, 0);
		//printf("se presiono la tecla: %s\n",key_name);
	}

	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
		{
			theWindow->keys[key] = true;
			//printf("se presiono la tecla %d'\n", key);
		}
		else if (action == GLFW_RELEASE)
		{
			theWindow->keys[key] = false;
			//printf("se solto la tecla %d'\n", key);
		}
	}
}

void Window::ManejaMouse(GLFWwindow* window, double xPos, double yPos)
{
	Window* theWindow = static_cast<Window*>(glfwGetWindowUserPointer(window));

	if (theWindow->mouseFirstMoved)
	{
		theWindow->lastX = xPos;
		theWindow->lastY = yPos;
		theWindow->mouseFirstMoved = false;
	}

	theWindow->xChange = xPos - theWindow->lastX;
	theWindow->yChange = theWindow->lastY - yPos;

	theWindow->lastX = xPos;
	theWindow->lastY = yPos;
}


Window::~Window()
{
	glfwDestroyWindow(mainWindow);
	glfwTerminate();

}
