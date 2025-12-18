#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>	
#include <iostream>


// The function declaration allows other files (like main.cpp) to call SetupTriangle()
void SetupTriangle();

int SetupWindow();

// Use 'extern' to declare the global IDs. This tells the compiler that these variables 
// are defined (memory allocated) in another file (renderer_setup.cpp).
extern unsigned int triangleVAO;
extern unsigned int triangleVBO;