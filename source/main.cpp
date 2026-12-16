#include "Journal.h"
#ifdef JOURNAL_WITH_QT
#include "MainWindow.h"
#include <QApplication>
#endif

int main(int argc, char* argv[]) {
    std::string mode = argc > 1 ? argv[1] : "--cli";
    Journal journal;
    if (mode == "--cli") {
        journal.run();
        return 0;
    }
    if (mode == "--gui") {
#ifdef JOURNAL_WITH_QT
        QApplication app(argc, argv);
        journal.load();
        MainWindow window(journal);
        window.show();
        return app.exec();
#else
        std::cout << "Qt не подключён. Соберите проект с JOURNAL_WITH_QT=ON." << std::endl;
        return 1;
#endif
    }
    std::cout << "Запуск: journal --cli или journal --gui" << std::endl;
    return 1;
}
