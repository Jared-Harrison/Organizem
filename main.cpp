#include "GUI.h"
#include <QApplication>

// Simple main function to statup GUI
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    GUI window;
    window.show();
    return app.exec();
}
