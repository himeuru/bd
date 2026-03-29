#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>
#include <QTimer>
#include <QRegularExpression>
#include <QShortcut>
#include <QKeySequence>
#include <QHeaderView>

MainWindow::MainWindow(const ConnectionParams &params, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , _params(params)
{
    ui->setupUi(this);
    setWindowTitle("AbuDabinder - Database Manager");

    if (!connectToDb()) {
        QTimer::singleShot(0, this, &MainWindow::close);
        return;
    }

    setupTableViews();
    setupSplitters();

    connect(ui->pb_executeQuery, &QPushButton::clicked,
            this, &MainWindow::executeQuery);
    connect(ui->pb_clearHistory, &QPushButton::clicked,
            this, &MainWindow::clearHistory);

    QShortcut *shortcut = new QShortcut(QKeySequence("Ctrl+Return"), this);
    connect(shortcut, &QShortcut::activated, this, &MainWindow::executeQuery);

    connect(ui->tableView_tables, &QTableView::doubleClicked,
            this, &MainWindow::onTableClicked);
    connect(ui->tableView_Query,  &QTableView::doubleClicked,
            this, &MainWindow::onQueryHistoryClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ── Разбивает SQL-скрипт на отдельные инструкции ──────────────
// Понимает $$ блоки (тело функций plpgsql) — внутри них ; не разделитель
QStringList MainWindow::splitScript(const QString &script)
{
    QStringList statements;
    QString     current;
    bool        inDollar = false;   // находимся ли внутри $$ ... $$
    int         i        = 0;

    while (i < script.size()) {
        // Проверяем начало/конец $$ блока
        if (i + 1 < script.size() &&
            script[i] == '$' && script[i + 1] == '$')
        {
            inDollar = !inDollar;
            current += "$$";
            i += 2;
            continue;
        }

        // Точка с запятой вне $$ блока — конец инструкции
        if (script[i] == ';' && !inDollar) {
            QString stmt = current.trimmed();
            if (!stmt.isEmpty())
                statements << stmt;
            current.clear();
            i++;
            continue;
        }

        current += script[i];
        i++;
    }

    // Последняя инструкция без ; в конце
    QString stmt = current.trimmed();
    if (!stmt.isEmpty())
        statements << stmt;

    return statements;
}

void MainWindow::setupSplitters()
{
    if (auto *l = centralWidget()->layout())
        l->setContentsMargins(6, 6, 6, 6);

    for (auto *w : findChildren<QWidget*>(QRegularExpression(
             "widget_(tables|contents|history|query_area)")))
        if (w->layout())
            w->layout()->setContentsMargins(0, 0, 0, 0);

    if (auto *s = findChild<QSplitter*>("splitter_main"))
        s->setSizes({450, 250});
    if (auto *s = findChild<QSplitter*>("splitter_top"))
        s->setSizes({150, 550, 300});
}

bool MainWindow::connectToDb()
{
    if (QSqlDatabase::contains("AbuConnection"))
        _db = QSqlDatabase::database("AbuConnection");
    else
        _db = QSqlDatabase::addDatabase("QPSQL", "AbuConnection");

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

    QSqlQuery q(_db);
    q.exec("CREATE TABLE IF NOT EXISTS query_history ("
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
    ui->tableView_tables->horizontalHeader()->setStretchLastSection(true);

    _queryHistoryModel = new QSqlQueryModel(this);
    ui->tableView_Query->setModel(_queryHistoryModel);
    ui->tableView_Query->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView_Query->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_Query->horizontalHeader()->setStretchLastSection(true);

    _contentsModel = new QSqlQueryModel(this);
    ui->tableView_contents->setModel(_contentsModel);
    ui->tableView_contents->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->tableView_contents->horizontalHeader()->setStretchLastSection(false);
    ui->tableView_contents->setWordWrap(false);

    refreshQueryHistory();
}

void MainWindow::executeQuery()
{
    QString fullText = ui->textEdit->toPlainText().trimmed();
    if (fullText.isEmpty()) {
        QMessageBox::warning(this, "Предупреждение", "Введите SQL запрос");
        return;
    }

    QStringList statements = splitScript(fullText);

    // Один запрос — старый путь с отображением результата
    if (statements.size() == 1) {
        executeSingle(statements.first(), true);
        return;
    }

    // Несколько инструкций — скриптовый режим
    int  total   = statements.size();
    int  done    = 0;
    bool hasError = false;

    QSqlQuery q(_db);
    for (const QString &stmt : statements) {
        if (!q.exec(stmt)) {
            QMessageBox::critical(this, "Ошибка скрипта",
                                  QString("Инструкция %1 из %2:\n%3\n\nSQL:\n%4")
                                      .arg(done + 1).arg(total)
                                      .arg(q.lastError().text())
                                      .arg(stmt.left(300)));
            hasError = true;
            break;
        }
        done++;
    }

    addQueryToHistory(fullText);
    refreshTableList();

    if (!hasError) {
        statusBar()->showMessage(
            QString("Скрипт выполнен: %1 инструкций").arg(done));
    }
}

void MainWindow::executeSingle(const QString &queryText, bool showResult)
{
    bool isCreateTable = queryText.contains(QRegularExpression("^CREATE\\s+TABLE",
                                                               QRegularExpression::CaseInsensitiveOption));
    bool isDropTable   = queryText.contains(QRegularExpression("^DROP\\s+TABLE",
                                                             QRegularExpression::CaseInsensitiveOption));
    bool isSelect      = queryText.contains(QRegularExpression("^SELECT",
                                                          QRegularExpression::CaseInsensitiveOption));
    bool isTruncate    = queryText.contains(QRegularExpression("^TRUNCATE",
                                                            QRegularExpression::CaseInsensitiveOption));
    bool isExplain     = queryText.contains(QRegularExpression("^EXPLAIN",
                                                           QRegularExpression::CaseInsensitiveOption));

    QSqlQuery query(_db);
    query.exec("BEGIN");

    if (!query.exec(queryText)) {
        query.exec("ROLLBACK");
        QMessageBox::critical(this, "Ошибка запроса",
                              "Ошибка:\n" + query.lastError().text());
        return;
    }

    query.exec("COMMIT");
    addQueryToHistory(queryText);

    if (isCreateTable) {
        refreshTableList();
        statusBar()->showMessage("Таблица создана");
    } else if (isDropTable || isTruncate) {
        QString name = extractTableNameFromDropQuery(queryText);
        if (!name.isEmpty() && _tableName == name) {
            _tableName.clear();
            ui->label_Contents->setText("Содержимое таблицы");
            _contentsModel->clear();
        }
        refreshTableList();
        statusBar()->showMessage(isDropTable ? "Таблица удалена" : "Таблица очищена");
    } else if (isSelect || isExplain) {
        _contentsModel->setQuery(queryText, _db);
        while (_contentsModel->canFetchMore())
            _contentsModel->fetchMore();

        ui->label_Contents->setText(isExplain
                                        ? "Результат EXPLAIN ANALYZE" : "Результат SELECT");

        if (isExplain)
            ui->tableView_contents->horizontalHeader()
                ->setSectionResizeMode(0, QHeaderView::Stretch);
        else
            ui->tableView_contents->resizeColumnsToContents();

        statusBar()->showMessage(isExplain
                                     ? "EXPLAIN выполнен"
                                     : QString("Найдено записей: %1").arg(_contentsModel->rowCount()));
    } else {
        if (!_tableName.isEmpty())
            refreshTableContents();
        statusBar()->showMessage("Запрос выполнен успешно");
    }
}

void MainWindow::clearHistory()
{
    auto btn = QMessageBox::question(this, "Очистка истории",
                                     "Очистить всю историю запросов?",
                                     QMessageBox::Yes | QMessageBox::No);
    if (btn != QMessageBox::Yes) return;

    QSqlQuery q(_db);
    if (!q.exec("DELETE FROM query_history")) {
        QMessageBox::warning(this, "Ошибка",
                             "Не удалось очистить историю:\n" + q.lastError().text());
        return;
    }
    refreshQueryHistory();
    statusBar()->showMessage("История запросов очищена", 3000);
}

QString MainWindow::extractTableNameFromDropQuery(const QString &queryText)
{
    QRegularExpression dropRe("DROP\\s+TABLE(?:\\s+IF\\s+EXISTS)?\\s+([\\w_]+)",
                              QRegularExpression::CaseInsensitiveOption);
    QRegularExpression truncRe("TRUNCATE\\s+TABLE?\\s+([\\w_]+)",
                               QRegularExpression::CaseInsensitiveOption);
    auto m = dropRe.match(queryText);
    if (m.hasMatch()) return m.captured(1).trimmed();
    m = truncRe.match(queryText);
    if (m.hasMatch()) return m.captured(1).trimmed();
    return {};
}

void MainWindow::addQueryToHistory(const QString &queryText)
{
    QSqlQuery q(_db);
    q.prepare("INSERT INTO query_history (query_text) VALUES (?)");
    q.addBindValue(queryText);
    if (!q.exec())
        qDebug() << "History error:" << q.lastError().text();
    refreshQueryHistory();
}

void MainWindow::refreshQueryHistory()
{
    _queryHistoryModel->setQuery(
        "SELECT query_text FROM query_history ORDER BY timestamp DESC", _db);
    _queryHistoryModel->setHeaderData(0, Qt::Horizontal, "Выполненные запросы");
}

void MainWindow::refreshTableList()
{
    _tablesModel->setQuery(
        "SELECT table_name FROM information_schema.tables "
        "WHERE table_schema = 'public' "
        "AND table_type = 'BASE TABLE' "
        "AND table_name != 'query_history' "
        "ORDER BY table_name", _db);
    _tablesModel->setHeaderData(0, Qt::Horizontal, "Таблица");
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
    ui->textEdit->setPlainText(index.data().toString());
    QTextCursor c = ui->textEdit->textCursor();
    c.movePosition(QTextCursor::End);
    ui->textEdit->setTextCursor(c);
    ui->textEdit->setFocus();
    statusBar()->showMessage("Запрос скопирован в редактор", 3000);
}

void MainWindow::refreshTableContents()
{
    if (_tableName.isEmpty()) return;
    _contentsModel->setQuery(
        QString("SELECT * FROM \"%1\"").arg(_tableName), _db);
    if (_contentsModel->lastError().isValid()) {
        QMessageBox::warning(this, "Ошибка",
                             "Не удалось загрузить таблицу:\n" +
                                 _contentsModel->lastError().text());
        return;
    }
    while (_contentsModel->canFetchMore())
        _contentsModel->fetchMore();
    ui->tableView_contents->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Interactive);
    ui->label_Contents->setText(QString("Содержимое таблицы: %1").arg(_tableName));
    ui->tableView_contents->resizeColumnsToContents();
    statusBar()->showMessage(QString("Таблица: %1 | Записей: %2")
                                 .arg(_tableName).arg(_contentsModel->rowCount()));
}