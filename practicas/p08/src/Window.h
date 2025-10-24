#pragma once
#include<stdio.h>
#include<GL/glew.h>
#include<GLFW/glfw3.h>

class Window
{
public:
	Window();
	Window(GLint windowWidth, GLint windowHeight);
	int Initialise();
	GLfloat getBufferWidth() { return bufferWidth; }
	GLfloat getBufferHeight() { return bufferHeight; }
	bool getShouldClose() {
		return  glfwWindowShouldClose(mainWindow);}
	bool* getsKeys() { return keys; }
	GLfloat getXChange();
	GLfloat getYChange();
	void swapBuffers() { return glfwSwapBuffers(mainWindow); }
	GLfloat getrotay() { return rotay; }
	GLfloat getrotax() { return rotax; }
	GLfloat getrotaz() { return rotaz; }
	GLfloat getarticulacion1() { return articulacion1; }
	GLfloat getarticulacion2() { return articulacion2; }
	GLfloat getarticulacion3() { return articulacion3; }
	GLfloat getarticulacion4() { return articulacion4; }
	GLfloat getarticulacion5() { return articulacion5; }
	GLfloat getCarPos() { return carPos; }
	GLfloat getBlackHawkPos() { return blackHawkPos; }
	void UpdateAngles(float dt);
	void UpdatePos(float dt);
	bool getPrendeLuzLinterna() { return prendeLuzLinterna; }
	bool getPrendeLuzEnfrente() { return prendeLuzEnfrente; }
	bool getPrendeLuzAtras() { return prendeLuzAtras; }
	bool getPrendeDiablo() { return prendeDiablo; }
	bool getPrendePoste() { return prendePoste; }
	bool getPrendeLuzCofre() { return articulacion5 != 0.0f; }

	~Window();
private: 
	GLFWwindow *mainWindow;
	GLint width, height;
	GLfloat carPos, blackHawkPos, carVel, blackHawkVel, maxvel;
	GLfloat rotax,rotay,rotaz, articulacion1, articulacion2, articulacion3, articulacion4, articulacion5;
	GLfloat angparam;
	bool keys[1024];
	bool prendeLuzLinterna, prendeLuzEnfrente, prendeLuzAtras, prendeLuz, prendeDiablo, prendePoste;
	GLint bufferWidth, bufferHeight;
	GLfloat lastX;
	GLfloat lastY;
	GLfloat xChange;
	GLfloat yChange;
	bool mouseFirstMoved;
	void createCallbacks();
	static void ManejaTeclado(GLFWwindow* window, int key, int code, int action, int mode);
	static void ManejaMouse(GLFWwindow* window, double xPos, double yPos);
};
