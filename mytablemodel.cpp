#include "mytablemodel.h"

MyTableModel::MyTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{}

int MyTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_data.size();
}

int MyTableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return 3;
}

QVariant MyTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_data.size())
        return QVariant();

    const DeviceData &device = m_data[index.row()];

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case 0: return device.name;
        case 1: return device.status ? "正常" : "报警";
        case 2: return QString("%1 ℃").arg(device.temperature);
        default: return QVariant();
        }
    } else if (role == DeviceNameRole) {
        return device.name;
    } else if (role == StatusRole) {
        return device.status;
    } else if (role == TemperatureRole) {
        return device.temperature;
    }

    return QVariant();
}

bool MyTableModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || index.row() >= m_data.size() || role != Qt::EditRole)
        return false;

    DeviceData &device = m_data[index.row()];

    switch (index.column()) {
    case 0:
        device.name = value.toString();
        break;
    case 1:
        device.status = value.toBool();
        break;
    case 2:
        device.temperature = value.toInt();
        break;
    default:
        return false;
    }

    emit dataChanged(index, index, {role});
    return true;
}

Qt::ItemFlags MyTableModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;
    return Qt::ItemIsSelectable | Qt::ItemIsEditable | Qt::ItemIsEnabled;
}

QVariant MyTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
        case 0: return "设备名称";
        case 1: return "运行状态";
        case 2: return "温度";
        default: return QVariant();
        }
    }
    return QVariant();
}

void MyTableModel::addDevice(const DeviceData &device)
{
    beginInsertRows(QModelIndex(), m_data.size(), m_data.size());
    m_data.append(device);
    endInsertRows();
}
