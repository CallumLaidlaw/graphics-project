#version 400

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

out vec4 outputColour;

uniform sampler2D textureSampler;
uniform bool useTexture;

uniform vec3 objectColour3;

uniform vec3 lightDir;
uniform vec3 viewPos;

uniform vec3 streetLightPositions[30];

uniform vec3 headlightPositions[2];
uniform vec3 headlightDirections[2];

void main() {
	vec3 baseColour;

	if(useTexture) {
		vec4 texColour = texture(textureSampler, TexCoords);
		baseColour = texColour.rgb;
	} else {
		baseColour = objectColour3;
	}

	vec3 N = normalize(Normal);
	vec3 V = normalize(viewPos - FragPos);
	vec3 L = normalize(-lightDir);
	vec3 H = normalize(L + V);

	vec3 ambient = baseColour * 0.2;

	float diffuseStrength = max(dot(N, L), 0.0);
	vec3 diffuse = baseColour * diffuseStrength * 0.5;

	float specularStrength = pow(max(dot(N, H), 0.0), 32);
	vec3 specular = vec3(1.0) * specularStrength * 0.5;

	vec3 lighting = ambient + diffuse + specular;

	for(int i =  0; i < 10; i++) {
		vec3 lightVector = streetLightPositions[i] - FragPos;
		float distanceToLight= length(lightVector);
		vec3 streetL = normalize(lightVector);
		float streetDiffuseStrength = max(dot(N, streetL), 0.0);

		float attenuation = 1.0 / (1.0 + 0.04 * distanceToLight + 0.005 * distanceToLight * distanceToLight);
		vec3 streetContribution = baseColour * streetDiffuseStrength * attenuation * 4.0;
		vec3 streetH = normalize(streetL + V);
		float streetSpecularStrength = pow(max(dot(N, streetH), 0.0), 32);

		streetContribution += vec3(streetSpecularStrength * attenuation + 0.3);
		lighting += streetContribution;	
	}

	for(int i = 0; i < 2; i++) {
		vec3 lightVector = FragPos + headlightPositions[i];
		float distanceToLight = length(lightVector);
		vec3 headlightL = normalize(-headlightDirections[i]);

		float cone = dot(normalize(-headlightDirections[i]), normalize(FragPos - headlightPositions[i]));
		float headlightDiffuseStrength = max(dot(N, headlightL), 0.0) * pow(cone, 10.0);

		float attenuation = 1.0 / (1.0 + 0.03 * distanceToLight + 0.005 * distanceToLight * distanceToLight);

		if(cone > 0.8) {
			lighting += baseColour * headlightDiffuseStrength * attenuation * 4.0;
		}
	}

	outputColour = vec4(baseColour * lighting / max(baseColour, vec3(0.0001)), 1.0);
}
