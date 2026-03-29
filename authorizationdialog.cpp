#include "authorizationdialog.h"
#include "ui_authorizationdialog.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>

AuthorizationDialog::AuthorizationDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AuthorizationDialog)
{
    ui->setupUi(this);

    setWindowTitle("Подключение к базе данных");
    setFixedSize(400, 300);

    QLabel *db_name_label   = new QLabel(tr("Имя базы данных"), this);
    QLabel *user_name_label = new QLabel(tr("Имя пользователя"), this);
    QLabel *host_label      = new QLabel(tr("Хост"), this);
    QLabel *port_label      = new QLabel(tr("Порт"), this);
    QLabel *passsword_label = new QLabel(tr("Пароль"), this);

    m_db_name_line_edit = new QLineEdit(this);
    m_db_name_line_edit->setPlaceholderText("fn11_student");
    m_db_name_line_edit->setText("fn11_student");

    m_user_name_line_edit = new QLineEdit(this);
    m_user_name_line_edit->setPlaceholderText("student");
    m_user_name_line_edit->setText("student");

    m_host_line_edit = new QLineEdit(this);
    m_host_line_edit->setPlaceholderText("127.0.0.1");
    m_host_line_edit->setText("virtual.fn11.bmstu.ru");

    m_port_spin_box = new QSpinBox(this);
    m_port_spin_box->setRange(1, 10000);
    m_port_spin_box->setValue(5432);

    m_passsword_line_edit = new QLineEdit(this);
    m_passsword_line_edit->setEchoMode(QLineEdit::Password);

    QPushButton *ok_btn     = new QPushButton(tr("OK"), this);
    QPushButton *cancel_btn = new QPushButton(tr("Отмена"), this);

    connect(ok_btn, &QPushButton::clicked,
            this, &AuthorizationDialog::onOkClicked);
    connect(cancel_btn, &QPushButton::clicked,
            this, &AuthorizationDialog::onCancelClicked);


    connect(m_db_name_line_edit, &QLineEdit::returnPressed,
            this, &AuthorizationDialog::onOkClicked);
    connect(m_user_name_line_edit, &QLineEdit::returnPressed,
            this, &AuthorizationDialog::onOkClicked);
    connect(m_host_line_edit, &QLineEdit::returnPressed,
            this, &AuthorizationDialog::onOkClicked);
    connect(m_passsword_line_edit, &QLineEdit::returnPressed,
            this, &AuthorizationDialog::onOkClicked);

    QGridLayout *form_layout = new QGridLayout;
    form_layout->setContentsMargins(10, 10, 10, 10);
    form_layout->setSpacing(10);

    form_layout->addWidget(db_name_label, 0, 0);
    form_layout->addWidget(m_db_name_line_edit, 0, 1);

    form_layout->addWidget(user_name_label, 1, 0);
    form_layout->addWidget(m_user_name_line_edit, 1, 1);

    form_layout->addWidget(host_label, 2, 0);
    form_layout->addWidget(m_host_line_edit, 2, 1);

    form_layout->addWidget(port_label, 3, 0);
    form_layout->addWidget(m_port_spin_box, 3, 1);

    form_layout->addWidget(passsword_label, 4, 0);
    form_layout->addWidget(m_passsword_line_edit, 4, 1);

    QHBoxLayout *btn_layout = new QHBoxLayout;
    btn_layout->setSpacing(10);
    btn_layout->addStretch(1);
    btn_layout->addWidget(ok_btn);
    btn_layout->addWidget(cancel_btn);

    QVBoxLayout *main_layout = new QVBoxLayout(this);
    main_layout->addLayout(form_layout);
    main_layout->addStretch(1);
    main_layout->addLayout(btn_layout);

    m_db_name_line_edit->setFocus();
}

AuthorizationDialog::~AuthorizationDialog()
{
    delete ui;
}

void AuthorizationDialog::onOkClicked()
{
    QString dbName = m_db_name_line_edit->text().trimmed();

    if (dbName.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите имя базы данных");
        m_db_name_line_edit->setFocus();
        return;
    }
    _params._dbName   = dbName;
    _params._username = m_user_name_line_edit->text();
    _params._hostName = m_host_line_edit->text();
    _params._port     = m_port_spin_box->value();
    _params._password = m_passsword_line_edit->text();

    QUrl db_url;
    db_url.setScheme("postgresql");
    db_url.setHost(_params._hostName);
    db_url.setPort(_params._port);
    db_url.setUserName(_params._username);
    db_url.setPath("/" + _params._dbName);

    QMessageBox::information(
        this,
        tr("Подключение"),
        tr("Параметры подключения:\n"
           "База данных: %1\n"
           "Хост: %2\n"
           "Порт: %3\n"
           "Пользователь: %4")
            .arg(_params._dbName)
            .arg(_params._hostName)
            .arg(_params._port)
            .arg(_params._username));

    qDebug() << "Connection URL:" << db_url.toString(QUrl::RemovePassword);

    is_connected = true;
    accept();
}

void AuthorizationDialog::onCancelClicked()
{
    is_connected = false;
    reject();
}