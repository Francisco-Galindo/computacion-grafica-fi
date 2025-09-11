CPPFLAGS=-lglfw -lGL -lGLEW -lpthread -lXi -ldl -lm 
INC=-Iinclude

%: %.cpp
	g++ $(CPPFLAGS) $(INC) $< Shader.cpp Mesh.cpp Window.cpp Camera.cpp Sphere.cpp definition.h -o $@.out

%: %.c
	cc $(CPPFLAGS) $(INC) $< -o $@.out

