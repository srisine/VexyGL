#version 460 core

in vec2 TexCoord;
in vec3 normal;

out vec4 FragColor;
in vec3 FragPos;

uniform sampler2D texture1; //diffuse
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;

uniform float fogStart = 30.0;
uniform float fogEnd   = 70.0;
uniform vec3 fogColor = {0.06f, 0.88f, 0.94f};

void main()
{

    float ambient = 0.20;

    vec3 Normal = normalize(normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diffuse = max(dot(Normal, lightDir), 0.0f);

    vec3 texColor = texture(texture1, TexCoord).rgb;

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, Normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 64.0);
    vec3 specular = 0.5 * spec * lightColor;

    vec3 lighting = (ambient * lightColor + diffuse * lightColor + specular) * texColor;
	
    float distToCam = length(viewPos - FragPos);
    float fogFactor = clamp((fogEnd-distToCam)/(fogEnd-fogStart), 0.0, 1.0);

    vec3 finalColor = mix(fogColor, lighting, fogFactor);

    FragColor = vec4(finalColor, 1.0);

}

