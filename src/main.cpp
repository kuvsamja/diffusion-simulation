#include <cmath>
#include <cstdlib>
#include <ctime>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <memory>
#include <iostream>
#include <vector>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <shader.hpp>

struct Sphere {
    glm::vec3 pos;
    float radius;
};

class Camera {
  public:
    glm::vec3 position;
    float yaw;
    float pitch;
    float speed = 0.5;
    float sensitivity = 0.05;

    Camera() {
        position = {0, 0, 6};
        yaw = 0;
        pitch = 0;
    }
};

class Engine {
  public:
    Engine() {
        init();
    }

    void run() {
        while (!glfwWindowShouldClose(window)) {
            processInput();
            render();
            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }
  private:
    Camera camera;
      
    GLFWwindow* window;
    int window_width;
    int window_height;
    GLuint vao;
    GLuint sphere_vbo;
    GLuint stride;
    std::unique_ptr<Shader> shader;
    
    std::vector<Sphere> spheres;
    
    static void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
        glViewport(0, 0, width, height);
        auto* engine = static_cast<Engine*>(glfwGetWindowUserPointer(window));
        if (engine) {
            engine->window_width = width;
            engine->window_height = height;
        }
    }

    void init() {
        initWindow();
        glfwSetWindowUserPointer(window, this);
        shader = std::make_unique<Shader>(
            "shaders/test/shader.vert",
            "shaders/test/shader.frag"
        );
        initBuffers();
    }

    void initWindow() {
        if (!glfwInit()) std::exit(EXIT_FAILURE);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif

        window = glfwCreateWindow(800, 600, "OpenGL Boilerplate", nullptr, nullptr);
        if (!window) {
            glfwTerminate();
            std::exit(EXIT_FAILURE);
        }
        glfwMakeContextCurrent(window);
        window_width = 800;
        window_height = 600;
        glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to initialize GLAD\n";
            glfwTerminate();
            std::exit(EXIT_FAILURE);
        }
        glEnable(GL_DEPTH_TEST);
        
    }

    void initBuffers() {
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &sphere_vbo);
        spheres = {};
        
        for(int i = 0; i < 100000; i++) {
            auto sphere = Sphere{
                glm::vec3(((float)random() / RAND_MAX), ((float)random() / RAND_MAX), ((float)random() / RAND_MAX)) * 5.f,
                0.1
            };
            spheres.push_back(sphere);
        } 
        stride = sizeof(Sphere);
        
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, sphere_vbo);
        glBufferData(GL_ARRAY_BUFFER, stride * spheres.size(), spheres.data(), GL_DYNAMIC_DRAW);
        
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Sphere, pos));
        glVertexAttribDivisor(0, 1);

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Sphere, radius));
        glVertexAttribDivisor(1, 1);

        glBindVertexArray(0);
    }

    
    void render() {
        glClearColor(0.1f, 0.15f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader->use();
        glm::mat4 proj = glm::perspective(glm::radians(45.0f),
                                          static_cast<float>(window_width) / static_cast<float>(window_height),
                                          0.1f, 1000.0f);
        shader->setMat4("u_projection", proj);
        shader->setVec2("u_resolution", window_width, window_height);
        glm::mat4 rot_y = glm::rotate(glm::mat4(1.0f), camera.yaw,   glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 rot_x = glm::rotate(glm::mat4(1.0f), camera.pitch, glm::vec3(1.0f, 0.0f, 0.0f));
        glm::mat4 camera_rot4 = rot_y * rot_x;
        glm::mat3 camera_rot3 = glm::mat3(camera_rot4);
        shader->setMat3("u_rotation", camera_rot3);
        shader->setVec3("u_camera_position", camera.position);
        shader->setVec3("u_light_direction", {0.5, 1.73/2, 0});
        
        glBindVertexArray(vao);
        glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, static_cast<GLsizei>(spheres.size()));
    }
    void processInput() {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }
    
        glm::vec3 forward = glm::vec3(
            -std::sin(camera.yaw),
             0,
            -std::cos(camera.yaw)
        );
        glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
        glm::vec3 world_up(0.0f, 1.0f, 0.0f);
    
        float velocity = camera.speed;
    
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            camera.position += forward * velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            camera.position -= forward * velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            camera.position -= right * velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            camera.position += right * velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
            camera.position += world_up * velocity;
        }
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
            camera.position -= world_up * velocity;
        }
    
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
            camera.yaw += camera.sensitivity;
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            camera.yaw -= camera.sensitivity;
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
            camera.pitch += camera.sensitivity;
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
            camera.pitch -= camera.sensitivity;
        }
            
    }
    void update() { // TODO: make diffusion here
        glBindBuffer(GL_ARRAY_BUFFER, sphere_vbo);
        glBufferSubData(GL_ARRAY_BUFFER, 0, spheres.size()*stride, spheres.data());
    }

  public:
    ~Engine() {
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &sphere_vbo);
        glfwTerminate();
    }
};

int main() {
    Engine engine;
    engine.run();
}
