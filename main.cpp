#include <QApplication>
#include <QWidget>
#include "Matrix.h"
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget window;
    window.resize(250, 150);
    window.setWindowTitle("MatrixLab");
    window.show();
    return app.exec();
}