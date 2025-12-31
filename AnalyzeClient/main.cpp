#include "AnalyzeClient.h"
#include <QtWidgets/QApplication>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    AnalyzeClient window;
    window.show();
    return app.exec();
}