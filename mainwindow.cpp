#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "validator.h"
#include <QMessageBox>
#include <QCloseEvent>
#include <QFileDialog>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->Save_button, SIGNAL(clicked()), this, SLOT(saveButtonPressed()));

    connect(ui->browse_records, &QListWidget::currentRowChanged, this, &MainWindow::currentRowChanged);

    connect(ui->type_selector, &QComboBox::currentTextChanged, this, &MainWindow::onTypeChanged);

    connect(ui->amount, &QSpinBox::valueChanged, this, &MainWindow::onAmountChanged);

    connect(ui->Create_button, SIGNAL(clicked()), this, SLOT(createRecord()));

    connect(ui->Delete_button, SIGNAL(clicked()), this, SLOT(deleteRecord()));

    connect(ui->insert10, SIGNAL(clicked()), this, SLOT(insert10()));

    connect(ui->save_mode, &QComboBox::activated, this, &MainWindow::onFileActionSelected);

    ui->type_selector->addItems(CAR_TYPES);
    ui->firm_selector_2->addItems((FIRMS));
    ui->brand_name->setValidator(new Validator(this));
    QFont mono("Courier New", 10);
    mono.setStyleHint(QFont::Monospace);
    ui->browse_records->setFont(mono);
}


void MainWindow::fillCarFromUI(Car &current_record)
{
    current_record.setCarFifm(ui->firm_selector_2->currentText());
    current_record.setAmount(ui->amount->value());
    current_record.setBrandName(ui->brand_name->text());
    current_record.setClimateControl(ui->climate_control->isChecked());
    current_record.setDateLastDelivery(ui->date_last_delivery->date());
    current_record.setEngineV(ui->engine_v->value());
    current_record.setFrom_1To_100(ui->from_1_to_100->value());
    current_record.setHumanCapacity(ui->human_capacity->value());
    current_record.setMaxSpeed(ui->max_speed->value());
    current_record.setPrice(ui->price->value());
    current_record.setType(ui->type_selector->currentText());
    current_record.setWeightCapacity(ui->weight_capacity->value());
}

void MainWindow::update_browser()
{
    ui->browse_records->clear();

    QVector<browserProps> browser;
    browser = db.records();

    for (int item = 0; item < browser.size(); item++)
    {
        QString info = browser[item].brandName;
        int space = info.length();
        while (space < 35)
        {
            info += " ";
            space++;
        }
        space += QString::number(browser[item].amount).length();
        info += QString::number(browser[item].amount);
        while (space < 42)
        {
            info += " ";
            space++;
        }
        info += QString::number(browser[item].price);
        QListWidgetItem *listItem = new QListWidgetItem(info, ui->browse_records);
        listItem->setData(Qt::UserRole, browser[item].id);
    }
}


void MainWindow::update_browser(const Car &car, int newRow, int oldRow)
{
    if (oldRow >= 0)
    {
        delete ui->browse_records->takeItem(oldRow);
    }

    QString info = car.getBrandName();
    int space = info.length();
    while (space < 35) { info += " "; space++; }
    space += QString::number(car.getAmount()).length();
    info += QString::number(car.getAmount());
    while (space < 42) { info += " "; space++; }
    info += QString::number(car.getPrice());

    QListWidgetItem *listItem = new QListWidgetItem(info);
    listItem->setData(Qt::UserRole, car.id);
    ui->browse_records->insertItem(newRow, listItem);
    ui->browse_records->setCurrentRow(newRow);
}


void MainWindow::createRecord()
{
    if (!ui->brand_name->hasAcceptableInput())
    {
        QMessageBox::warning(this, "Ошибка",
                             "Название модели введено неверно!\n"
                             "Оно должно начинаться с буквы и содержать только латинские буквы и цифры.");
        return;
    }

    if (ui->date_last_delivery->date() > QDate::currentDate())
    {
        QMessageBox::warning(this, "Ошибка",
                             "Дата введена неверно\n"
                             "Она должна быть не более текущей даты.");
        return;
    }

    Car current_record;

    fillCarFromUI(current_record);
    int newRow = db.append(current_record);
    update_browser(current_record, newRow);
    ui->browse_records->setCurrentRow(newRow);
}


void MainWindow::deleteRecord()
{
    int row = ui->browse_records->currentRow();
    if (row < 0) return;

    QListWidgetItem *item = ui->browse_records->item(row);
    if (item == nullptr) return;

    unsigned int id = item->data(Qt::UserRole).toUInt();
    db.remove(id);
    delete ui->browse_records->takeItem(row);

    if (db.count() > 0)
    {
        int newRow = (row < db.count()) ? row : db.count() - 1;
        ui->browse_records->setCurrentRow(newRow);
    }
}


void MainWindow::saveButtonPressed()
{
    int row = ui->browse_records->currentRow();
    if (row < 0) return;

    QListWidgetItem *item = ui->browse_records->item(row);
    if (item == nullptr) return;

    if (!ui->brand_name->hasAcceptableInput())
    {
        QMessageBox::warning(this, "Ошибка",
                             "Название модели введено неверно!\n"
                             "Оно должно начинаться с буквы и содержать только латинские буквы и цифры.");
        return;
    }

    if (ui->date_last_delivery->date() > QDate::currentDate())
    {
        QMessageBox::warning(this, "Ошибка",
                             "Дата введена неверно\n"
                             "Она должна быть не более текущей даты.");
        return;
    }

    Car updatedCar;
    updatedCar.id = item->data(Qt::UserRole).toUInt();
    fillCarFromUI(updatedCar);

    int newRow = db.update(updatedCar);
    if (newRow >= 0)
    {
        update_browser(updatedCar, newRow, row);
    }
}


void MainWindow::onTypeChanged(const QString &text)
{
    bool isTrailer = (text == "прицеп");
    ui->firm_selector_2->setEnabled(!isTrailer);
    ui->engine_v->setEnabled(!isTrailer);
    ui->human_capacity->setEnabled(!isTrailer);
    ui->max_speed->setEnabled(!isTrailer);
    ui->from_1_to_100->setEnabled(!isTrailer);
    ui->climate_control->setEnabled(!isTrailer);
}


void MainWindow::onAmountChanged(int newValue)
{
    if (newValue > last_amount)
    {
        ui->date_last_delivery->setDate(QDate::currentDate());
    }
    last_amount = newValue;
}


void MainWindow::currentRowChanged(int row)
{
    if (row < 0) return;
    QListWidgetItem *item = ui->browse_records->item(row);
    if (item == nullptr) return;

    unsigned int id = item->data(Qt::UserRole).toUInt();
    Car record;
    db.record(id, record);
    ui->amount->blockSignals(true);
    ui->amount->setValue(record.getAmount());
    last_amount = record.getAmount();
    ui->amount->blockSignals(false);

    ui->brand_name->setText(record.getBrandName());
    ui->price->setValue(record.getPrice());
    ui->engine_v->setValue(record.getEngineV());
    ui->human_capacity->setValue(record.getHumanCapacity());
    ui->weight_capacity->setValue(record.getWeightCapacity());
    ui->max_speed->setValue(record.getMaxSpeed());
    ui->from_1_to_100->setValue(record.getFrom_1To_100());
    ui->climate_control->setChecked(record.getClimateControl());
    ui->type_selector->setCurrentText(record.getType());
    ui->firm_selector_2->setCurrentText(record.getCarFirm());
    ui->date_last_delivery->setDate(record.getDateLastDelivery());
}


void MainWindow::insert10()
{
    int last_row = -1;

    for (int i = 0; i < 10; i++)
    {
        Car current_record;
        current_record.setBrandName("exampleCar" + QString::number(db.count() + 1));
        current_record.setAmount(i);
        current_record.setEngineV(0.5f * (i + 1));
        current_record.setPrice(20 + i);
        last_row = db.append(current_record);
        update_browser(current_record, last_row);
    }
    if (last_row >= 0)
    {
        ui->browse_records->setCurrentRow(last_row);
    }
}


void MainWindow::onFileActionSelected(int index)
{
    switch(index)
    {
    case 0:
        createNewInDatabase();
        break;

    case 1:
        openFromDatabase();
        break;

    case 2:
        saveInDatabase();
        break;

    case 3:
        saveAsInDatabase();
        break;
    }
}


bool MainWindow::saveAsInDatabase()
{
    if (db.count() == 0 && currentFileNames.isEmpty())
    {
        QMessageBox::warning(this, "Предупреждение", "База данных пуста. Нечего сохранять!");
        return false;
    }

    QString filename = QFileDialog::getSaveFileName(this, "Сохранить базу данных", "", "База данных (*.cars)");
    if (filename.isEmpty()) return false;

    if (db.save(filename))
    {
        currentFileNames = QStringList{filename};
        return true;
    }

    QMessageBox::warning(this, "Ошибка", "Не удалось сохранить файл.");
    return false;
}

bool MainWindow::saveInDatabase()
{
    if (currentFileNames.size() != 1)
    {
        return saveAsInDatabase();
    }

    if (db.save(currentFileNames.first()))
    {
        return true;
    }

    QMessageBox::warning(this, "Ошибка", "Не удалось сохранить файл.");
    return false;
}

void MainWindow::openFromDatabase()
{
    if (db.isModified())
    {
        auto reply = QMessageBox::question(this, "Несохранённые изменения",
                                           "Сохранить изменения в текущей базе перед открытием другой?",
                                           QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        if (reply == QMessageBox::Cancel) return;
        if (reply == QMessageBox::Yes && !saveInDatabase()) return;
    }

    QStringList fileNames = QFileDialog::getOpenFileNames(this, "Открыть базу данных", "", "База данных (*.cars)");
    if (fileNames.isEmpty()) return;

    if (db.load(fileNames))
    {
        currentFileNames = (fileNames.size() == 1) ? fileNames : QStringList();
        update_browser();
        if (db.count() > 0)
        {
            ui->browse_records->setCurrentRow(0);
        }
    }
    else
    {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл.");
    }
}

void MainWindow::createNewInDatabase()
{
    if (db.isModified())
    {
        auto reply = QMessageBox::question(this, "Несохранённые изменения",
                                           "Сохранить изменения в текущей базе перед созданием новой?",
                                           QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        if (reply == QMessageBox::Cancel) return;
        if (reply == QMessageBox::Yes && !saveInDatabase()) return;
    }

    db.clear();
    currentFileNames.clear();
    ui->browse_records->clear();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (db.isModified())
    {
        auto reply = QMessageBox::question(this, "Несохранённые изменения",
                                           "Сохранить изменения в базе данных перед выходом?",
                                           QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        if (reply == QMessageBox::Cancel)
        {
            event->ignore();
            return;
        }
        if (reply == QMessageBox::Yes && !saveInDatabase())
        {
            event->ignore();
            return;
        }
    }
    event->accept();
}
MainWindow::~MainWindow()
{
    delete ui;
}