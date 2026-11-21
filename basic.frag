#version 330

in vec3 fragPos;
in vec3 Normal;

uniform vec3 objectColour3;
uniform vec3 lightDir;
uniform vec3 viewPos;

uniform vec3 streetLightPositions[10];

uniform vec3 headlightPositions[2];
uniform vec3 headlightDirections[2];

out vec4 outputColour4;

void main()
{
    vec3 norm = normalize(Normal);

    vec3 ambient = 0.1 * vec3(1.0);

    vec3 direction = normalize(-lightDir);

    float directionalStrength =
        max(dot(norm, direction), 0.0);

    vec3 directional = directionalStrength * vec3(1.0);

    vec3 viewDirection = normalize(viewPos - fragPos);

    vec3 streetLighting = vec3(0.0);

    for (int i = 0; i < 10; i++)
    {
        vec3 toLight = streetLightPositions[i] - fragPos;
        float distanceToLight = length(toLight);

        vec3 lightDirection = normalize(toLight);

        float diffuseStrength =
            max(dot(norm, lightDirection), 0.0);

        float attenuation =
            1.0 / (1.0 + 0.09 * distanceToLight
            + 0.032 * distanceToLight * distanceToLight);

        streetLighting +=
            3.0 * diffuseStrength * attenuation *
            vec3(1.0, 0.72, 0.42);
    }

    vec3 headlightLighting = vec3(0.0);

    for (int i = 0; i < 2; i++)
    {
        vec3 toLight = headlightPositions[i] - fragPos;
        float distanceToLight = length(toLight);

        vec3 lightDirection = normalize(toLight);

        vec3 lightToFragment = normalize(fragPos - headlightPositions[i]);

        float theta = dot(
            lightToFragment,
            normalize(headlightDirections[i])
        );

        float innerCutoff = cos(radians(12.5));
        float outerCutoff = cos(radians(20.0));

        float intensity = clamp(
            (theta - outerCutoff) /
            (innerCutoff - outerCutoff),
            0.0,
            1.0
        );

        float diffuseStrength =
            max(dot(norm, lightDirection), 0.0);

        float attenuation =
            1.0 / (1.0 + 0.08 * distanceToLight
            + 0.02 * distanceToLight * distanceToLight);

        headlightLighting +=
            5.0 * diffuseStrength * intensity * attenuation *
            vec3(1.0, 0.95, 0.8);
    }

    vec3 lighting =
        ambient +
        directional +
        streetLighting +
        headlightLighting;

    vec3 result = lighting * objectColour3;

    outputColour4 = vec4(result, 1.0);
}