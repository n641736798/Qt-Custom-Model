#ifndef MYTABLEMODEL_H
#define MYTABLEMODEL_H

#include <QAbstractTableModel>
#include <QList>

struct DeviceData {
    QString name;
    bool status; // true: 正常 false: 报警
    int temperature;
};

class MyTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    enum Roles {
        DeviceNameRole = Qt::UserRole + 1,
        StatusRole,
        TemperatureRole
    };

    explicit MyTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    void addDevice(const DeviceData &device);

private:
    QList<DeviceData> m_data;
};

#endif // MYTABLEMODEL_H
