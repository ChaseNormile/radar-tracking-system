#include "target.h"

Target::Target(
    int id,
    double x,
    double y,
    double velocityX,
    double velocityY
)
    : id_(id),
      x_(x),
      y_(y),
      velocityX_(velocityX),
      velocityY_(velocityY)
{
}

void Target::update(double deltaTimeSeconds)
{
    x_ += velocityX_ * deltaTimeSeconds;
    y_ += velocityY_ * deltaTimeSeconds;
}

int Target::getId() const
{
    return id_;
}

double Target::getX() const
{
    return x_;
}

double Target::getY() const
{
    return y_;
}

double Target::getVelocityX() const
{
    return velocityX_;
}

double Target::getVelocityY() const
{
    return velocityY_;
}