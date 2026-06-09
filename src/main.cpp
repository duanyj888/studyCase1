#include "ui/mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    // Qt Widgets 应用入口：负责创建事件循环和主窗口。
    QApplication app(argc, argv);

    // MainWindow 只负责界面交互；具体识别流程交给 AppController 和服务层。
    MainWindow window;
    window.show();

    return app.exec();
}
