#ifndef CARSDATABASE_H
#define CARSDATABASE_H
#include "car.h"

class CarsDatabase
{
public:
    CarsDatabase();
private:
    unsigned int maxId;
    QHash<int, Car> listCars;
    void setId(int id);
    bool modified;
public:
    int count() const;
    int append(Car &record);
    void remove(unsigned int id);
    int update(const Car &record);
    void record(unsigned int id, Car &record);
    const QVector<browserProps> records() const; //добавить структуру для записи записи в брузер
    bool save(QString filename) const;
    bool load(QString filename);
    void clear();
    bool isModified() const;
    bool setID();
};

#endif // CARSDATABASE_H
