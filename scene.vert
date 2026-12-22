#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec3 aNormal;
layout(location=2) in vec2 aUV;
layout(location=3) in ivec4 boneIndices;
layout(location=4) in vec4 boneWeights;
uniform bool animatedCharacter;
uniform mat4 bones[128];
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
out vec3 normal;
out vec3 worldPosition;
out vec2 uv;
uniform mat4 clockLocal;
out vec3 clockPosition;
uniform mat4 wallLocal;
out vec3 wallPosition;
uniform bool beachFabric;
uniform bool beachFoliage;
uniform float beachWind;
uniform float beachTime;
void main() {
    vec4 position=vec4(aPos,1);
    vec3 surfaceNormal=aNormal;
    if(animatedCharacter) {
        mat4 skin=bones[boneIndices.x]*boneWeights.x+bones[boneIndices.y]*boneWeights.y
            +bones[boneIndices.z]*boneWeights.z+bones[boneIndices.w]*boneWeights.w;
        position=skin*position;
        surfaceNormal=mat3(skin)*surfaceNormal;
    }
    worldPosition = vec3(model * position);
    if(beachFabric && worldPosition.y>.3) {
        float wave=sin(worldPosition.x*7.0+worldPosition.z*5.0+beachTime*9.0)*beachWind*.055;
        worldPosition.x+=wave;worldPosition.y+=wave*.5;
    }
    if(beachFoliage) {
        float height=max(worldPosition.y-2.0,0.0);
        worldPosition.x+=sin(beachTime*1.8+worldPosition.z*.6)*height*(.008+beachWind*.022);
    }
    gl_ClipDistance[0]=3.4-worldPosition.y;
    // Inverse transpose preserves normal direction under non-uniform scaling.
    normal = mat3(transpose(inverse(model))) * surfaceNormal;
    uv = aUV;
    wallPosition=vec3(wallLocal*vec4(aPos,1));
    clockPosition = vec3(clockLocal * vec4(aPos,1));
    gl_Position = projection * view * vec4(worldPosition,1);
}

