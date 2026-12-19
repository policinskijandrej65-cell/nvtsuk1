#ifndef CARSDATABASE_H
#define CARSDATABASE_H
#include "car.h"
#include <QDataStream>

class CarsDatabase
{
public:
    CarsDatabase();
private:
    unsigned int maxId;
    QHash<unsigned int, Car> listCars;
    // QVector<unsigned int> sortedListCars;
    mutable bool modified;
public:
    int count() const;
    int append(Car &record);
    void remove(unsigned int id);
    int update(const Car &record);
    void record(unsigned int id, Car &record) const;
    const QVector<browserProps> records() const; //добавить структуру для записи записи в брузер
    bool save(QString filename) const;
    bool load(QStringList &filenames);
    void clear();
    bool isModified() const;


};

#endif // CARSDATABASE_H
