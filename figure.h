
#ifndef FIGURE_H
#define FIGURE_H
 
#include <vector>
 
struct Point { double x, y; };
void DrawLine(double x1, double y1, double x2, double y2);
 

class Shape {
protected:
    double x0, y0;  // центр
    double S;       // розмір
    double k;       // масштаб
    double a;       // кут повороту (радіани)
 
    Point Local(double u, double v) const;                
    void Poly(const std::vector<Point>& p, bool closed) const;  
public:
    Shape(double x0, double y0, double S, double k = 1.0, double a = 0.0);
    virtual ~Shape() {}
 
    virtual void Draw() const = 0;
    virtual void MoveX(int dx) { x0 += dx; }
    virtual void MoveY(int dy) { y0 += dy; }
    virtual void Rotate(double da) { a += da; }
};
 

class Circle : public Shape {     
public:
    Circle(double x0, double y0, double S, double k, double a) : Shape(x0, y0, S, k, a) {}
    void Draw() const override;
};
 
class Frame : public Shape {       
public:
    Frame(double x0, double y0, double S, double k, double a) : Shape(x0, y0, S, k, a) {}
    void Draw() const override;
};
 
class Branches : public Shape {
public:
    Branches(double x0, double y0, double S, double k, double a) : Shape(x0, y0, S, k, a) {}
    void Draw() const override;
};
 
class Petals : public Shape {      
public:
    Petals(double x0, double y0, double S, double k, double a) : Shape(x0, y0, S, k, a) {}
    void Draw() const override;
};
 

class Figure : public Shape {
    Circle   circle;
    Frame    frame;
    Branches branches;
    Petals   petals;
public:
    Figure(double x0, double y0, double S, double k = 1.0, double a = 0.0);
 
    void Draw() const override;
    void MoveX(int dx) override;
    void MoveY(int dy) override;
    void Rotate(double da) override;
};
 
#endif
 