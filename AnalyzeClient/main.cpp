#include "AnalyzeClient.h"
#include <QtWidgets/QApplication>
#include <future>
#include <iostream>
#include <chrono>
class Base {
public:
    void run(int a, int b) {
        std::cout << " ia am in  a differnet apj[opasdjopsdj";
    }
};

int main(int argc, char* argv[])
{
    Base b;

    // here create a thread to run the Key Listener
    std::future<void> keyListener = std::async(std::launch::async, 
        [&b]() 
        {
            b.run(10, 20);
        }
    );

    QApplication app(argc, argv);
    AnalyzeClient window;
    window.show();
    return app.exec();
}