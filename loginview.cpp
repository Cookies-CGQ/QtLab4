#include "loginview.h"
#include "ui_loginview.h"
#include "idatabase.h""

LoginView::LoginView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginView)
{
    ui->setupUi(this);
}

LoginView::~LoginView()
{
    delete ui;
}

void LoginView::on_btSignIn_clicked()
{
    QString status = IDatabase::GetInstance().userLogin(ui->inputUserName->text(), ui->inputUserPassword->text());
    //qDebug() << status.toStdString();
    if(status.toStdString() == "loginOK")
    {
        qDebug() << "Login OK!";
        emit loginSuccess();
    }
    else
    {
        qDebug() << "Login Failed!";
    }
}

