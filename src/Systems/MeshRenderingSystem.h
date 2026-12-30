#pragma once
#include "../Components/MeshComponent.h"
#include "../ECS/EntityManager.h"
#include <glad/glad.h>
#include <glm/glm.hpp>

#include "../Components/TransformComponent.h"
#include "../Renderer/MeshRenderer.h"

class MeshRenderingSystem: public System {
public:
    MeshRenderingSystem() {
        RequireComponent<MeshComponent>();
        RequireComponent<TransformComponent>();
    }

    void Update(MeshRenderer* renderer, GLuint meshProgram, Camera camera, bool debug = false) {
        glClearColor(21 / 255.0f, 21 / 255.0f, 21 / 255.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);
        glUseProgram(meshProgram);

        glm::mat4 view = glm::lookAt(camera.position, camera.target, glm::vec3(0, 1, 0));
        glm::mat4 projection = glm::perspective(glm::radians(45.0f),
            (float)DEFAULT_WINDOW_WIDTH / DEFAULT_WINDOW_HEIGHT, 0.1f, 100.0f);
        glUniformMatrix4fv(glGetUniformLocation(meshProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(meshProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        GLint colorLocation = glGetUniformLocation(meshProgram, "objectColor");
        GLint modelLocation = glGetUniformLocation(meshProgram, "model");

        for (auto& e : GetSystemEntities()) {
            auto& mesh = e.GetComponent<MeshComponent>();
            auto& transform = e.GetComponent<TransformComponent>();

            glm::mat4 model = glm::translate(glm::mat4(1.0f), transform.position);
            model = glm::scale(model, transform.scale);
            glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
            glUniform3f(colorLocation, mesh.color.r / 255.0f, mesh.color.g / 255.0f, mesh.color.b / 255.0f);
            if (!debug) {
                renderer->vertices = mesh.vertices;
                renderer->indices = mesh.indices;
                renderer->Draw();
            }
        }
        glDisable(GL_DEPTH_TEST);
    };
};
