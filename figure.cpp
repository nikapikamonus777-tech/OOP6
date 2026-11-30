
#include "figure.h"
#include <cmath>
 
static const double PI = 3.1415;
 

Shape::Shape(double x0, double y0, double S, double k, double a)
    : x0(x0), y0(y0), S(S), k(k), a(a) {}
 
Point Shape::Local(double u, double v) const {
    Point p = { x0 + S * k * (u * std::cos(a) - v * std::sin(a)),
                y0 + S * k * (u * std::sin(a) + v * std::cos(a)) };
    return p;
}
 
void Shape::Poly(const std::vector<Point>& p, bool closed) const {
    for (size_t i = 0; i + 1 < p.size(); i++)
        DrawLine(p[i].x, p[i].y, p[i + 1].x, p[i + 1].y);
    if (closed)
        DrawLine(p.back().x, p.back().y, p.front().x, p.front().y);
}
 

void Circle::Draw() const {
    const double r = 0.53;                 
    std::vector<Point> p;
    for (int i = 0; i < 72; i++)
        p.push_back(Local(r * std::cos(2 * PI * i / 72), r * std::sin(2 * PI * i / 72)));
    Poly(p, true);
}
 

void Frame::Draw() const {
    std::vector<Point> p;
    for (int i = 0; i < 4; i++) {
        double ang = PI / 2 + a + i * PI / 2;
        Point A = { x0 + (S * k) * std::cos(ang), y0 + (S * k) * std::sin(ang) };
        p.push_back(A);
    }
    Poly(p, true);
    DrawLine(p[0].x, p[0].y, p[2].x, p[2].y);   
    DrawLine(p[1].x, p[1].y, p[3].x, p[3].y);
}
 

void Branches::Draw() const {
    for (int i = 0; i < 4; i++) {
        double er_u = std::cos(i * PI / 2), er_v = std::sin(i * PI / 2);  
        double et_u = -er_v,                et_v = er_u;                  
        std::vector<Point> p;
        p.push_back(Local(er_u + 0.46 * er_u, er_v + 0.46 * er_v));       
        p.push_back(Local(er_u + 0.24 * et_u, er_v + 0.24 * et_v));
        p.push_back(Local(er_u - 0.46 * er_u, er_v - 0.46 * er_v));       
        p.push_back(Local(er_u - 0.24 * et_u, er_v - 0.24 * et_v));
        Poly(p, true);
    }
}
 

void Petals::Draw() const {
    const double A  = 0.74;           
    const int    sx[4] = { -1, 1, 1, -1 };
    const int    sy[4] = {  1, 1, -1, -1 };
 
    for (int i = 0; i < 4; i++) {
        std::vector<Point> arc1, arc2;
        for (int j = 0; j <= 24; j++) {
            double t = (PI / 2) * j / 24;
            
            arc1.push_back(Local(sx[i] * A - A * sx[i] * std::sin(t), A * sy[i] * std::cos(t)));
            arc2.push_back(Local(A * sx[i] * std::cos(t), sy[i] * A - A * sy[i] * std::sin(t)));
        }
        
        double ang = std::atan2((double)sy[i], (double)sx[i]) + a;
        Point B = { x0 + (A * S * k) * std::sqrt(2.0) * std::cos(ang),
                    y0 + (A * S * k) * std::sqrt(2.0) * std::sin(ang) };
        arc1.front() = B;
        arc2.front() = B;
        Poly(arc1, false);
        Poly(arc2, false);
    }
}
 

Figure::Figure(double x0, double y0, double S, double k, double a)
    : Shape(x0, y0, S, k, a),
      circle(x0, y0, S, k, a), frame(x0, y0, S, k, a),
      branches(x0, y0, S, k, a), petals(x0, y0, S, k, a) {}    
void Figure::Draw() const {
    circle.Draw();
    frame.Draw();
    branches.Draw();
    petals.Draw();
}
 

void Figure::MoveX(int dx) {
    Shape::MoveX(dx);
    circle.MoveX(dx); frame.MoveX(dx); branches.MoveX(dx); petals.MoveX(dx);
}
void Figure::MoveY(int dy) {
    Shape::MoveY(dy);
    circle.MoveY(dy); frame.MoveY(dy); branches.MoveY(dy); petals.MoveY(dy);
}
void Figure::Rotate(double da) {
    Shape::Rotate(da);
    circle.Rotate(da); frame.Rotate(da); branches.Rotate(da); petals.Rotate(da);
}