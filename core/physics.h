#ifndef PHYSICS_H
#define PHYSICS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "bullet/btBulletCollisionCommon.h"
#include "bullet/btBulletDynamicsCommon.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include <vector>

class Physics {
private:
    btCompoundShape* staticCompoundShape = nullptr;

    btBroadphaseInterface* broadphase = new btDbvtBroadphase();
    btDefaultCollisionConfiguration* collisionConfiguration = new btDefaultCollisionConfiguration();
    btCollisionDispatcher* dispatcher = new btCollisionDispatcher(collisionConfiguration);
    btSequentialImpulseConstraintSolver* solver = new btSequentialImpulseConstraintSolver;


public:
    btDiscreteDynamicsWorld* dynamicsWorld = new btDiscreteDynamicsWorld(dispatcher, broadphase, solver, collisionConfiguration);

    btRigidBody* terrainColl(const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices, const btVector3& position = btVector3(0.0f, -5.0f, 0.0f));
    btRigidBody* cubeColl(glm::vec3 cubePos, glm::vec3 rotAxis, float rotAng, glm::vec3 scale = glm::vec3(0.5f), float mass = 1.0f);
    btRigidBody* CreateSphere(const glm::vec3& pos, float radius, bool dynamic);
    btRigidBody* createRigidBodyFromHull(btConvexHullShape* hull,const glm::vec3& position,bool isDynamic,float mass = 1.0f); 

    void stepSim(float deltaTime);
    glm::mat4 BulletToGlmMatrix(const btTransform& trans);
};



#endif
