#include "PropListWidget.hpp"


PropListWidget::PropListWidget(QWidget* parent)
    : QTreeWidget(parent)
{
    setColumnCount(2);
    setHeaderLabels({tr("Property"),tr("Value")});
    setAllColumnsShowFocus(true);
    setItemsExpandable(false);
    setRootIsDecorated(false);
}

void PropListWidget::add_int(const QString& prop, const uint64_t val)
{
    new QTreeWidgetItem(this, {prop, QString::number(val)});
}
void PropListWidget::add_hex(const QString& prop, const uint64_t val, int nDigits) {
    new QTreeWidgetItem(this, {prop, QString("0x%1").arg(val, nDigits, 16, '0')});
}
void PropListWidget::add_size(const QString& prop, const uint64_t val)
{
    new QTreeWidgetItem(this, {prop, this->locale().formattedDataSize(static_cast<int64_t>(val))});
}
void PropListWidget::add_str(const QString& prop, const QString& val)
{
    new QTreeWidgetItem(this, {prop, val});
}
void PropListWidget::add_bytes(const QString& prop, const char* val, size_t size)
{
    auto qVal = QByteArray(val, static_cast<qsizetype>(size));
    new QTreeWidgetItem(this, {prop, qVal.toHex(' ').toUpper()});
}
