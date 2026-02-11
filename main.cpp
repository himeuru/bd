#include "mainwindow.h"
#include "authorizationdialog.h"
#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 1. Запускаем диалог авторизации
    AuthorizationDialog authDialog;
    if (authDialog.exec() != QDialog::Accepted) {
        return 0; // Пользователь нажал "Отмена" или закрыл окно
    }

    // 2. Получаем параметры, если авторизация прошла (формально просто нажали ОК)
    ConnectionParams params = authDialog.getParams();

    // 3. Передаем параметры в главное окно
    MainWindow w(params);
    w.show();

    return a.exec();
}
