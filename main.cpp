#include "figure.h"
#include <iostream>
#include <fstream>
 
static std::ofstream svg;
 
void DrawLine(double x1, double y1, double x2, double y2) {
    svg << "<line x1=\"" << x1 << "\" y1=\"" << 500 - y1
        << "\" x2=\"" << x2 << "\" y2=\"" << 500 - y2 << "\"/>\n";
}
 
static void Save(const char* name, const Figure& f) {
    svg.open(name);
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"500\" height=\"500\">\n"
        << "<rect width=\"500\" height=\"500\" fill=\"white\"/>\n"
        << "<g stroke=\"black\" stroke-width=\"2\">\n";
    f.Draw();
    svg << "</g>\n</svg>\n";
    svg.close();
}
 
int main() {
    Figure f(250, 250, 150);
    Save("figure1.svg", f);
 
    f.MoveX(-60);
    f.MoveY(40);
    f.Rotate(3.1415/ 6);
    Save("figure2.svg", f);
    return 0;
}
 