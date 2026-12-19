#include "carsdatabase.h"
#include <QFile>
#include <QDataStream>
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

bool CarsDatabase::save(QString filename) const
{
    if (filename.isEmpty()) return false;
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return false;
    QDataStream out(&file);
    out << listCars;
    file.close();

    modified = false;
    return true;
}


bool CarsDatabase::load(QStringList &filenames)
{
    if (filenames.isEmpty()) return false;

    listCars.clear();
    maxId = 0;

    for (const QString &filename : filenames)
    {
        QFile file(filename);
        if (!file.open(QIODevice::ReadOnly)) return false;

        QDataStream in(&file);
        QHash<unsigned int, Car> tempHash;
        in >> tempHash;
        file.close();

        QHashIterator<unsigned int, Car> itr(tempHash);
        while (itr.hasNext())
        {
            itr.next();
            Car car = itr.value();
            maxId++;
            car.id = maxId;
            listCars.insert(car.id, car);
        }
    }

    // Если загружен 1 файл — база считается неизменённой; если объединены несколько — её нужно сохранить как новую
    modified = (filenames.size() > 1);
    return true;
}

