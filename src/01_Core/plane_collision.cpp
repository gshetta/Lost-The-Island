#include "game.h"

static constexpr int planeGridSize=160;
static constexpr float planeGridCell=.25f;
static constexpr float planeGridMinX=-32.0f;
static constexpr float planeGridMinZ=-24.0f;
static std::vector<unsigned char> planeCollisionGrid(
    planeGridSize*planeGridSize,0
);
static bool planeCollisionReady=false;
static float planeSegmentDistance(
    glm::vec2 p,
    glm::vec2 a,
    glm::vec2 b
) {
    glm::vec2 segment=b-a;
    float lengthSquared=
    glm::dot(segment,segment);
    if(lengthSquared<.000001f)
        return glm::length(p-a);
    float t=std::clamp(
        glm::dot(p-a,segment)/lengthSquared,
        0.0f,1.0f
    );
    return glm::length(
        p-(a+segment*t)
    );
}
static float planeCross(
    glm::vec2 a,
    glm::vec2 b
) {
    return a.x*b.y-a.y*b.x;
}
void buildPlaneCollision(
    const SceneAsset& asset
) {
    std::fill(
        planeCollisionGrid.begin(),
        planeCollisionGrid.end(),0
    );
    float scale=23.0f/3.5f;


    glm::mat4 pose=glm::translate(
        glm::mat4(1),
        glm::vec3(
        -11.0f,
        asset.size.y*scale*.5f,
        -5.0f
    )
    );
    pose=glm::rotate(
        pose,
        glm::radians(12.0f),
        glm::vec3(0,1,0)
    );
    pose=glm::scale(
        pose,
        glm::vec3(scale)
    );
    glm::mat4 transform=pose*asset.model;

    const float padding=.46f;
    for(const auto& mesh:asset.meshes) {
        std::vector<glm::vec2> projected;
        projected.reserve(
            mesh->vertices.size()
        );
        for(const auto& vertex:mesh->vertices) {
            glm::vec3 p=glm::vec3(
                transform*
                glm::vec4(vertex.Position,1)
            );
            projected.push_back(
                glm::vec2(p.x,p.z)
            );
        }
        for(size_t triangle=0;
            triangle+2<mesh->indices.size();
            triangle+=3) {
            glm::vec2 a=projected[
            mesh->indices[triangle]
            ];
            glm::vec2 b=projected[
            mesh->indices[triangle+1]
            ];
            glm::vec2 c=projected[
            mesh->indices[triangle+2]
            ];
            glm::vec2 low=
            glm::min(a,glm::min(b,c))-
            glm::vec2(padding);
            glm::vec2 high=
            glm::max(a,glm::max(b,c))+
            glm::vec2(padding);
            int minX=std::max(0,int(std::floor(
                (low.x-planeGridMinX)/planeGridCell
            )));
            int maxX=std::min(
                planeGridSize-1,
                int(std::floor(
                (high.x-planeGridMinX)/
                planeGridCell
            ))
            );
            int minZ=std::max(0,int(std::floor(
                (low.y-planeGridMinZ)/planeGridCell
            )));
            int maxZ=std::min(
                planeGridSize-1,
                int(std::floor(
                (high.y-planeGridMinZ)/
                planeGridCell
            ))
            );
            float area=planeCross(b-a,c-a);
            for(int gz=minZ;gz<=maxZ;gz++) {
                for(int gx=minX;gx<=maxX;gx++) {
                    int index=gz*planeGridSize+gx;
                    if(planeCollisionGrid[index])
                        continue;
                    glm::vec2 point(
                        planeGridMinX+
                        (gx+.5f)*planeGridCell,
                        planeGridMinZ+
                        (gz+.5f)*planeGridCell
                    );
                    float ab=planeCross(
                        b-a,point-a
                    );
                    float bc=planeCross(
                        c-b,point-b
                    );
                    float ca=planeCross(
                        a-c,point-c
                    );
                    bool inside=
                    std::abs(area)>.000001f &&
                    (
                        (ab>=0 && bc>=0 && ca>=0) ||
                        (ab<=0 && bc<=0 && ca<=0)
                    );
                    if(inside ||
                        planeSegmentDistance(point,a,b)<padding ||
                        planeSegmentDistance(point,b,c)<padding ||
                        planeSegmentDistance(point,c,a)<padding) {
                        planeCollisionGrid[index]=1;
                    }
                }
            }
        }
    }
    int occupied=0;
    for(unsigned char cell:planeCollisionGrid)
        if(cell) occupied++;
    planeCollisionReady=occupied>0;
}
bool planeCanWalkTo(glm::vec3 position) {
    if(planeCollisionReady) {
        int gx=int(std::floor(
            (position.x-planeGridMinX)/
            planeGridCell
        ));
        int gz=int(std::floor(
            (position.z-planeGridMinZ)/
            planeGridCell
        ));
        if(gx>=0 && gx<planeGridSize &&
            gz>=0 && gz<planeGridSize) {
            if(planeCollisionGrid[
                gz*planeGridSize+gx
            ]) return false;
        }
    } else {

        if(position.x>-22.18f &&
            position.x<-1.52f &&
            position.z>-10.48f &&
            position.z<-.52f)
        return false;
    }
    return true;
}
