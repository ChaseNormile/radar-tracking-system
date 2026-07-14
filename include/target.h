#ifndef TARGET_H
#define TARGET_H

class Target
{
public:
    Target(
        int id,
        double positionX,
        double positionY,
        double velocityX,
        double velocityY);

    void update(double deltaTimeSeconds);

    int getId() const;
    double getX() const;
    double getY() const;
    double getVelocityX() const;
    double getVelocityY() const;

private:
    int id_;
    double x_;
    double y_;
    double velocityX_;
    double velocityY_;
};

#endif