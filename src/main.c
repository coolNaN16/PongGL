#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define arrlen(arr) (sizeof(arr) / sizeof(arr[0]))

const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "layout (location = 1) in vec3 aColor;\n"
    "uniform vec3 pos;\n"
    "uniform mat4 model;\n"
    "uniform mat4 view;\n"
    "uniform mat4 projection;\n"
    "out vec3 ourColor;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = projection * view * model * vec4(aPos, 1.0);\n"
    "   ourColor = aColor;\n"
    "}\0";

const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "in vec3 ourColor;"
    "uniform vec3 lightColor;"
    "void main()\n"
    "{FragColor = vec4(ourColor, 1.0);}";


unsigned int VBOs[2];
unsigned int VAOs[2];
unsigned int EBO;
unsigned int vertexShader;
unsigned int fragmentShader;
unsigned int shaderProgram;
unsigned int transformLoc;

unsigned int lightVAO;

const int init_window_width = 800;
const int init_window_height = 600;

int window_width = init_window_width;
int window_height = init_window_height;

float currentFrame = 0.0f;
float colorValue[] = {0.0f, 0.5f, 0.0f};

vec4 vec = {1.0f, 0.0f, 0.0f, 1.0f};
vec3 cam_pos = {0.0f, 0.0f, 3.0f};
vec3 cam_target = {0.0f, 0.0f, 0.0f};
vec3 cam_direction;
vec3 up = {0.0f, 1.0f, 0.0f};
vec3 cam_right;
vec3 cam_up;
vec3 cam_front = {0.0f, 0.0f, -1.0f};

vec3 lighting_color = {1.0f, 1.0f, 1.0f};

float cam_yaw = 0.0f;
float cam_pitch = -90.0f;

float cam_speed = 0.02f;

float paddle_vert[] = {
    // Positions (X, Y, Z)       // Colors (R, G, B)
    // Back face (-Z)
    -0.5f, -0.1f, -0.1f,         0.5f, 1.0f, 1.0f,
     0.5f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.5f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.5f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,

    // Front face (+Z)
    -0.5f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.5f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,

    // Left face (-X)
    -0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,

    // Right face (+X)
     0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.5f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.5f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.5f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.5f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,

    // Bottom face (-Y)
    -0.5f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.5f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.5f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.5f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,

    // Top face (+Y)
    -0.5f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.5f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.5f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f
};

float ball_vert[] = {
    // Positions (X, Y, Z)       // Colors (R, G, B)
    // Back face (-Z)
    -0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,

    // Front face (+Z)
    -0.1f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.1f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,

    // Left face (-X)
    -0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,

    // Right face (+X)
     0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.1f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,

    // Bottom face (-Y)
    -0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.1f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f, -0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f, -0.1f, -0.1f,         1.0f, 1.0f, 1.0f,

    // Top face (+Y)
    -0.1f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f,
     0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
     0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f,  0.1f,  0.1f,         1.0f, 1.0f, 1.0f,
    -0.1f,  0.1f, -0.1f,         1.0f, 1.0f, 1.0f
};



int paddle_indices[] =    {
        0, 1, 3,
        1, 2, 3
    };

// typedef struct {
//     vec3 pos;
//     // float texCoords[8];
//     // float borderColor[4];
// } paddle;

// paddle paddle1 = {{0.0f, 0.0f, 0.0f}};

vec3 paddle_pos[] = {
    (vec3){0.0f, 0.0f, 0.4f},
    (vec3){0.3f, 0.5f, 0.1f}
};

vec3 ball_pos = {5.0f, 0.0f, 5.0f};


void window_resize_callback(GLFWwindow* window, int width, int height) {
    window_width = width;
    window_height = height;
    glViewport(0, 0, window_width, window_height);
}

float deltaTime = 0.0f;
float lastFrame = 0.0f;

int currentPolyMode = 0;
void processInput(GLFWwindow *window)
{

    cam_speed = 2.5f * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, 1);
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS) {
        switch (currentPolyMode)
        {
        case 0:
            currentPolyMode = 1;
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            break;
        case 1:
            currentPolyMode = 0;
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            break;
        default:
            break;
        }
    }
    vec3 right;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        glm_vec3_muladds(cam_front, cam_speed, cam_pos);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        glm_vec3_muladds(cam_front, -cam_speed, cam_pos);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        glm_vec3_crossn(cam_front, up, right);
        glm_vec3_muladds(right, -cam_speed, cam_pos);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        glm_vec3_crossn(cam_front, up, right);
        glm_vec3_muladds(right, cam_speed, cam_pos);
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
        glm_vec3_crossn(cam_front, up, right);
        glm_vec3_muladds(up, -cam_speed, cam_pos);
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
        glm_vec3_crossn(cam_front, up, right);
        glm_vec3_muladds(up, cam_speed, cam_pos);
    }

    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS) {
        
    }

    cam_pos[1] = 0.0f;
}

const float mouse_sensitivity = 0.1f;
float mouse_lastX = init_window_width / 2;
float mouse_lastY = init_window_height / 2;

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    float xOffset = xpos - mouse_lastX;
    float yOffset = mouse_lastY - ypos;
    mouse_lastX = xpos;
    mouse_lastY = ypos;

    xOffset *= mouse_sensitivity;
    yOffset *= mouse_sensitivity;

    cam_yaw += xOffset;
    cam_pitch += yOffset;

    if (cam_pitch > 89.0f)
        cam_pitch = 89.0f;
    if (cam_pitch < -89.0f)
        cam_pitch = -89.0f;

    cam_front[0] = cosf(glm_rad(cam_yaw)) * cosf(glm_rad(cam_pitch));
    cam_front[2] = sinf(glm_rad(cam_yaw)) * cosf(glm_rad(cam_pitch));
    cam_front[1] = sinf(glm_rad(cam_pitch));

    glm_vec3_normalize(cam_front);
}

int main(int argc, char* argv[]) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "PongGL", NULL, NULL);
    if (window == NULL) {
        printf("Failed to create GLFW window.");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Failed to init GLAD");
        return -1;       
    }

    glViewport(0, 0, window_width, window_height);

    glfwSetFramebufferSizeCallback(window, window_resize_callback);
    glfwSetCursorPosCallback(window, mouse_callback);  

    glGenVertexArrays(2, VAOs);
    glGenBuffers(2, VBOs);

    glBindVertexArray(VAOs[0]);
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[0]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(paddle_vert), paddle_vert, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(VAOs[1]);
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[1]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(ball_vert), ball_vert, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);

    // glGenBuffers(1, &EBO);
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    // glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(paddle_indices), paddle_indices, GL_STATIC_DRAW);

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glUseProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // glm_translate(trans, (vec3){1.0f, 1.0f, 1.0f});
    // glm_mat4_mulv(trans, vec, vec);
    // glm_rotate(trans, 90.0f, (vec3){0.0f, 0.0f, 1.0f});
    // glm_scale(trans, (vec3){0.5f, 0.5f, 0.5f});

    // transformLoc = glGetUniformLocation(shaderProgram, "transform");
    // glUniformMatrix4fv(transformLoc, 1, GL_FALSE, (float *)trans);

    // Image textures, do later.
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glEnable(GL_DEPTH_TEST);

    glm_vec3_sub(cam_pos, cam_target, cam_direction);
    glm_vec3_normalize(cam_direction);

    glm_cross(up, cam_direction, cam_right);
    glm_normalize(cam_right);

    glm_cross(cam_direction, cam_right, cam_up);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); 

    while(!glfwWindowShouldClose(window))
    {
        currentFrame = glfwGetTime();
        colorValue[1] = (sinf(currentFrame) / 2.0f )+ 0.5f;
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Check for inputs
        processInput(window);
    

        // Render 
        
        mat4 trans = GLM_MAT4_IDENTITY_INIT;
        mat4 model = GLM_MAT4_IDENTITY_INIT;
        mat4 view  = GLM_MAT4_IDENTITY_INIT;
        mat4 projection = GLM_MAT4_IDENTITY_INIT;
        
        // glm_rotate(model, glm_rad(-55.0f), (vec3){1.0f, 0.0f, 0.0f});
        glm_translate(view, (vec3){cam_pos[0], cam_pos[1], cam_pos[2]});
        glm_perspective(glm_rad(45.0f), (float)window_width / (float)window_height, 0.1f, 100.0f, projection);

        glClearColor(0.3f, 0.4f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // glm_rotate(model, (float)glfwGetTime() * glm_rad(50.0f), (vec3){0.5f, 1.0f, 0.0f});
        
        vec3 target;
        glm_vec3_add(cam_pos, cam_front, target);
        glm_lookat(cam_pos, target, up, view);

        glUseProgram(shaderProgram);
        transformLoc = glGetUniformLocation(shaderProgram, "transform");
        int modelLoc = glGetUniformLocation(shaderProgram, "model");
        int viewLoc = glGetUniformLocation(shaderProgram, "view");
        int projLoc = glGetUniformLocation(shaderProgram, "projection");
        int lightColorLoc = glGetUniformLocation(shaderProgram, "lightColor");
        glUniform3f(lightColorLoc, 1.0f, 1.0f, 1.0f);
        // int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");
        // glUniform4f(vertexColorLocation, 0.0f, colorValue[1], 0.0f, 1.0f);

        // int vertexXLocation = glGetUniformLocation(shaderProgram, "pos");
        // glUniform3f(vertexXLocation, (sinf(currentFrame) / 2.0f ), (cosf(currentFrame) / 2.0f ), (sinf(currentFrame) / 2.0f ));
        // glm_translate(trans, (vec3){1.0f, 1.0f, 0.0f});

        
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, (float *)trans);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, (float *)model);
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, (float *)view);
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, (float *)projection);

        glBindVertexArray(VAOs[0]);
        for (unsigned int i = 0; i < arrlen(paddle_pos); i++) {
            mat4 this_model = GLM_MAT4_IDENTITY_INIT;
            glm_translate(this_model, paddle_pos[i]);
            // glm_rotate(this_model, glm_rad(35.0f * (float)i), (vec3){1.0f, 0.3f, 0.5f});
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, (float *)this_model);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        glBindVertexArray(VAOs[1]);
        mat4 ball_model = GLM_MAT4_IDENTITY_INIT;
        glm_translate(ball_model, ball_pos);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, (float *)ball_model);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        // glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        // glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);

        

        // GL stuffs
        glfwSwapBuffers(window);
        glfwPollEvents();    
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader); 
    glfwTerminate();
    return 0;
}