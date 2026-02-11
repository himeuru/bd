#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>
#include <QTimer>
#include <QRegularExpression>

MainWindow::MainWindow(const ConnectionParams &params, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , _params(params) // Инициализируем параметры
{
    ui->setupUi(this);
    setWindowTitle("AbuDabinder - Database Manager");

    if (!connectToDb()) {
        // Если не подключились, закрываемся через таймер (так как это конструктор)
        QTimer::singleShot(0, this, &MainWindow::close);
        return;
    }

    setupTableViews();

    connect(ui->pb_executeQuery, &QPushButton::clicked, this, &MainWindow::executeQuery);
    connect(ui->tableView_tables, &QTableView::doubleClicked, this, &MainWindow::onTableClicked);
    connect(ui->tableView_Query, &QTableView::doubleClicked, this, &MainWindow::onQueryHistoryClicked);
}

MainWindow::~MainWindow() {
    delete ui;
}

bool MainWindow::connectToDb()
{
    // Добавляем БД. Если подключение с таким именем уже есть - используем его.
    if (QSqlDatabase::contains("AbuConnection")) {
        _db = QSqlDatabase::database("AbuConnection");
    } else {
        _db = QSqlDatabase::addDatabase("QPSQL", "AbuConnection");
    }

    _db.setHostName(_params._hostName);
    _db.setPort(_params._port);
    _db.setDatabaseName(_params._dbName);
    _db.setUserName(_params._username);
    _db.setPassword(_params._password);

    if (!_db.open()) {
        QMessageBox::critical(this, "Ошибка подключения",
                              "Не удалось подключиться:\n" + _db.lastError().text());
        return false;
    }

    // Создаем таблицу истории, если её нет
    QSqlQuery query(_db);
    query.exec("CREATE TABLE IF NOT EXISTS query_history ("
               "id SERIAL PRIMARY KEY, "
               "query_text TEXT NOT NULL, "
               "timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP)");

    return true;
}
void MainWindow::setupTableViews()
{
    _tablesModel = new QSqlQueryModel(this);
    refreshTableList();
    ui->tableView_tables->setModel(_tablesModel);
    ui->tableView_tables->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView_tables->setSelectionBehavior(QAbstractItemView::SelectRows);
    _tablesModel->setHeaderData(0, Qt::Horizontal, "Таблица");

    _queryHistoryModel = new QSqlQueryModel(this);
    ui->tableView_Query->setModel(_queryHistoryModel);
    ui->tableView_Query->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView_Query->setSelectionBehavior(QAbstractItemView::SelectRows);
    _queryHistoryModel->setHeaderData(0, Qt::Horizontal, "Выполненные запросы");

    _contentsModel = new QSqlQueryModel(this);
    ui->tableView_contents->setModel(_contentsModel);

    refreshQueryHistory();
}

void MainWindow::executeQuery()
{
    QString queryText = ui->textEdit->toPlainText().trimmed();

    if (queryText.isEmpty())
    {
        QMessageBox::warning(this, "Предупреждение", "Введите SQL запрос");
        return;
    }

    bool isCreateTableQuery = queryText.contains(QRegularExpression(
        "^CREATE\\s+TABLE", QRegularExpression::CaseInsensitiveOption
        ));

    bool isDropTableQuery = queryText.contains(QRegularExpression(
        "^DROP\\s+TABLE", QRegularExpression::CaseInsensitiveOption
        ));

    bool isSelectQuery = queryText.contains(QRegularExpression(
        "^SELECT", QRegularExpression::CaseInsensitiveOption
        ));

    bool isTruncateQuery = queryText.contains(QRegularExpression(
        "^TRUNCATE", QRegularExpression::CaseInsensitiveOption
        ));

    QSqlQuery query(_db);

    bool isExplainAnalyze = queryText.contains(QRegularExpression(
        "^EXPLAIN\\s+ANALYZE", QRegularExpression::CaseInsensitiveOption
        ));

    query.exec("BEGIN");

    bool success = query.exec(queryText);

    if (!success)
    {
        query.exec("ROLLBACK");
        QMessageBox::critical(this, "Ошибка запроса",
                              "Ошибка выполнения запроса:\n" + query.lastError().text());
        return;
    }

    query.exec("COMMIT");

    addQueryToHistory(queryText);

    if (isCreateTableQuery)
    {
        refreshTableList();
        statusBar()->showMessage("Таблица создана успешно");
    }
    else if (isDropTableQuery || isTruncateQuery)
    {
        QString droppedTableName = extractTableNameFromDropQuery(queryText);

        if (!droppedTableName.isEmpty() && _tableName == droppedTableName) {
            _tableName.clear();
            ui->label_Contents->setText("Содержимое таблицы");
            _contentsModel->clear();
        }

        refreshTableList();
        statusBar()->showMessage(isDropTableQuery ? "Таблица удалена успешно" : "Таблица очищена");
    }
    else if (isSelectQuery || isExplainAnalyze)
    {
        _contentsModel->setQuery(queryText, _db);
        ui->label_Contents->setText(isExplainAnalyze ? "Результат EXPLAIN ANALYZE" : "Результат SELECT запроса");
        ui->tableView_contents->resizeColumnsToContents();

        QString message = isExplainAnalyze ? "EXPLAIN ANALYZE выполнен" :
                              "SELECT запрос выполнен. Найдено записей: " + QString::number(_contentsModel->rowCount());
        statusBar()->showMessage(message);
    }
    else
    {
        if (!_tableName.isEmpty())
        {
            refreshTableContents();
        }
        statusBar()->showMessage("Запрос выполнен успешно");
    }
}

QString MainWindow::extractTableNameFromDropQuery(const QString &queryText)
{
    QRegularExpression dropRegex("DROP\\s+TABLE(?:\\s+IF\\s+EXISTS)?\\s+([\\w_]+)",
                                 QRegularExpression::CaseInsensitiveOption);

    QRegularExpression truncateRegex("TRUNCATE\\s+TABLE?\\s+([\\w_]+)",
                                     QRegularExpression::CaseInsensitiveOption);

    QRegularExpressionMatch dropMatch = dropRegex.match(queryText);
    if (dropMatch.hasMatch()) {
        return dropMatch.captured(1).trimmed();
    }

    QRegularExpressionMatch truncateMatch = truncateRegex.match(queryText);
    if (truncateMatch.hasMatch()) {
        return truncateMatch.captured(1).trimmed();
    }

    return QString();
}

void MainWindow::addQueryToHistory(const QString& queryText)
{
    QSqlQuery historyQuery(_db);
    historyQuery.prepare("INSERT INTO query_history (query_text) VALUES (?)");
    historyQuery.addBindValue(queryText);

    if (!historyQuery.exec()) {
        qDebug() << "Error adding query to history:" << historyQuery.lastError().text();
    }

    refreshQueryHistory();
}

void MainWindow::refreshQueryHistory()
{
    _queryHistoryModel->setQuery("SELECT query_text FROM query_history ORDER BY timestamp DESC", _db);
    if (_queryHistoryModel->lastError().isValid()) {
        qDebug() << "Error refreshing query history:" << _queryHistoryModel->lastError().text();
    }
    _queryHistoryModel->setHeaderData(0, Qt::Horizontal, "Выполненные запросы");
}

void MainWindow::refreshTableList()
{
    QString query = "SELECT table_name FROM information_schema.tables "
                    "WHERE table_schema = 'public' "
                    "AND table_type = 'BASE TABLE' "
                    "AND table_name != 'query_history' "
                    "ORDER BY table_name";

    _tablesModel->setQuery(query, _db);

    if (_tablesModel->lastError().isValid()) {
        qDebug() << "Error refreshing table list:" << _tablesModel->lastError().text();
    }
}

void MainWindow::onTableClicked(const QModelIndex &index)
{
    if (!index.isValid()) return;

    _tableName = index.data().toString();
    refreshTableContents();
}

void MainWindow::onQueryHistoryClicked(const QModelIndex &index)
{
    if (!index.isValid()) return;

    QString queryText = index.data().toString();

    ui->textEdit->setPlainText(queryText);

    QTextCursor cursor = ui->textEdit->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->textEdit->setTextCursor(cursor);

    ui->textEdit->setFocus();

    statusBar()->showMessage("Запрос скопирован в редактор", 3000);
}

void MainWindow::refreshTableContents()
{
    if (_tableName.isEmpty())
    {
        return;
    }

    QString queryString = QString("SELECT * FROM \"%1\"").arg(_tableName);
    _contentsModel->setQuery(queryString, _db);

    if (_contentsModel->lastError().isValid())
    {
        QMessageBox::warning(this, "Ошибка",
                             "Не удалось загрузить данные таблицы:\n" +
                                 _contentsModel->lastError().text());
        return;
    }

    ui->label_Contents->setText(QString("Содержимое таблицы: %1").arg(_tableName));
    ui->tableView_contents->resizeColumnsToContents();

    statusBar()->showMessage(QString("Таблица: %1. Записей: %2")
                                 .arg(_tableName)
                                 .arg(_contentsModel->rowCount()));
}
