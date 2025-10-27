#include "../../core/physics.h"

btRigidBody* Physics::terrainColl(
    const std::vector<GLfloat>& vertices, 
    const std::vector<GLuint>& indices,
    const btVector3& position)
{
    btTriangleMesh* triMesh = new btTriangleMesh();

    for (size_t i = 0; i < indices.size(); i += 3) {
        int i0 = indices[i] * 3;
        int i1 = indices[i + 1] * 3;
        int i2 = indices[i + 2] * 3;

        btVector3 v0(vertices[i0],     vertices[i0 + 1],     vertices[i0 + 2]);
        btVector3 v1(vertices[i1],     vertices[i1 + 1],     vertices[i1 + 2]);
        btVector3 v2(vertices[i2],     vertices[i2 + 1],     vertices[i2 + 2]);

        triMesh->addTriangle(v0, v1, v2);
    }

    btBvhTriangleMeshShape* terrainShape = new btBvhTriangleMeshShape(triMesh, true);

    btTransform transform;
    transform.setIdentity();
    transform.setOrigin(position);

    btDefaultMotionState* motionState = new btDefaultMotionState(transform);

    btRigidBody::btRigidBodyConstructionInfo rbInfo(
        0.0f, motionState, terrainShape, btVector3(0, 0, 0));

    btRigidBody* body = new btRigidBody(rbInfo);
    dynamicsWorld->addRigidBody(body);

    return body;
}



btRigidBody* Physics::cubeColl(glm::vec3 cubePos, glm::vec3 rotAxis, float rotAng, glm::vec3 scale, float mass) {
    btCollisionShape* cubeShape = new btBoxShape(btVector3(scale.x, scale.y, scale.z));

    btTransform startTransform;
    startTransform.setIdentity();
    startTransform.setOrigin(btVector3(cubePos.x, cubePos.y, cubePos.z));

    btQuaternion rotation(btVector3(rotAxis.x, rotAxis.y, rotAxis.z), btRadians(rotAng));
    startTransform.setRotation(rotation);

    btScalar mass1 = mass;
    btVector3 inertia(0, 0, 0);
    cubeShape->calculateLocalInertia(mass1, inertia);

    btDefaultMotionState* motionState = new btDefaultMotionState(startTransform);
    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, motionState, cubeShape, inertia);
    btRigidBody* cubeBody = new btRigidBody(rbInfo);

    cubeBody->setCcdMotionThreshold(0.01f);
    cubeBody->setCcdSweptSphereRadius(0.2f);
    cubeBody->setRestitution(0.0f);
    cubeBody->setFriction(1.0f);

    dynamicsWorld->addRigidBody(cubeBody);

	return cubeBody;
}

btRigidBody* Physics::CreateSphere(const glm::vec3& pos, float radius, bool dynamic) {
    btCollisionShape* shape = new btSphereShape(radius);

    btTransform transform;
    transform.setIdentity();
    transform.setOrigin(btVector3(pos.x, pos.y, pos.z));

    btScalar mass = dynamic ? 1.0f : 0.0f;
    btVector3 inertia(0, 0, 0);
    if (dynamic)
        shape->calculateLocalInertia(mass, inertia);

    btDefaultMotionState* motionState = new btDefaultMotionState(transform);
    btRigidBody::btRigidBodyConstructionInfo info(mass, motionState, shape, inertia);
    btRigidBody* body = new btRigidBody(info);

    body->setCcdMotionThreshold(0.01f);
    body->setCcdSweptSphereRadius(0.2f);
    body->setRestitution(0.0f);
    body->setFriction(1.0f);

    dynamicsWorld->addRigidBody(body);

    return body;
}

void Physics::stepSim(float deltaTime) {
	dynamicsWorld->stepSimulation(deltaTime, 10, 1.0f / 240.0f);
}

glm::mat4 Physics::BulletToGlmMatrix(const btTransform& trans)
{
    glm::mat4 model(1.0f);
    btScalar matrix[16];
    trans.getOpenGLMatrix(matrix);
    model = glm::make_mat4(matrix);
    return model;
}

btRigidBody* Physics::createRigidBodyFromHull(
    btConvexHullShape* hull,
    const glm::vec3& position,
    bool isDynamic,
    float mass
) {
    if (!hull) {

        hull = new btConvexHullShape();
        hull->addPoint(btVector3(0.5f, 0.5f, 0.5f));
    }

    btVector3 localInertia(0, 0, 0);
    if (isDynamic && mass > 0.0f) {
        hull->calculateLocalInertia(mass, localInertia);
    } else {
        mass = 0.0f;
    }

    btTransform transform;
    transform.setIdentity();
    transform.setOrigin(btVector3(position.x, position.y, position.z));

    btDefaultMotionState* motionState = new btDefaultMotionState(transform);

    btRigidBody::btRigidBodyConstructionInfo rbInfo(mass, motionState, hull, localInertia);
    btRigidBody* body = new btRigidBody(rbInfo);

    dynamicsWorld->addRigidBody(body);
    return body;
}

