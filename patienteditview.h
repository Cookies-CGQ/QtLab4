#ifndef PATIENTEDITVIEW_H
#define PATIENTEDITVIEW_H

#include <QWidget>
#include <QDataWidgetMapper>

namespace Ui {
class PatientEditView;
}

class PatientEditView : public QWidget
{
    Q_OBJECT

public:
    explicit PatientEditView(QWidget *parent = nullptr, int index = 0);
    ~PatientEditView();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_dpEditAge_cursorPositionChanged(int arg1, int arg2);

    void on_dbDateEditDOB_dateChanged(const QDate &date);

private:
    Ui::PatientEditView *ui;
    QDataWidgetMapper* dataMapper; //数据映射

signals:
    void goPreviousView();
};

#endif // PATIENTEDITVIEW_H
