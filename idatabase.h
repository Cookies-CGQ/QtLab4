#ifndef IDATABASE_H
#define IDATABASE_H

#include <QObject>
#include <Qsql>
#include <Qsqldatabase>
#include <QDataWidgetMapper>
#include <QSqlTableModel>
#include <QItemSelectionModel>

class IDatabase : public QObject
{
    Q_OBJECT
public:
    static IDatabase& GetInstance()
    {
        static IDatabase instance; //局部静态变量可以保证原子性
        return instance;
    }

    //登录操作
    QString userLogin(QString userName, QString password);

private:
    explicit IDatabase(QObject *parent = nullptr);
    // 删除拷贝构造和复制拷贝
    IDatabase(const IDatabase& database) = delete;
    const IDatabase& operator= (const IDatabase& database) = delete;

    QSqlDatabase database;
    void initDatabase();

public:
    bool initPatientModel();
    int addNewPatient();
    bool searchPatient(QString filter);
    bool deleteCurrentPatient();
    bool submitPatientEdit();
    void revertPatientEdit();

    QSqlTableModel* patientTabModel; //数据模型
    QItemSelectionModel* thePatientSelection; //选择模型

signals:
};

#endif // IDATABASE_H
