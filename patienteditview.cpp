#include "patienteditview.h"
#include "ui_patienteditview.h"
#include "idatabase.h"
#include <QDateTime>

PatientEditView::PatientEditView(QWidget *parent, int index)
    : QWidget(parent)
    , ui(new Ui::PatientEditView)
{
    ui->setupUi(this);

    dataMapper = new QDataWidgetMapper();
    QSqlTableModel* tabModel = IDatabase::GetInstance().patientTabModel;
    dataMapper->setModel(IDatabase::GetInstance().patientTabModel);
    dataMapper->setSubmitPolicy(QDataWidgetMapper::AutoSubmit);

    dataMapper->addMapping(ui->dbEditID, tabModel->fieldIndex("ID"));
    dataMapper->addMapping(ui->dbEditName, tabModel->fieldIndex("NAME"));
    dataMapper->addMapping(ui->dbEditIDCard, tabModel->fieldIndex("ID_CARD"));
    dataMapper->addMapping(ui->dbSpinHeight, tabModel->fieldIndex("HEIGHT"));
    dataMapper->addMapping(ui->dbSpinWeight, tabModel->fieldIndex("WEIGHT"));
    dataMapper->addMapping(ui->dbEditMobile, tabModel->fieldIndex("MOBILPHONE"));
    dataMapper->addMapping(ui->dbDateEditDOB, tabModel->fieldIndex("DOB"));
    dataMapper->addMapping(ui->dpEditAge, tabModel->fieldIndex("AGE"));
    dataMapper->addMapping(ui->dbComboSex, tabModel->fieldIndex("SEX"));
    dataMapper->addMapping(ui->dbCreatedTimeStamp, tabModel->fieldIndex("CREATEDTIMESTAMP"));

    dataMapper->setCurrentIndex(index);

    ui->dbEditID->setEnabled(false);
}

PatientEditView::~PatientEditView()
{
    delete ui;
}

void PatientEditView::on_pushButton_clicked()
{
    IDatabase::GetInstance().submitPatientEdit();
    emit goPreviousView();
}


void PatientEditView::on_pushButton_2_clicked()
{
    IDatabase::GetInstance().revertPatientEdit();
    emit goPreviousView();
}


void PatientEditView::on_dpEditAge_cursorPositionChanged(int arg1, int arg2)
{
    QDateTime currentDateTime = QDateTime::currentDateTime();
    QDate currentDate = currentDateTime.date();

    QDate birthDate = ui->dbDateEditDOB->date();

    int age = currentDate.year() - birthDate.year();

    if(currentDate < birthDate.addYears(age))
    {
        --age;
    }

    ui->dpEditAge->setText(QString::number(age));
}


void PatientEditView::on_dbDateEditDOB_dateChanged(const QDate &date)
{
    QDateTime currentDateTime = QDateTime::currentDateTime();
    QDate currentDate = currentDateTime.date();

    int age = currentDate.year() - date.year();

    if(currentDate < date.addYears(age))
    {
        --age;
    }

    ui->dpEditAge->setText(QString::number(age));
}

