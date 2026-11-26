#ifndef PATIENTVIEW_H
#define PATIENTVIEW_H

#include <QWidget>

namespace Ui { class PatientView; }

class PatientView : public QWidget
{
    Q_OBJECT

public:
    explicit PatientView(QWidget *parent = nullptr);
    ~PatientView();

signals:
    void goPatientEdit(int rowNo);

private slots:
    void on_btnSearch_clicked();
    void on_btnAdd_clicked();
    void on_btnDelete_clicked();
    void on_btnEdit_clicked();
    void on_tableView_doubleClicked(const QModelIndex &index);

private:
    int currentRow() const;
    void refreshCount();

    Ui::PatientView *ui;
};

#endif // PATIENTVIEW_H
