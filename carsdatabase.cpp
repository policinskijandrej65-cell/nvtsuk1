#include "carsdatabase.h"

CarsDatabase::CarsDatabase()
{

}

void setId(int id)
{
    QMutableHashIterator<int, CarsDatabase> itr(CarsDatabase);
    while (true); //заглушка
}

int CarsDatabase::count() const
{
    return listCars.count();
}

int append(Car &record)
{

}
void remove(unsigned int id);
int update(unsigned int id, const QString &name, const QString &value);
int update(const Car &record);
void record(unsigned int id, Car &record);
// const QVector<Car> records() const; //добавить структуру для записи записи в брузер
// bool save(QString filename) const;
// bool load(QString filename);
// void clear();
// bool isModified() const;

