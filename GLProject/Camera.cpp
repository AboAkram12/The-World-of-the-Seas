#include "Camera.h"
#include "MarineLab/MarineLab.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <cmath>

static float getGroundHeight(float x, float z)
{
    return
        0.8f * std::sin(0.12f * x) *
        std::cos(0.12f * z)
        +
        0.3f * std::sin(0.25f * z);
}

void Camera::updateGroundHeight()
{
    float verticalOffset = position.y - baseHeight;

    baseHeight =
        getGroundHeight(position.x, position.z)
        + 5.0f;

    position.y = baseHeight + verticalOffset;
}

Camera::Camera()
{
    position = glm::vec3(
        0.0f,
        getGroundHeight(0.0f, 5.0f) + 5.0f,
        5.0f
    );

    baseHeight = position.y;
    verticalMovementOffset = 0.0f;

    front = glm::vec3(0.0f, 0.0f, -1.0f);
    up = glm::vec3(0.0f, 1.0f, 0.0f);

    movementSpeed = 5.0f;

    yaw = -90.0f;
    pitch = 0.0f;

    currentLane = 0;
    targetX = 0.0f;
    laneChangeSpeed = 5.0f;

    jumping = false;
    sliding = false;

    jumpTimer = 0.0f;
    slideTimer = 0.0f;

    updateCameraDirection();
}

void Camera::updateCameraDirection()
{
    glm::vec3 direction;

    direction.x =
        cos(glm::radians(yaw)) *
        cos(glm::radians(pitch));

    direction.y = sin(glm::radians(pitch));

    direction.z =
        sin(glm::radians(yaw)) *
        cos(glm::radians(pitch));

    front = glm::normalize(direction);
}

void Camera::rotate(float xOffset, float yOffset)
{
    float sensitivity = 0.08f;

    yaw += xOffset * sensitivity;
    pitch += yOffset * sensitivity;

    pitch = glm::clamp(pitch, -89.0f, 89.0f);

    updateCameraDirection();
}

void Camera::resolveLabCollision(
    const glm::vec3& previousPosition
)
{
    if (!m_lab)
        return;

    // Collision detection will be connected to MarineLab
    // after its actual boundaries and collision interface
    // are known.
}

void Camera::moveForwardDistance(float distance)
{
    glm::vec3 prevPos = position;

    glm::vec3 horizontalFront =
        glm::normalize(glm::vec3(front.x, 0.0f, front.z));

    glm::vec3 nextPosition =
        position + horizontalFront * distance;

    nextPosition.x =
        glm::clamp(nextPosition.x, -49.0f, 49.0f);

    nextPosition.z =
        glm::clamp(nextPosition.z, -36.5f, 49.0f);

    position.x = nextPosition.x;
    position.z = nextPosition.z;

    updateGroundHeight();

    resolveLabCollision(prevPos);
}

void Camera::moveRight(float deltaTime)
{
    glm::vec3 prevPos = position;

    glm::vec3 horizontalFront =
        glm::normalize(glm::vec3(front.x, 0.0f, front.z));

    glm::vec3 right =
        glm::normalize(glm::cross(horizontalFront, up));

    position += right * movementSpeed * deltaTime;

    position.x =
        glm::clamp(position.x, -49.0f, 49.0f);

    position.z =
        glm::clamp(position.z, -33.5f, 49.0f);

    updateGroundHeight();

    resolveLabCollision(prevPos);
}

void Camera::moveLeft(float deltaTime)
{
    glm::vec3 prevPos = position;

    glm::vec3 horizontalFront =
        glm::normalize(glm::vec3(front.x, 0.0f, front.z));

    glm::vec3 right =
        glm::normalize(glm::cross(horizontalFront, up));

    position -= right * movementSpeed * deltaTime;

    position.x =
        glm::clamp(position.x, -49.0f, 49.0f);

    position.z =
        glm::clamp(position.z, -33.5f, 49.0f);

    updateGroundHeight();

    resolveLabCollision(prevPos);
}

void Camera::moveUp(float deltaTime)
{
    verticalMovementOffset +=
        movementSpeed * deltaTime;

    verticalMovementOffset =
        glm::clamp(verticalMovementOffset, -4.0f, 20.0f);

    position.y =
        baseHeight + verticalMovementOffset;
}

void Camera::moveDown(float deltaTime)
{
    verticalMovementOffset -=
        movementSpeed * deltaTime;

    verticalMovementOffset =
        glm::clamp(verticalMovementOffset, -4.0f, 20.0f);

    position.y =
        baseHeight + verticalMovementOffset;
}

void Camera::lookUp(float deltaTime)
{
    rotate(0.0f, 60.0f * deltaTime);
}

void Camera::lookDown(float deltaTime)
{
    rotate(0.0f, -60.0f * deltaTime);
}

void Camera::lookLeft(float deltaTime)
{
    rotate(-60.0f * deltaTime, 0.0f);
}

void Camera::lookRight(float deltaTime)
{
    rotate(60.0f * deltaTime, 0.0f);
}

void Camera::switchLaneLeft()
{
}

void Camera::switchLaneRight()
{
}

void Camera::updateLaneMovement(float deltaTime)
{
}

void Camera::startJump()
{
    if (jumping || sliding)
        return;

    jumping = true;
    jumpTimer = 0.0f;
}

void Camera::startSlide()
{
    if (jumping || sliding)
        return;

    sliding = true;
    slideTimer = 0.0f;
}

void Camera::updateActionMovement(float deltaTime)
{
    float actionOffset = 0.0f;

    if (jumping)
    {
        jumpTimer += deltaTime;

        float t = jumpTimer / jumpDuration;

        if (t >= 1.0f)
        {
            jumping = false;
            jumpTimer = 0.0f;
        }
        else
        {
            actionOffset =
                4.0f * jumpHeight * t * (1.0f - t);
        }
    }
    else if (sliding)
    {
        slideTimer += deltaTime;

        float t = slideTimer / slideDuration;

        if (t >= 1.0f)
        {
            sliding = false;
            slideTimer = 0.0f;
        }
        else
        {
            float slideAmount =
                std::sin(glm::pi<float>() * t);

            actionOffset =
                -slideHeight * slideAmount;
        }
    }

    position.y =
        baseHeight + verticalMovementOffset + actionOffset;
}

bool Camera::isJumping()
{
    return jumping;
}

bool Camera::isSliding()
{
    return sliding;
}

glm::mat4 Camera::getViewMatrix()
{
    return glm::lookAt(
        position,
        position + front,
        up
    );
}

glm::vec3 Camera::getPosition()
{
    return position;
}

void Camera::printPosition()
{
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Camera Position: "
              << "X = " << position.x
              << ", Y = " << position.y
              << ", Z = " << position.z
              << std::endl;
}