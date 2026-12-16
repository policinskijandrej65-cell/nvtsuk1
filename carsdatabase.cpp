#include "carsdatabase.h"

CarsDatabase::CarsDatabase()
{
    maxId = 0;
    modified = false;
}


int CarsDatabase::count() const
{
    return listCars.count();
}

int CarsDatabase::append(Car &record)
{
    int pos = 0;
    maxId++;
    record.id = maxId;
    QHashIterator<unsigned int, Car> itr(listCars);
    while (itr.hasNext())
    {
        itr.next();
        if (itr.value() < record)
        {
            pos++;
        }
    }
    listCars.insert(record.id, record);
    modified = true;
    return pos;
}

void CarsDatabase::remove(unsigned int id)
{
    if (listCars.remove(id) > 0) modified = true;
}

int CarsDatabase::update(const Car &record)
{
    int pos = 0;
    if (!listCars.contains(record.id)) return -1;
    listCars.insert(record.id, record);
    QHashIterator<unsigned int, Car> itr(listCars);
    while (itr.hasNext())
    {
        itr.next();
        if (itr.value() < record)
        {
            pos++;
        }
    }
    modified = true;
    return pos;
}

void CarsDatabase::record(unsigned int id, Car &record) const
{
    if (listCars.contains(id))
    {
        record = listCars.value(id);
    }
}

void CarsDatabase::clear()
{
    listCars.clear();
    maxId = 0;
    modified = false;
}

bool CarsDatabase::isModified() const
{
    return modified;
}

const QVector<browserProps> CarsDatabase::records() const
{
    QVector<Car> tempCars;
    QHashIterator<unsigned int, Car> itr(listCars);
    while (itr.hasNext())
    {
        itr.next();
        int pos = 0;
        while (pos < tempCars.size() && tempCars[pos] < itr.value()) pos++;
        tempCars.insert(pos, itr.value());
    }

    QVector<browserProps> result;
    for (int i = 0; i < tempCars.size(); ++i)
    {
        browserProps item;
        item.id = tempCars[i].id;
        item.brandName = tempCars[i].getBrandName();
        item.amount = tempCars[i].getAmount();
        item.price = tempCars[i].getPrice();
        result.append(item);
    }
    return result;
}
// const QVector<Car> records() const; //добавить структуру для записи записи в брузер
// bool save(QString filename) const;
// bool load(QString filename);
