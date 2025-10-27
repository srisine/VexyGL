#include "../../core/Skybox.h"

Skybox::Skybox(Shader& skyboxShader) {
    skyboxShader.Activate();
    glUniform1i(glGetUniformLocation(skyboxShader.ID, "skybox"), 0);
    glUniform1i(glGetUniformLocation(skyboxShader.ID, "skybox1"), 1);

    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);
    glGenBuffers(1, &skyboxEBO);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), skyboxVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, skyboxEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(skyboxIndices), skyboxIndices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    
    std::string facesCubemap[6] =
    {
        "../../assets/CubeMap/px.png", //rght
        "../../assets/CubeMap/nx.png", //left
        "../../assets/CubeMap/py.png", //top
        "../../assets/CubeMap/ny.png", //btm
        "../../assets/CubeMap/pz.png", //front
        "../../assets/CubeMap/nz.png" //back
    };

    skyBoxDayID = LoadCubemap(facesCubemap);

    std::string facesNight[6] = {
        "../../assets/CubeMap/skybox/px.png", //rght
        "../../assets/CubeMap/skybox/nx.png", //left
        "../../assets/CubeMap/skybox/py.png", //top
        "../../assets/CubeMap/skybox/ny.png", //btm
        "../../assets/CubeMap/skybox/pz.png", //front
        "../../assets/CubeMap/skybox/nz.png" //back
    };
    skyBoxNightID = LoadCubemap(facesNight);

    std::string facesRise[6] = {
        "../../assets/CubeMap/sunrise/px.png", //rght
        "../../assets/CubeMap/sunrise/nx.png", //left
        "../../assets/CubeMap/sunrise/py.png", //top
        "../../assets/CubeMap/sunrise/ny.png", //btm
        "../../assets/CubeMap/sunrise/pz.png", //front
        "../../assets/CubeMap/sunrise/nz.png" //back
    };
    skyBoxRiseID = LoadCubemap(facesRise);

    std::string facesSet[6] = {
        "../../assets/CubeMap/sunset/px.png", //rght
        "../../assets/CubeMap/sunset/nx.png", //left
        "../../assets/CubeMap/sunset/py.png", //top
        "../../assets/CubeMap/sunset/ny.png", //btm
        "../../assets/CubeMap/sunset/pz.png", //front
        "../../assets/CubeMap/sunset/nz.png" //back
    };
    skyBoxSetID = LoadCubemap(facesSet);


}

void Skybox::BindSkybox() {

    t = fmod(glfwGetTime(), cycleTime) / cycleTime; // 0 → 1

    int stage = int(t * 4.0f) % 4;   // 0=sunrise,1=day,2=sunset,3=night
    blend = fmod(t * 4.0f, 1.0f);

    GLuint cubemap1, cubemap2;
    if (stage == 0) { cubemap1 = skyBoxRiseID; cubemap2 = skyBoxDayID; }
    if (stage == 1) { cubemap1 = skyBoxDayID;     cubemap2 = skyBoxSetID; }
    if (stage == 2) { cubemap1 = skyBoxSetID;  cubemap2 = skyBoxNightID; }
    if (stage == 3) { cubemap1 = skyBoxNightID;   cubemap2 = skyBoxRiseID; }

    if (stage == 0) { // Sunrise → Day
	    lightColor = glm::vec4(glm::mix(sunriseColor, dayColor, blend), 1.0f);
	}
	else if (stage == 1) { // Day → Sunset
	    lightColor = glm::vec4(glm::mix(dayColor, sunsetColor, blend), 1.0f);
	}
	else if (stage == 2) { // Sunset → Night
	    lightColor = glm::vec4(glm::mix(sunsetColor, nightColor, blend), 1.0f);
	}
	else if (stage == 3) { // Night → Sunrise
	    lightColor = glm::vec4(glm::mix(nightColor, sunriseColor, blend), 1.0f);
	}

    glBindVertexArray(skyboxVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap2);

    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Skybox::RenderSkybox(Shader& skyboxShader, Camera& camera, float SCR_HEIGHT, float SCR_WIDTH, float angRot) {
    skyboxShader.Activate();
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / SCR_HEIGHT, 0.1f, 100.0f);
    view = glm::mat4(glm::mat3(glm::lookAt(camera.cameraPos, camera.cameraPos + camera.cameraFront, camera.cameraUp)));
    glUniformMatrix4fv(glGetUniformLocation(skyboxShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(skyboxShader.ID, "proj"), 1, GL_FALSE, glm::value_ptr(proj));
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::rotate(model, angRot * 0.05f, glm::vec3(0, 1, 0));
    skyboxShader.setMat4("skyboxRotation", model);
    skyboxShader.setFloat("blendFactor", blend);
}

unsigned int Skybox::LoadCubemap(std::string faces[6]) {
        unsigned int textureID;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

        int width, height, nrChannels;
        for (unsigned int i = 0; i < 6; i++) {
            unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);
            if (data) {
                glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                             0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
                stbi_image_free(data);
            } else {
                std::cout << "Failed to load cubemap: " << faces[i] << std::endl;
            }
        }
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

        return textureID;
    }
