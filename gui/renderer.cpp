#include "renderer.h"


// Global IDs for the objects we create
unsigned int triangleVAO;
unsigned int triangleVBO;

// --- VERTEX DATA ---
// Position data for a triangle (X, Y)
// Normalized Device Coordinates (NDC) range from -1.0 to 1.0
float vertices[] = {
    // Coords (X, Y)
    -0.5f, -0.5f, // Bottom Left
     0.5f, -0.5f, // Bottom Right
     0.0f,  0.5f  // Top Center
};

void SetupTriangle() {
    // 1. Create a VAO (Vertex Array Object)
    // This object stores the configuration of the VBO
    glGenVertexArrays(1, &triangleVAO);
    glBindVertexArray(triangleVAO);

    // 2. Create a VBO (Vertex Buffer Object)
    // This object stores the actual vertex data
    glGenBuffers(1, &triangleVBO);

    // Bind the VBO to make it the active buffer
    glBindBuffer(GL_ARRAY_BUFFER, triangleVBO);

    // Copy the vertex data into the VBO's memory
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // 3. Configure the Vertex Attributes (Tell OpenGL how to read the VBO)
    // Attribute 0 (Position)
    // Params: layout location, size (2 components: X, Y), type, normalize, stride, offset
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 4. Unbind the VAO and VBO (Best practice)
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    std::cout << "Triangle setup complete.\n";
}

int SetupWindow() {
	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW" << std::endl;
		return -1;
	}
	// Set GLFW window hints for OpenGL version and profile
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	// Create a GLFW window
	GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Window", nullptr, nullptr);
	if (!window) {
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	// Load OpenGL function pointers using GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "Failed to initialize GLAD" << std::endl;
		glfwDestroyWindow(window);
		glfwTerminate();
		return -1;
	}

	glClearColor(0.4f, 0.3f, 0.2f, 1.0f);
	// Main loop
	while (!glfwWindowShouldClose(window)) {
		// Clear the screen
		glClear(GL_COLOR_BUFFER_BIT);
		// Swap buffers and poll events
		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	// Clean up and exit
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;

    std::cout << "Window setup complete.\n";
};