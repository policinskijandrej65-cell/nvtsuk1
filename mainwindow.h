#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "car.h"
#include "carsdatabase.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    void update_browser();
    int last_amount = 0;
    CarsDatabase db;

private slots:
    void fillCarFromUI(Car &current_record);
    void createRecord();
    void deleteRecord();
    void saveButtonPressed();
    void insert10();
    void onTypeChanged(const QString &text);
    void onAmountChanged(int newValue);
    void currentRowChanged(int row);
    void saveInDatabase();
    void openFromDatabase();
    void saveAsInDatabase();
    void createNewInDatabase();
    // void only_type();
    // void cancel();

};
#endif // MAINWINDOW_H