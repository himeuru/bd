#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include "utility.h" // Важно подключить

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // Изменили конструктор
    explicit MainWindow(const ConnectionParams &params, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void executeQuery();
    void onTableClicked(const QModelIndex &index);
    void onQueryHistoryClicked(const QModelIndex &index);

private:
    bool connectToDb(); // Функция теперь использует поле _params
    void setupTableViews();
    void refreshTableList();
    void refreshTableContents();
    void refreshQueryHistory();
    void addQueryToHistory(const QString& queryText);
    QString extractTableNameFromDropQuery(const QString &queryText);

    Ui::MainWindow *ui;
    QSqlDatabase _db;
    ConnectionParams _params; // Храним параметры
    QString _tableName;

    QSqlQueryModel* _tablesModel;
    QSqlQueryModel* _queryHistoryModel;
    QSqlQueryModel* _contentsModel;
};
#endif // MAINWINDOW_H
