#version 330 core
layout (location = 0) in vec3 aPos;

out vec3 texCoords;

uniform mat4 proj;
uniform mat4 view;
uniform mat4 skyboxRotation;
void main()
{
    // Remove translation from view (so skybox always surrounds camera)
    mat4 viewRotOnly = mat4(mat3(view));

	vec4 pos = proj * viewRotOnly * skyboxRotation * vec4(aPos, 1.0);
    gl_Position = pos.xyww;  // Force depth to 1.0
    texCoords = aPos;
}

