#ifndef PATIENTEDITVIEW_H
#define PATIENTEDITVIEW_H

#include <QWidget>

class QDataWidgetMapper;

namespace Ui { class PatientEditView; }

class PatientEditView : public QWidget
{
    Q_OBJECT

public:
    explicit PatientEditView(QWidget *parent = nullptr, int index = 0);
    ~PatientEditView();

signals:
    void goPreviousView();

private slots:
    void on_btnSave_clicked();
    void on_btnCancel_clicked();

private:
    Ui::PatientEditView *ui;
    QDataWidgetMapper *dataMapper = nullptr;
};

#endif // PATIENTEDITVIEW_H
