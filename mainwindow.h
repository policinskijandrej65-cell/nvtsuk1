#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QCloseEvent>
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

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::MainWindow *ui;
    void update_browser(); // вызывается ТОЛЬКО при открытии файла
    void update_browser(const Car &car, int newRow, int oldRow = -1); // для создания и сохранения
    int last_amount = 0;
    CarsDatabase db;
    QStringList currentFileNames;

private slots:
    void fillCarFromUI(Car &current_record);
    void createRecord();
    void deleteRecord();
    void saveButtonPressed();
    void insert10();
    void onTypeChanged(const QString &text);
    void onAmountChanged(int newValue);
    void currentRowChanged(int row);
    void openFromDatabase();
    void createNewInDatabase();
    void onFileActionSelected(int index);
    bool saveInDatabase();
    bool saveAsInDatabase();
};

#endif // MAINWINDOW_H
