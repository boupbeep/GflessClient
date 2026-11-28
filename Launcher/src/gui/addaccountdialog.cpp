#include "addaccountdialog.h"
#include "ui_addaccountdialog.h"
#include <QFileDialog>
#include <QUuid>

AddAccountDialog::AddAccountDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AddAccountDialog)
{
    ui->setupUi(this);
    setWindowFlag(Qt::WindowContextHelpButtonHint, false);
}

AddAccountDialog::~AddAccountDialog()
{
    delete ui;
}

void AddAccountDialog::on_showPasswordCheckBox_stateChanged(int arg1)
{
    if (arg1)
        ui->passwordLineEdit->setEchoMode(QLineEdit::Normal);

    else
        ui->passwordLineEdit->setEchoMode(QLineEdit::Password);
}

const QString &AddAccountDialog::getPassword() const
{
    return password;
}

const QString &AddAccountDialog::getEmail() const
{
    return email;
}


void AddAccountDialog::on_loginButton_clicked()
{
    email = ui->emailLineEdit->text();
    password = ui->passwordLineEdit->text();
    identityPath = ui->identityPathLineEdit->text();
    useProxy = ui->proxyCheckBox->isChecked();
    proxyIp = ui->proxyIpLineEdit->text();
    socksPort = ui->socksPortLineEdit->text();
    proxyUsername = ui->proxyUsernameLineEdit->text();
    proxyPassword = ui->proxyPasswordLineEdit->text();
    customClientPath = ui->customGamePathLineEdit->text();
    installationId = ui->installationIdLineEdit->text();

    // When editing, an empty password keeps the current session
    if (email.isEmpty() || (password.isEmpty() && !editMode))
    {
        QMessageBox::critical(this, "Error", editMode ? "Email field is empty" : "Email or password field is empty");
        return;
    }

    if (useProxy && (proxyIp.isEmpty() || socksPort.isEmpty())) {
        QMessageBox::critical(this, "Error", "Proxy IP or Port is empty");
        return;
    }

    if (identityPath.isEmpty()) {
        QMessageBox::critical(this, "Error", "Identity path cannot be empty");
        return;
    }

    accept();
}

QString AddAccountDialog::getIdentityPath() const
{
    return identityPath;
}


void AddAccountDialog::on_selectIdentityButton_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "Select identity file", QDir::rootPath(), "(*.json)");

    if (path.isEmpty())
        return;

    ui->identityPathLineEdit->setText(path);
}


void AddAccountDialog::on_proxyCheckBox_stateChanged(int arg1)
{
    ui->proxyIpLabel->setEnabled(arg1);
    ui->proxyIpLineEdit->setEnabled(arg1);
    ui->socksPortLabel->setEnabled(arg1);
    ui->socksPortLineEdit->setEnabled(arg1);
    ui->proxyUsernameLineEdit->setEnabled(arg1);
    ui->proxyUsernameLabel->setEnabled(arg1);
    ui->proxyPasswordLineEdit->setEnabled(arg1);
    ui->proxyPasswordLabel->setEnabled(arg1);
}

QString AddAccountDialog::getProxyPassword() const
{
    return proxyPassword;
}

QString AddAccountDialog::getProxyUsername() const
{
    return proxyUsername;
}

QString AddAccountDialog::getProxyIp() const
{
    return proxyIp;
}

QString AddAccountDialog::getSocksPort() const
{
    return socksPort;
}

bool AddAccountDialog::getUseProxy() const
{
    return useProxy;
}


void AddAccountDialog::on_removeCustomGamePathButton_clicked()
{
    ui->customGamePathLineEdit->setText(QString());
}


void AddAccountDialog::on_selectCustomGamePathButton_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "Select custom game client", QDir::rootPath(), "(*.exe)");

    if (path.isEmpty())
        return;

    ui->customGamePathLineEdit->setText(path);
}

QString AddAccountDialog::getCustomClientPath() const
{
    return customClientPath;
}


void AddAccountDialog::on_installationIdButton_clicked()
{
    ui->installationIdLineEdit->setText(QUuid::createUuid().toString(QUuid::WithoutBraces));
}

QString AddAccountDialog::getInstallationId() const
{
    return installationId;
}

void AddAccountDialog::prefillForEdit(const QString &prefillEmail,
                                       const QString &prefillIdentityPath, const QString &prefillCustomClientPath,
                                       const QString &prefillInstallationId, bool prefillUseProxy,
                                       const QString &prefillProxyIp, const QString &prefillSocksPort,
                                       const QString &prefillProxyUsername, const QString &prefillProxyPassword)
{
    editMode = true;

    ui->emailLineEdit->setText(prefillEmail);
    ui->passwordLineEdit->clear();
    ui->passwordLineEdit->setPlaceholderText("Leave empty to keep the current session");
    ui->identityPathLineEdit->setText(prefillIdentityPath);
    ui->customGamePathLineEdit->setText(prefillCustomClientPath);
    ui->installationIdLineEdit->setText(prefillInstallationId);

    ui->proxyCheckBox->setChecked(prefillUseProxy);
    ui->proxyIpLabel->setEnabled(prefillUseProxy);
    ui->proxyIpLineEdit->setEnabled(prefillUseProxy);
    ui->socksPortLabel->setEnabled(prefillUseProxy);
    ui->socksPortLineEdit->setEnabled(prefillUseProxy);
    ui->proxyUsernameLabel->setEnabled(prefillUseProxy);
    ui->proxyUsernameLineEdit->setEnabled(prefillUseProxy);
    ui->proxyPasswordLabel->setEnabled(prefillUseProxy);
    ui->proxyPasswordLineEdit->setEnabled(prefillUseProxy);

    ui->proxyIpLineEdit->setText(prefillProxyIp);
    ui->socksPortLineEdit->setText(prefillSocksPort);
    ui->proxyUsernameLineEdit->setText(prefillProxyUsername);
    ui->proxyPasswordLineEdit->setText(prefillProxyPassword);

    ui->loginButton->setText("Save");
    setWindowTitle("Edit Gameforge account");
}

