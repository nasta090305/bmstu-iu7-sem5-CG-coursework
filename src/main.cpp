#include "objects/BaseObject.hpp"

#include "mainwindow.h"
#include <QtWidgets/QApplication>

#include "objects/MeshObject/MeshObject.hpp"
#include <iostream>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    mainwindow w;
    w.show();
    return a.exec();
}

/*int main()
{
    GenCurve curve = { {25, 200, 0}, {100, 175, 0}, {50, 100, 0}, {75, 50, 0} };
    MeshObject obj(curve, { 0, 0, 0 });

    for (auto tmp : obj.getVertices())
        std::cout << "[" << tmp[0] << ", " << tmp[1] << ", " << tmp[2] << "], ";

    std::cout << std::endl << std::endl;

    for (auto tmp : obj.getMesh().get_polygons()) {
        std::cout << "[";
        for (auto vertex : tmp)
            if (vertex != tmp[tmp.size() - 1])
                std::cout << vertex << ", ";
            else
                std::cout << vertex;
        std::cout << "], ";
    }
}*/
