#ifndef AUTHORIZATIONDIALOG_H
#define AUTHORIZATIONDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QUrl>


#include "utility.h"

namespace Ui {
class AuthorizationDialog;
}

class AuthorizationDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AuthorizationDialog(QWidget *parent = nullptr);
    ~AuthorizationDialog();

    bool             isConnected() const noexcept { return is_connected; }
    ConnectionParams getParams()   const noexcept { return _params; }

private slots:
    void onOkClicked();
    void onCancelClicked();

private:
    Ui::AuthorizationDialog *ui;

    QLineEdit *m_db_name_line_edit   = nullptr;
    QLineEdit *m_user_name_line_edit = nullptr;
    QLineEdit *m_host_line_edit      = nullptr;
    QSpinBox  *m_port_spin_box       = nullptr;
    QLineEdit *m_passsword_line_edit = nullptr;

    bool             is_connected    = false;
    ConnectionParams _params;
};

#endif // AUTHORIZATIONDIALOG_H
