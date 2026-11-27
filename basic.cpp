// Callum Laidlaw 2569663

#ifdef _DEBUG
#pragma comment(lib, "glfw3D.lib")
#else
#pragma comment(lib, "glfw3.lib")
#endif

#pragma comment(lib, "opengl32.lib")

// Import different modules and files required

#include "wrapper_glfw.h"

#include <iostream>
#include <vector>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

GLWrapper* glw = nullptr; // Wrapper declared to be able to access different properties and methods

// Global function declarations

GLuint positionBufferObject;
GLuint program;
GLuint vao;
GLuint normalBufferObject;
GLuint wheelVAO;
GLuint wheelVBO;
GLuint hubVAO;
GLuint hubVBO;

const int wheelSegments = 32;

// Car and scenery movement variables

float sceneryOffset = 0.0f;
float scenerySpeed = 4.0f;
float lastFrameTime = 0.0f;
float maxSpeed = 20.0f;
float acceleration = 8.0f;
float braking = 12.0f;
float carOffsetX = 0.0f;
float steeringSpeed = 5.0f;
float maxSteering = 2.5f;

bool acceleratePressed = false;
bool breakPressed = false;
bool steerRightPressed = false;
bool steerLeftPressed = false;

// Camera movement variables

glm::vec3 cameraPos = glm::vec3(5.0f, 3.0f, -7.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, 1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

float yaw = 90.0f;
float pitch = 0.0f;
float lastMouseX = 512.0f;
float lastMouseY = 384.0f;

bool firstMouse = true;
float mouseSensitivity = 0.1f;
float cameraSpeed = 5.0f;
float zoom = 45.0f;

// Vertex Positions for a cube

float vertexPositions[] = {

    -0.5f, -0.5f,  0.5f,
     0.5f, -0.5f,  0.5f,
     0.5f,  0.5f,  0.5f,

     0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f,  0.5f,
    -0.5f, -0.5f,  0.5f,

    -0.5f, -0.5f, -0.5f,
    -0.5f,  0.5f, -0.5f,
     0.5f,  0.5f, -0.5f,

     0.5f,  0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,

    -0.5f, -0.5f, -0.5f,
    -0.5f, -0.5f,  0.5f,
    -0.5f,  0.5f,  0.5f,

    -0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,

     0.5f, -0.5f, -0.5f,
     0.5f,  0.5f, -0.5f,
     0.5f,  0.5f,  0.5f,

     0.5f,  0.5f,  0.5f,
     0.5f, -0.5f,  0.5f,
     0.5f, -0.5f, -0.5f,

     -0.5f,  0.5f, -0.5f,
     -0.5f,  0.5f,  0.5f,
      0.5f,  0.5f,  0.5f,

      0.5f,  0.5f,  0.5f,
      0.5f,  0.5f, -0.5f,
     -0.5f,  0.5f, -0.5f,

     -0.5f, -0.5f, -0.5f,
      0.5f, -0.5f, -0.5f,
      0.5f, -0.5f,  0.5f,

      0.5f, -0.5f,  0.5f,
     -0.5f, -0.5f,  0.5f,
     -0.5f, -0.5f, -0.5f
};

// Vertices used for lighting

float vertexNormals[] = {
    0, 0, 1,
    0, 0, 1,
    0, 0, 1,
    0, 0, 1,
    0, 0, 1,
    0, 0, 1,

   0, 0, -1,
   0, 0, -1,
   0, 0, -1,
   0, 0, -1,
   0, 0, -1,
   0, 0, -1,

   -1, 0, 0,
   -1, 0, 0,
   -1, 0, 0,
   -1, 0, 0,
   -1, 0, 0,
   -1, 0, 0,

   1, 0, 0,
   1, 0, 0,
   1, 0, 0,
   1, 0, 0,
   1, 0, 0,
   1, 0, 0,

   0, 1, 0,
   0, 1, 0,
   0, 1, 0,
   0, 1, 0,
   0, 1, 0,
   0, 1, 0,

   0, -1, 0,
   0, -1, 0,
   0, -1, 0,
   0, -1, 0,
   0, -1, 0,
   0, -1, 0
};


// Function to create the wheel hubs
void createWheelHub() {
    std::vector<float> vertices; // Stores all the 3d coordinates required to create the hub

    const float PI = 3.14159265f;
    const float radius = 0.25f;
    const float xOffset = 0.185f;

    for (int i = 0; i < wheelSegments; i++) {
        // The following 2 lines create the angles required for each section to create a circle
        float angle1 = 2.0f * PI * i / wheelSegments;
        float angle2 = 2.0f * PI * (i + 1) / wheelSegments;


        // The following 4 lines calculate each segments coordinates
        float y1 = radius * cos(angle1);
        float z1 = radius * sin(angle1);

        float y2 = radius * cos(angle2);
        float z2 = radius * sin(angle2);

        // The next 2 functions build the triangles which build each cube (segment) which build each hub
        vertices.insert(vertices.end(), {
            -xOffset, y1, z1,
            xOffset, y1, z1,
            xOffset, y2, z2
            });
        vertices.insert(vertices.end(), {
            xOffset, y2, z2,
            -xOffset, y2, z2,
            -xOffset, y1, z1
            });
    };

    // Send the data to the GPU
    glGenVertexArrays(1, &hubVAO);
    glGenBuffers(1, &hubVBO);

    // Sends the coordinates stored in vectices to the GPU buffer
    glBindVertexArray(hubVAO);
    glBindBuffer(GL_ARRAY_BUFFER, hubVBO);
    glBufferData(GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );


    // Finally how the GPU should interpret the coordinates
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0
    );
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

// Function used to create the outer black rubber bit of the wheel. Works very similar to the createWheelHub function
void createWheel() {
    std::vector<float> vertices; // Stores the coordinates required to create the wheel

    const float PI = 3.14159265f;
    const float radius = 0.5f;
    const float halfWidth = 0.18f;

    for (int i = 0; i < wheelSegments; i++) {
        float angle1 = 2.0f * PI * i / wheelSegments; // Calculates the angles for the wheel segments
        float angle2 = 2.0f * PI * (i + 1) / wheelSegments;


        // Calculates the segment coordinates
        float y1 = radius * cos(angle1);
        float z1 = radius * sin(angle1);

        float y2 = radius * cos(angle2);
        float z2 = radius * sin(angle2);

        // Stores the wheel coordinates within the vertices variable
        vertices.insert(vertices.end(), {
            -halfWidth, y1, z1,
            halfWidth, y1, z1,
            halfWidth, y2, z2
            });

        vertices.insert(vertices.end(), {
            halfWidth, y2, z2,
            -halfWidth, y2, z2,
            -halfWidth, y1, z1
            });

    }

    // Sends the data to the GPU
    glGenVertexArrays(1, &wheelVAO);
    glGenBuffers(1, &wheelVBO);


    // Sends the coordinates to the GPU buffer
    glBindVertexArray(wheelVAO);
    glBindBuffer(GL_ARRAY_BUFFER, wheelVBO);

    glBufferData(GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    // Tells the GPU how to interpret the coordinates
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

// 
void init(GLWrapper* glw)
{

    glGenVertexArrays(1, &vao); // Creates the vertex array object
    glBindVertexArray(vao); // and then binds it

    glGenBuffers(1, &positionBufferObject); // Create the vertex buffer object    
    glBindBuffer(GL_ARRAY_BUFFER, positionBufferObject); // and then binds it

    // This function sends the vertex positions from the memory to the gpu
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertexPositions),
        vertexPositions,
        GL_STATIC_DRAW
    );

    // This function tells the GPU how to interpret the vertex position coordinates
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    // This section uploads the vertex normals instead of the vertex positions
    glGenBuffers(1, &normalBufferObject);
    glBindBuffer(GL_ARRAY_BUFFER, normalBufferObject);
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertexNormals),
        vertexNormals,
        GL_STATIC_DRAW
    );

    // This function tells the GPU how to interpret the vertex normal coordinates
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(1);


    // This try catch block loads the shaders into the program.
    try
    {
        program = glw->LoadShader("basic.vert", "basic.frag");
    }
    catch (std::exception& e)
    {
        std::cout << "Shader error: " << e.what() << std::endl;
        exit(0);
    }

    // These call the createWheel and createWheelHub methods
    createWheel();
    createWheelHub();

    glEnable(GL_DEPTH_TEST);

    glw->DisplayVersion(); // Displays version stuff within the terminal window that opens up
}


// Function to draw a cube onto the program, handles position, scale, and colour
void drawCube(glm::vec3 position, glm::vec3 scale, glm::vec3 colour) {
    glm::mat4 model(1.0f); // Creates a 4x4 matrix called model

    model = glm::translate(model, position); // Puts the model into position
    model = glm::scale(model, scale); // Sizes the model

    // This function sends the model to the shader
    glUniformMatrix4fv(
        glGetUniformLocation(program, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    // This function sets the model's colour
    glUniform3fv(
        glGetUniformLocation(program, "objectColour3"),
        1,
        glm::value_ptr(colour)
    );

    glDrawArrays(GL_TRIANGLES, 0, 36); // Finally, the model is drawn onto the program
}

void drawWheel(glm::vec3 position, float rotation) {
    glm::mat4 model(1.0f); // Creates a 4x4 matrix called model

    model = glm::translate(model, position); // Puts the model into position

    // Rotates the wheel around the x axis
    model = glm::rotate(
        model,
        rotation,
        glm::vec3(1.0f, 0.0f, 0.0f)
    );

    // Sizes the model
    model = glm::scale(
        model,
        glm::vec3(1.0f, 0.5f, 0.5f)
    );

    // Sends the model to the shader
    glUniformMatrix4fv(
        glGetUniformLocation(program, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    // Sets the colour of the model
    glUniform3f(
        glGetUniformLocation(program, "objectColour3"),
        0.0f, 0.0f, 0.0f
    );
    glBindVertexArray(wheelVAO);
    glDrawArrays(GL_TRIANGLES, 0, wheelSegments * 6);

    // Sets the colour of the wheel hub to grey
    glUniform3f(
        glGetUniformLocation(program, "objectColour3"),
        0.65f, 0.68f, 0.72f
    );
    glBindVertexArray(hubVAO);
    glDrawArrays(GL_TRIANGLES, 0, wheelSegments * 6);

    glBindVertexArray(vao);
}

// Function draws a tree, uses the draw cube function (above) to create 3 cubes which makeup the tree
void drawTree(glm::vec3 position) {
    // Tree trunk
    drawCube(
        position + glm::vec3(0.0f, 0.8f, 0.0f),
        glm::vec3(0.3f, 1.6f, 0.3f),
        glm::vec3(0.35f, 0.18f, 0.05f)
    );

    // Lower leaves
    drawCube(
        position + glm::vec3(0.0f, 2.0f, 0.0f),
        glm::vec3(1.5f, 1.5f, 1.5f),
        glm::vec3(0.05f, 0.35f, 0.08f)
    );

    // Upper leaves
    drawCube(
        position + glm::vec3(0.0f, 2.9f, 0.0f),
        glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(0.08f, 0.45f, 0.08f)
    );
}

// Similar to the drawTree function, uses the drawCube function (above) to create 3 cubes which makeup the street lights
void drawStreetlight(glm::vec3 position) {
    // Main pole
    drawCube(
        position + glm::vec3(0.0f, 2.0f, 0.0f),
        glm::vec3(0.12f, 4.0f, 0.12f),
        glm::vec3(0.25f, 0.25f, 0.25f)
    );

    // Arm hanging over
    drawCube(
        position + glm::vec3(0.6f, 4.0f, 0.0f),
        glm::vec3(1.2f, 0.12f, 0.12f),
        glm::vec3(0.25f, 0.25f, 0.25f)
    );

    // The light
    drawCube(
        position + glm::vec3(1.15f, 3.85f, 0.0f),
        glm::vec3(0.5f, 0.2f, 0.4f),
        glm::vec3(1.0f, 0.95f, 0.5f)
    );
}

// This function calculates when a object is out of frame, what position to set it back to so it will reappear onto the screen
float wrapPosition(float position, float length) {
    position = fmod(position + length / 2.0f, length);

    if (position < 0.0f) {
        position += length;
    }

    return position - length / 2.0f;
}

// Updates which direction the camera is facing
void updateCameraVectors() {
    glm::vec3 direction; // This variable determines which direction the camera will be facing

    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch)); // Calculates the x dimension
    direction.y = sin(glm::radians(pitch)); // Calculates the y dimension
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch)); // Calculates the z dimension

    cameraFront = glm::normalize(direction); // Changes the vector into a vector unit
}

// Mouse callback function
void mouseCallback(GLFWwindow* window, double xpos, double ypos) {

    if (firstMouse) { // Handles when the mouse is first moved
        lastMouseX = (float)xpos;
        lastMouseY = (float)ypos;
        firstMouse = false;
    }

    // Calculates the mouse's movementz
    float xoffset = (float)xpos - lastMouseX;
    float yoffset = lastMouseY - (float)ypos;

    // Stores the current mouse position
    lastMouseX = (float)xpos;
    lastMouseY = (float)ypos;

    // Applies mouse sensitivity
    xoffset *= mouseSensitivity;
    yoffset *= mouseSensitivity;

    // Updates the yaw and pitch
    yaw += xoffset;
    pitch += yoffset;

    // Restricts the camera movements
    if (pitch > 89.0f) {
        pitch = 89.0f;
    }

    if (pitch < -89.0f) {
        pitch = -89.0f;
    }

    // Updates the camera position
    updateCameraVectors();
}

// Mouse scrollwheel callback function
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    zoom -= (float)yoffset; // Sets the zoom to the scroll wheel value

    if (zoom < 20.0f) { // If zoom is too little then prevent further zooming out
        zoom = 20.0f;
    }

    if (zoom > 70.0f) { // If zoom is too much then prevent further zooming in
        zoom = 70.0f;
    }
}

// The "draw" function for the program
void display() {


    // This section handles the camera, scenery movement
    // For scenery movement, when the car "acceralates" the scenery movement speed increases
    // and when the car brakes the scenery movement speed decreases
    float currentTime = (float)glfwGetTime();

    float deltaTime = currentTime - lastFrameTime;
    lastFrameTime = currentTime;

    float cameraMovementSpeed = cameraSpeed * deltaTime;

    
    // These functions calculate the camera direction
    glm::vec3 flatFront = glm::normalize(
        glm::vec3(cameraFront.x, 0.0f, cameraFront.z)
    );

    glm::vec3 cameraRight = glm::normalize(
        glm::cross(flatFront, cameraUp)
    );


    // Camera movement
    if (glfwGetKey(glw->getWindow(), GLFW_KEY_UP) == GLFW_PRESS) {
        cameraPos += flatFront * cameraMovementSpeed; // Moves the camera forward if the up arrow key is pressed
    }

    if (glfwGetKey(glw->getWindow(), GLFW_KEY_DOWN) == GLFW_PRESS) {
        cameraPos -= flatFront * cameraMovementSpeed; // Moves the camera back if the down arrow key is pressed
    }

    if (glfwGetKey(glw->getWindow(), GLFW_KEY_LEFT) == GLFW_PRESS) {
        cameraPos -= cameraRight * cameraMovementSpeed; // Moves the camera left if the left arrow key is pressed
    }

    if (glfwGetKey(glw->getWindow(), GLFW_KEY_RIGHT) == GLFW_PRESS) {
        cameraPos += cameraRight * cameraMovementSpeed; // Moves the camera right if the right arrow key is pressed
    }

    if (acceleratePressed) {
        scenerySpeed += acceleration * deltaTime; // Accelerates the scene if the W key is pressed
    }

    if (breakPressed) {
        scenerySpeed -= braking * deltaTime; // Brakes the scene is the S key is pressed
    }

    // Scenery speed for the car movement
    scenerySpeed = glm::clamp(scenerySpeed, 0.0f, maxSpeed);

    // The car steering
    if (steerLeftPressed) {
        carOffsetX -= steeringSpeed * deltaTime;
    }

    if (steerRightPressed) {
        carOffsetX += steeringSpeed * deltaTime;
    }

    carOffsetX = glm::clamp(carOffsetX, -maxSteering, maxSteering); // Restricts the car from going off the road

    if (deltaTime > 0.05f) { // This if statement means that the max frame speed is only ever 0.5 seconds
        deltaTime = 0.05f; // This is to prevent any laggy and uncut frames
    }

    sceneryOffset += scenerySpeed * deltaTime;
    sceneryOffset = fmod(sceneryOffset, 60.0f);

    // Sets the background colour
    glClearColor(0.15f, 0.15f, 0.18f, 1.0f);

    // Clears the previous frame before drawing the next one
    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glUseProgram(program); // Activates the shader

    // Sets the main lighting direction
    glUniform3f(
        glGetUniformLocation(program, "lightDir"),
        -0.4f,
        -1.0f,
        -0.3f
    );

    // Sending the camera position to the shader
    glUniform3fv(
        glGetUniformLocation(program, "viewPos"),
        1,
        glm::value_ptr(cameraPos)
    );

    float streetLightPositions[30]; // Creates an array to store the different street light positions
    int lightIndex = 0; // Which streetlight in the array is currently being created 

    for (int i = -4; i <= 4; i += 2)
    {
        float zPosition = i * 5.0f + sceneryOffset; // Produces 5 different positions along the road for each street light
        zPosition = wrapPosition(zPosition, 50.0f); // Keeps the streetlights within a 50 unit distance before reusing them at the beginning again

        for (int side = 0; side < 2; side++) // A second loop to create streetlights on both sides of the road
        {
            float xPosition = (side == 0 ? -7.5f : 7.5f) + 1.15f; // Calculates the horizontal positon of each streetlight

            streetLightPositions[lightIndex * 3] = xPosition; // Stores the position in the array
            streetLightPositions[lightIndex * 3 + 1] = 3.05f; // Stores the y position which determines the height of the lights
            streetLightPositions[lightIndex * 3 + 2] = zPosition; // Stores the z position which is the position along the road

            lightIndex++;
        }
    }

    // Sends the streetlights to the shader
    glUniform3fv(
        glGetUniformLocation(program, "streetLightPositions[0]"),
        10,
        streetLightPositions
    );

    // Creates an array with the positions of each headlights
    float headlightPositions[6] = {
        carOffsetX - 0.65f, 0.05f, -2.18f,
        carOffsetX + 0.65f, 0.05f, -2.18f // carOffsetX is used so the headlights move with the car when steering
    };

    // Sends the headlights to the shader
    glUniform3fv(
        glGetUniformLocation(program, "headlightPositions[0]"),
        2,
        headlightPositions
    );

    // Sets the direction of the light each headlight produce
    float headlightDirections[6] = {
        0.0f, -0.05f, -1.0f,
        0.0f, -0.05f, -1.0f
    };

    // Sends that to the fragment shader
    glUniform3fv(
        glGetUniformLocation(program, "headlightDirections[0]"),
        2,
        headlightDirections
    );

    glBindVertexArray(vao);

    // Creates a view matrix to determine what the camera looks at
    glm::mat4 view = glm::lookAt(
        cameraPos,
        cameraPos + cameraFront,
        cameraUp
    );

    int width, height;
    glfwGetFramebufferSize(glw->getWindow(), &width, &height);

    // Creates the projection matrix for the camera
    glm::mat4 projection = glm::perspective(
        glm::radians(zoom),
        float(width) / float(height),
        0.1f,
        100.0f
    );

    // Sends the view matrix to the shader
    glUniformMatrix4fv(
        glGetUniformLocation(program, "view"),
        1,
        GL_FALSE,
        glm::value_ptr(view)
    );

    // Sends the projection matrix to the shader
    glUniformMatrix4fv(
        glGetUniformLocation(program, "projection"),
        1,
        GL_FALSE,
        glm::value_ptr(projection)
    );

    // Draws the car

    // Main body
    drawCube(
        glm::vec3(carOffsetX, 0.0f, 0.0f),
        glm::vec3(2.0f, 0.6f, 4.0f),
        glm::vec3(0.0f, 0.2f, 0.9f)
    );

    // Front bonnet
    drawCube(
        glm::vec3(carOffsetX, 0.35f, -1.25f),
        glm::vec3(1.9f, 0.25f, 1.4f),
        glm::vec3(0.0f, 0.3f, 1.0f)
    );


    // Cabin of the car
    drawCube(
        glm::vec3(carOffsetX, 0.75f, 0.35f),
        glm::vec3(1.5f, 0.9f, 1.9f),
        glm::vec3(0.0f, 0.15f, 0.65f)
    );

    // Front bumper
    drawCube(
        glm::vec3(carOffsetX, -0.15f, -2.05f),
        glm::vec3(2.0f, 0.2f, 0.2f),
        glm::vec3(0.15f, 0.15f, 0.15f)
    );

    // Rear bumper
    drawCube(
        glm::vec3(carOffsetX, -0.15f, 2.05f),
        glm::vec3(2.0f, 0.2f, 0.2f),
        glm::vec3(0.15f, 0.15f, 0.15f)
    );

    // Front windscreen
    drawCube(
        glm::vec3(carOffsetX, 0.82f, -0.63f),
        glm::vec3(1.3f, 0.55f, 0.08f),
        glm::vec3(0.1f, 0.7f, 0.9f)
    );

    // Rear windscreen
    drawCube(
        glm::vec3(carOffsetX, 0.82f, 1.33f),
        glm::vec3(1.3f, 0.55f, 0.08f),
        glm::vec3(0.1f, 0.7f, 0.9f)
    );

    // Left window
    drawCube(
        glm::vec3(-0.765f + carOffsetX, 0.78f, 0.35f),
        glm::vec3(0.04f, 0.55f, 1.35f),
        glm::vec3(0.05f, 0.45f, 0.65f)
    );

    // Right window
    drawCube(
        glm::vec3(0.765f + carOffsetX, 0.78f, 0.35f),
        glm::vec3(0.04f, 0.55f, 1.35f),
        glm::vec3(0.05f, 0.45f, 0.65f)
    );

    // Left window divider
    drawCube(
        glm::vec3(-0.79f + carOffsetX, 0.78f, 0.35f),
        glm::vec3(0.04f, 0.58f, 0.06f),
        glm::vec3(0.02f, 0.04f, 0.12f)
    );

    // Right window divider
    drawCube(
        glm::vec3(0.79f + carOffsetX, 0.78f, 0.35f),
        glm::vec3(0.04f, 0.58f, 0.06f),
        glm::vec3(0.02f, 0.04f, 0.12f)
    );

    // Left side mirror
    drawCube(
        glm::vec3(-0.88f + carOffsetX, 0.70f, -0.48f),
        glm::vec3(0.22f, 0.08f, 0.12f),
        glm::vec3(0.12f, 0.12f, 0.12f)
    );

    // Right side mirror
    drawCube(
        glm::vec3(0.88f + carOffsetX, 0.70f, -0.48f),
        glm::vec3(0.22f, 0.08f, 0.12f),
        glm::vec3(0.12f, 0.12f, 0.12f)
    );

    // Left headlight housing
    drawCube(
        glm::vec3(-0.99f + carOffsetX, 0.75f, -0.48f),
        glm::vec3(0.2f, 0.22f, 0.28f),
        glm::vec3(0.03f, 0.03f, 0.04f)
    );

    // Right headlight housing
    drawCube(
        glm::vec3(0.99f + carOffsetX, 0.75f, -0.48f),
        glm::vec3(0.2f, 0.22f, 0.28f),
        glm::vec3(0.03f, 0.03f, 0.04f)
    );

    // Left headlight light
    drawCube(
        glm::vec3(-0.65f + carOffsetX, 0.05f, -2.18f),
        glm::vec3(0.35f, 0.18f, 0.08f),
        glm::vec3(1.0f, 1.0f, 0.7f)
    );

    // Right headlight light
    drawCube(
        glm::vec3(0.65f + carOffsetX, 0.05f, -2.18f),
        glm::vec3(0.35f, 0.18f, 0.08f),
        glm::vec3(1.0f, 1.0f, 0.7f)
    );

    float wheelRotation = (float)glfwGetTime() * 3.0f;

    drawWheel(
        glm::vec3(carOffsetX - 1.0f, -0.15f, -1.25f),
        wheelRotation
    );

    drawWheel(
        glm::vec3(carOffsetX + 1.0f, -0.15f, -1.25f),
        wheelRotation
    );

    drawWheel(
        glm::vec3(-1.0f + carOffsetX, -0.15f, 1.25f),
        wheelRotation
    );

    drawWheel(
        glm::vec3(1.0f + carOffsetX, -0.15f, 1.25f),
        wheelRotation
    );

    // The road
    drawCube(
        glm::vec3(0.0f, -0.72f, 0.0f),
        glm::vec3(8.0f, 0.12f, 60.0f),
        glm::vec3(0.12f, 0.12f, 0.14f)
    );


    // Drawing the straight white lines at either side of the road
    drawCube(
        glm::vec3(-3.4f, -0.645f, 0.0f),
        glm::vec3(0.12f, 0.02f, 60.0f),
        glm::vec3(0.9f, 0.9f, 0.9f)
    );

    drawCube(
        glm::vec3(3.4f, -0.645f, 0.0f),
        glm::vec3(0.12f, 0.02f, 60.0f),
        glm::vec3(0.9f, 0.9f, 0.9f)
    );


    // For loop to create the road markings
    for (int i = -12; i <= 12; i++)
    {
        float zPosition = i * 2.5f + sceneryOffset; // The positon along the road the line will be

        zPosition = wrapPosition(zPosition, 60.0f); // What position it will wrap at

        // Drawing onto the program
        drawCube(
            glm::vec3(0.0f, -0.645f, zPosition),
            glm::vec3(0.12f, 0.02f, 1.2f),
            glm::vec3(1.0f, 1.0f, 1.0f)
        );
    }

    // Drawing the grass onto either side of the road
    drawCube(
        glm::vec3(-6.0f, -0.85f, 0.0f),
        glm::vec3(4.0f, 0.1f, 60.0f),
        glm::vec3(0.12f, 0.45f, 0.12f)
    );

    drawCube(
        glm::vec3(6.0f, -0.85f, 0.0f),
        glm::vec3(4.0f, 0.1f, 60.0f),
        glm::vec3(0.12f, 0.45f, 0.12f)
    );

    // For loop to draw the trees onto the program
    for (int i = -4; i <= 4; i++)
    {
        float zPosition = i * 5.0f + sceneryOffset; // Position along the road

        zPosition = wrapPosition(zPosition, 50.0f); // Position the tree will wrap at

        // Drawing of the trees
        drawTree(
            glm::vec3(-6.0f, -0.8f, zPosition)
        );

        drawTree(
            glm::vec3(6.0f, -0.8f, zPosition)
        );
    }

    // For loop to draw the streetlights onto the program
    for (int i = -4; i <= 4; i += 2)
    {
        float zPosition = i * 5.0f + sceneryOffset; // Position along the road

        zPosition = wrapPosition(zPosition, 50.0f); // Positoin the streetlight will wrap at

        // Drawing of the street lights
        drawStreetlight(
            glm::vec3(-7.5f, -0.8f, zPosition)
        );

        drawStreetlight(
            glm::vec3(7.5f, -0.8f, zPosition)
        );
    }

    glBindVertexArray(0);
    glUseProgram(0);
}

void reshape(GLFWwindow* window, int w, int h)
{
    glViewport(0, 0, w, h); // Adjusts the OpenGL viewpoint when the window is resized
}

// Keyboard key pressed callback function
void keyCallback(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods
)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) // If escape key is pressed
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE); // Terminate program
    }

    if (key == GLFW_KEY_W) { // If w key
        if (action == GLFW_PRESS) { // is pressed
            acceleratePressed = true; // accelerate the car
        }
        else if (action == GLFW_RELEASE) { // is released
            acceleratePressed = false; // stop accelerating
        }
    }

    if (key == GLFW_KEY_S) { // if s key
        if (action == GLFW_PRESS) { // is pressed
            breakPressed = true; // brake the car
        }
        else if (action == GLFW_RELEASE) { // is released
            breakPressed = false; // stop braking
        }
    }

    if (key == GLFW_KEY_D) { // if d key
        if (action == GLFW_PRESS) { // is pressed
            steerRightPressed = true; // steer to the right
        }
        else if (action == GLFW_RELEASE) { // is released
            steerRightPressed = false; // stop steering
        }
    }

    if (key == GLFW_KEY_A) { // if a key
        if (action == GLFW_PRESS) { // is pressed
            steerLeftPressed = true; // steer to the left
        }
        else if (action == GLFW_RELEASE) { // is released
            steerLeftPressed = false; // stop steering
        }
    }
}

// Error callback function, displays the error in the terminal
void error_callback(int error, const char* description)
{
    std::cerr << description << std::endl;
}

// Entry point for the program
int main(int argc, char* argv[])
{
    const char* title = "3D Driving Scene"; // set the title for the window

    glw = new GLWrapper( 
        1024,
        768,
        title
    );

    // Register the callbacks
    glw->setRenderer(display);
    glw->setKeyCallback(keyCallback);
    glw->setReshapeCallback(reshape);
    glw->setErrorCallback(error_callback);
    glw->setCursorPosCallback(mouseCallback);
    glw->setScrollCallback(scrollCallback);
    glw->setInputMode();

    init(glw); // Initalise the program

    glw->eventLoop();

    delete glw;

    return 0;
}
