#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSplitter>
#include "utility.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const ConnectionParams &params, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void executeQuery();
    void clearHistory();
    void onTableClicked(const QModelIndex &index);
    void onQueryHistoryClicked(const QModelIndex &index);

private:
    bool        connectToDb();
    void        setupTableViews();
    void        setupSplitters();
    void        refreshTableList();
    void        refreshTableContents();
    void        refreshQueryHistory();
    void        addQueryToHistory(const QString &queryText);
    void        executeSingle(const QString &queryText, bool showResult);
    QStringList splitScript(const QString &script);
    QString     extractTableNameFromDropQuery(const QString &queryText);

    Ui::MainWindow   *ui;
    QSqlDatabase      _db;
    ConnectionParams  _params;
    QString           _tableName;

    QSqlQueryModel *_tablesModel       = nullptr;
    QSqlQueryModel *_queryHistoryModel = nullptr;
    QSqlQueryModel *_contentsModel     = nullptr;
};

#endif // MAINWINDOW_H